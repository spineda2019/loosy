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
#include <optional>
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

constexpr ::uint32_t RawAuthInt(pico::net::WifiAuthType auth_type) noexcept {
    switch (auth_type) {
        case pico::net::WifiAuthType::Open:
            return CYW43_AUTH_OPEN;
            break;
        case pico::net::WifiAuthType::Wpa2AesPsk:
            return CYW43_AUTH_WPA2_AES_PSK;
            break;
        case pico::net::WifiAuthType::Wpa2MixedPsk:
            return CYW43_AUTH_WPA2_MIXED_PSK;
            break;
        case pico::net::WifiAuthType::Wpa3SaeAesPsk:
            return CYW43_AUTH_WPA3_SAE_AES_PSK;
            break;
        case pico::net::WifiAuthType::Wpa3Wpa2AesPsk:
            return CYW43_AUTH_WPA3_WPA2_AES_PSK;
            break;
        case pico::net::WifiAuthType::WpaTkipPsk:
            return CYW43_AUTH_WPA_TKIP_PSK;
            break;
    }

    std::unreachable();
}

}  // namespace anon_wifi_connection
}  // namespace

static_assert(anon_wifi_connection::pico_w_target,
              "This TU should only be built when targetting the pico W");

namespace pico::net {
namespace detail {

struct TcpServerInternals<true>::ServerClientImpl final {
    /// Wrap an lwip Protocol Control Block (pcb).
    ///
    /// This is lwIP’s struct that holds the state for one TCP endpoint
    /// (addresses, ports, state machine, callbacks, buffers, etc.)
    using TcpHandle =
        std::unique_ptr<::tcp_pcb, decltype([](::tcp_pcb* ptr) noexcept {
                            if (ptr) {
                                // this internally frees the memory
                                if (::tcp_close(ptr) != ERR_OK) {
                                    ::tcp_abort(ptr);
                                }
                            }
                        })>;

    TcpHandle server_handle;
};

TcpServerInternals<true>::~TcpServerInternals() noexcept = default;
TcpServerInternals<true>::TcpServerInternals(TcpServerInternals&&) noexcept =
    default;
TcpServerInternals<true>& TcpServerInternals<true>::operator=(
    TcpServerInternals&&) noexcept = default;

TcpServerInternals<true>::TcpServerInternals(::uint16_t tcp_port) noexcept
    : buf_{},
      server_{
          [](::uint16_t port) noexcept
              -> std::unique_ptr<TcpServerInternals<true>::ServerClientImpl> {
              using ServerClient = TcpServerInternals<true>::ServerClientImpl;
              std::unique_ptr<ServerClient> server{new (std::nothrow)
                                                       ServerClient};
              if (!server) {
                  return nullptr;
              }

              {
                  // tmp scope for server_backing intermediate value
                  ServerClient::TcpHandle server_backing{
                      ::tcp_new_ip_type(IPADDR_TYPE_ANY)};

                  if (!server_backing) {
                      return nullptr;
                  }

                  if (::tcp_bind(server_backing.get(), NULL, port)) {
                      return nullptr;
                  }

                  // Enables the ability to accept incoming connections
                  server->server_handle = ServerClient::TcpHandle{
                      ::tcp_listen(server_backing.get())};
                  if (server->server_handle) {
                      // when tcp_listen succeeds, it internall frees what we
                      // gave it, which is terrible for C++ ownership semantics,
                      // but that's how C APIs be sometimes
                      std::ignore = server_backing.release();
                  } else {
                      return nullptr;
                  }
              }

              ::tcp_arg(server->server_handle.get(), server.get());

              // should invoke move ctor/assignment
              return server;
          }(tcp_port)} {}

std::optional<TcpServer> TcpServerInternals<true>::Create(
    WifiConfig config, Wifi const&) noexcept {
    // the existence of a Wifi reference guarantees us WiFi has been globally
    // initialized
    TcpServer conn{config.tcp_port};

    if (config.timeout.has_value()) {
        if (::cyw43_arch_wifi_connect_timeout_ms(
                config.cred.ssid,      //
                config.cred.password,  //
                anon_wifi_connection::RawAuthInt(config.auth),
                config.timeout.value())) {
            return std::nullopt;
        } else {
            return conn;
        }
    } else {
        // blocks until connection
        // Copy elision (URVO) should be guaranteed here, and avoid the
        // copy or move ctors. Those are deleted so this will fail to
        // compile if that expected behavior breaks
        if (::cyw43_arch_wifi_connect_blocking(
                config.cred.ssid,      //
                config.cred.password,  //
                anon_wifi_connection::RawAuthInt(config.auth))) {
            return std::nullopt;
        } else {
            return conn;
        }
    }
}

}  // namespace detail
}  // namespace pico::net
