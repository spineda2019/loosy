// Copyright (c) 2026 Sebastian Pineda (spineda.wpi.alum@gmail.com)
//
// Tcp.cpp - Network abstraction for the pico w
//
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#include <cyw43.h>
#include <cyw43_ll.h>
#include <lwip/arch.h>
#include <lwip/err.h>
#include <lwip/ip_addr.h>
#include <lwip/pbuf.h>
#include <lwip/tcp.h>
#include <lwip/tcpbase.h>
#include <pico/cyw43_arch.h>
//
#include <cstdint>
#include <expected>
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
    using Self = TcpServer;
    using DataHandle =
        std::unique_ptr<::pbuf, decltype([](::pbuf* ptr) noexcept {
                            if (ptr) {
                                std::ignore = ::pbuf_free(ptr);
                            }
                        })>;

    // Serves as a namespace
    struct Server final {
        /// Called when the client has achnowledged data sent from the server
        static inline ::err_t OnSent(Self& self, ::u16_t len) noexcept {
            (void)self;
            (void)len;
            return ::ERR_OK;
        }
        /// Called when the server has received data from the client
        static inline ::err_t OnRecv(Self& self, DataHandle data) noexcept {
            if (data) {
                // if total len is 0, I'm not sure why we would have gotten
                // notified that we got a data packet.
                if (data->tot_len > 0) {
                    /*
                    const uint16_t buffer_left = BUF_SIZE - state->recv_len;
                    self.recv_len += ::pbuf_copy_partial(
                        data, self.buffer_recv + state->recv_len,
                        p->tot_len > buffer_left ? buffer_left : data->tot_len,
                        0);
                        */
                    ::tcp_recved(self.server_->client_handle.get(),
                                 data->tot_len);
                }
            } else {
                // remote peer has close
                // This runs the deleter
                self.server_->client_handle.reset(nullptr);
            }

            return ::ERR_OK;
        }
        /// Called periodically, the interval of which is specified by
        /// `::tcp_poll`
        static inline ::err_t OnPoll(Self& self) noexcept {
            (void)self;
            return ::ERR_OK;
        }
        /// Called when the pcb has received a RST or other unexpected closing.
        ///
        /// LWIP will free the client pcb for us if this is called. A bit
        /// annoying, but again, C APIs be like this sometimes
        static inline void OnErr(Self& self, ::err_t err) noexcept {
            std::ignore = self.server_->client_handle.release();
            std::ignore = err;
        }
    };
};

TcpServer::~TcpServerInternals() noexcept = default;
TcpServer::TcpServerInternals(TcpServerInternals&& other) noexcept
    : buf_{std::move(other.buf_)},
      server_{std::move(other.server_)},
      done_{std::exchange(other.done_, true)} {
    if (this->server_) {
        // points callback args to the new moved-into object
        if (::tcp_pcb* server_handle{this->server_->server_handle.get()};
            server_handle) {
            ::tcp_arg(server_handle, this);
        }
        if (::tcp_pcb* client_handle{this->server_->client_handle.get()};
            client_handle) {
            ::tcp_arg(client_handle, this);
        }
    }
}
TcpServer& TcpServer::operator=(TcpServerInternals&& other) noexcept {
    if (this != &other) {
        buf_ = std::move(other.buf_);
        server_ = std::move(other.server_);
        done_ = std::exchange(other.done_, true);
        if (this->server_) {
            // points callback args to the new moved-into object
            if (::tcp_pcb* server_handle{this->server_->server_handle.get()};
                server_handle) {
                ::tcp_arg(server_handle, this);
            }
            if (::tcp_pcb* client_handle{this->server_->client_handle.get()};
                client_handle) {
                ::tcp_arg(client_handle, this);
            }
        }
    }

    return *this;
};

TcpServer::TcpServerInternals(WifiConnection const&,
                              ::uint16_t tcp_port) noexcept
    : buf_{},
      server_{[](::uint16_t port, TcpServerInternals* self) noexcept
                  -> std::unique_ptr<TcpServer::ServerClientImpl> {
          using ServerClient = TcpServer::ServerClientImpl;
          std::unique_ptr<ServerClient> server{new (std::nothrow) ServerClient};
          if (!server) {
              // TODO(SEP): check for null when used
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
                 ::err_t accept_err) noexcept -> ::err_t {
                  using Internals = TcpServer;
                  auto concrete_self{static_cast<Internals*>(opaque_self)};
                  if (accept_err != ::ERR_OK) {
                      // This is quite a fatal error
                      if (conn_pcb) {
                          ::tcp_abort(conn_pcb);
                          accept_err = ::ERR_ABRT;
                      }

                      concrete_self->done_ = true;
                      return accept_err;
                  }
                  if (concrete_self->server_->client_handle) {
                      // TODO(SEP): This may be a limitation we can extend
                      // in the future, but right now the server can only
                      // handle one client
                      ::tcp_abort(conn_pcb);
                      return ::ERR_ABRT;
                  }
                  concrete_self->server_->client_handle.reset(conn_pcb);

                  // register callback events when the client gives us stuff
                  // NOTE: We use conn_pcb here raw for line clarity. The
                  // unique_ptr still owns it, and should be used outside of
                  // this short registration
                  ::tcp_arg(conn_pcb, concrete_self);
                  ::tcp_sent(
                      conn_pcb,
                      [](void* opaque_in, ::tcp_pcb*,
                         ::u16_t len) noexcept -> ::err_t {
                          auto internals{static_cast<Internals*>(opaque_in)};
                          return PrivateAccesor::Server::OnSent(*internals,
                                                                len);
                      });
                  ::tcp_recv(
                      conn_pcb,
                      [](void* opaque_in, ::tcp_pcb*, ::pbuf* data_raw,
                         ::err_t err) noexcept -> ::err_t {
                          PrivateAccesor::DataHandle data{data_raw};
                          auto internals{static_cast<Internals*>(opaque_in)};
                          if (err != ::ERR_OK) {
                              internals->done_ = true;
                              internals->server_->client_handle.reset(nullptr);
                              return ::ERR_OK;
                          } else {
                              return PrivateAccesor::Server::OnRecv(
                                  *internals, std::move(data));
                          }
                      });
                  ::tcp_poll(
                      conn_pcb,
                      [](void* opaque_in, ::tcp_pcb*) noexcept -> ::err_t {
                          auto internals{static_cast<Internals*>(opaque_in)};
                          return PrivateAccesor::Server::OnPoll(*internals);
                      },
                      2);  // interval; roughly 1 second
                  ::tcp_err(
                      conn_pcb,
                      [](void* opaque_in, ::err_t err) noexcept -> void {
                          auto internals{static_cast<Internals*>(opaque_in)};
                          PrivateAccesor::Server::OnErr(*internals, err);
                      });

                  return ::ERR_OK;
              });

          // should invoke move ctor/assignment
          return server;
      }(tcp_port, this)},
      done_{false} {}

std::expected<void, TcpServer::SendErr> TcpServer::Send(
    std::span<const std::uint8_t> buf) noexcept {
    if (!done_ && server_ && server_->client_handle) [[likely]] {
        if (::tcp_write(server_->client_handle.get(), buf.data(), buf.size(),
                        TCP_WRITE_FLAG_COPY) != ::ERR_OK) {
            return std::unexpected(TcpServer::SendErr::SendFailed);
        } else {
            return std::expected<void, TcpServer::SendErr>{};
        }
    } else {
        return std::unexpected(TcpServer::SendErr::ServerDone);
    }
}

}  // namespace detail
}  // namespace pico::net
