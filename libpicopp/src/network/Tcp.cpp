// Copyright (c) 2026 Sebastian Pineda (spineda.wpi.alum@gmail.com)
//
// Tcp.cpp - Network abstraction for the pico w
//
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#include <cyw43.h>
#include <cyw43_ll.h>
#include <lwip/err.h>
#include <lwip/ip_addr.h>
#include <lwip/tcp.h>
#include <pico/cyw43_arch.h>
//
#include <cstdint>
#include <memory>
#include <new>
#include <utility>
//
#include <picopp/network/TcpServer.hpp>
#include <picopp/network/Wifi.hpp>

namespace {
namespace anon_wifi_connection {

inline constexpr bool pico_w_target{
#ifdef PICOPP_PICO_W
    true
#else
    false
#endif
};

}  // namespace anon_wifi_connection
}  // namespace

static_assert(anon_wifi_connection::pico_w_target,
              "This TU should only be built when targetting the pico W");

namespace pico::net {
namespace detail {

struct TcpServerInternals<true>::ServerClientImpl final {
    using TcpClientHandle =
        std::unique_ptr<::tcp_pcb, decltype([](::tcp_pcb* ptr) noexcept {
                            if (ptr) {
                                // deregister passing any dangling mem to
                                // callbacks
                                ::tcp_arg(ptr, nullptr);
                                // deregister all callbacks
                                ::tcp_poll(ptr, nullptr, 0);
                                ::tcp_sent(ptr, nullptr);
                                ::tcp_recv(ptr, nullptr);
                                ::tcp_err(ptr, nullptr);

                                // this internally frees the memory
                                if (::tcp_close(ptr) != ERR_OK) {
                                    ::tcp_abort(ptr);
                                }
                            }
                        })>;

    /// Wrap an lwip Protocol Control Block (pcb).
    ///
    /// This is lwIP’s struct that holds the state for one TCP endpoint
    /// (addresses, ports, state machine, callbacks, buffers, etc.)
    using TcpServerHandle =
        std::unique_ptr<::tcp_pcb, decltype([](::tcp_pcb* ptr) noexcept {
                            if (ptr) {
                                // deregister passing any dangling mem to
                                // callbacks
                                ::tcp_arg(ptr, nullptr);

                                // this internally frees the memory
                                if (::tcp_close(ptr) != ERR_OK) {
                                    ::tcp_abort(ptr);
                                }
                            }
                        })>;

    TcpServerHandle server_handle;
    TcpClientHandle client_handle;

    // rule of 0
};

struct TcpServerInternals<true>::PrivateAccesor final {
    using Server = TcpServerInternals<true>;

    static inline ::err_t AcceptConnection(Server&) noexcept {
        return ::ERR_OK;
    }
};

TcpServerInternals<true>::~TcpServerInternals() noexcept = default;
TcpServerInternals<true>::TcpServerInternals(
    TcpServerInternals&& other) noexcept
    : buf_{std::move(other.buf_)},
      server_{std::move(other.server_)},
      done_{std::exchange(other.done_, true)} {}
TcpServerInternals<true>& TcpServerInternals<true>::operator=(
    TcpServerInternals&& other) noexcept {
    if (this == &other) {
        return *this;
    }

    buf_ = std::move(other.buf_);
    server_ = std::move(other.server_);
    done_ = std::exchange(other.done_, true);

    return *this;
};

TcpServerInternals<true>::TcpServerInternals(WifiConnection const&,
                                             ::uint16_t tcp_port) noexcept
    : buf_{},
      server_{
          [](::uint16_t port, TcpServerInternals* self) noexcept
              -> std::unique_ptr<TcpServerInternals<true>::ServerClientImpl> {
              using ServerClient = TcpServerInternals<true>::ServerClientImpl;
              std::unique_ptr<ServerClient> server{new (std::nothrow)
                                                       ServerClient};
              if (!server) {
                  return nullptr;
              }

              using TcpServerHandle = ServerClient::TcpServerHandle;

              {
                  // tmp scope for server_backing intermediate value
                  TcpServerHandle server_backing{
                      ::tcp_new_ip_type(IPADDR_TYPE_ANY)};

                  if (!server_backing) {
                      return nullptr;
                  }

                  if (::tcp_bind(server_backing.get(), NULL, port)) {
                      return nullptr;
                  }

                  // Enables the ability to accept incoming connections
                  server->server_handle =
                      TcpServerHandle{::tcp_listen(server_backing.get())};
                  if (server->server_handle) {
                      // when tcp_listen succeeds, it internall frees what we
                      // gave it, which is terrible for C++ ownership semantics,
                      // but that's how C APIs be sometimes
                      std::ignore = server_backing.release();
                  } else {
                      // if tcp_listen fails, it does not free what we gave it,
                      // so just let unique_ptr do its thing
                      return nullptr;
                  }
              }

              ::tcp_arg(server->server_handle.get(), self);
              ::tcp_accept(
                  server->server_handle.get(),
                  [](void* opaque_self, ::tcp_pcb* conn_pcb,
                     ::err_t err) noexcept -> ::err_t {
                      if (err != ::ERR_OK) {
                          if (conn_pcb) {
                              ::tcp_abort(conn_pcb);
                          }

                          return err;
                      }
                      using Internals = TcpServerInternals<true>;
                      auto concrete_self{static_cast<Internals*>(opaque_self)};
                      if (concrete_self->server_->client_handle) {
                          // TODO(SEP): This may be a limitation we can extend
                          // in the future, but right now the server can only
                          // handle one client
                          ::tcp_abort(conn_pcb);
                          return ::ERR_ABRT;
                      }
                      concrete_self->server_->client_handle.reset(conn_pcb);
                      return PrivateAccesor::AcceptConnection(*concrete_self);
                  });

              // should invoke move ctor/assignment
              return server;
          }(tcp_port, this)},
      done_{false} {}

}  // namespace detail
}  // namespace pico::net
