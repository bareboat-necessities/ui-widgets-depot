// Copyright (c) 2027 Mikhail Grushinskiy

#pragma once

#include "uwd/controls/text_input.hpp"

#include <cstdint>
#include <optional>
#include <string_view>

namespace uwd {

// Like TextInput, keep incomplete edits visible. Check the current value in
// a Form validator. None of these controls resolves names or opens sockets.
class HostInput : public TextInput {
public:
  // A name, dotted IPv4 address or bracketed IPv6 literal, without a port.
  explicit HostInput(std::string_view text = {}) : TextInput(text, InputKind::host) { set_max_length(256); }
  bool valid() const;

  // Also accepts an optional :port, e.g. the authority from a URL.
  static bool valid_server(std::string_view address);
};

class IPv4Input : public TextInput {
public:
  explicit IPv4Input(std::string_view text = {}) : TextInput(text, InputKind::ipv4) { set_max_length(15); }
  bool valid() const;
};

class PortInput : public TextInput {
public:
  explicit PortInput(std::string_view text = {}) : TextInput(text, InputKind::digits) { set_max_length(5); }
  // Decimal ports 1 through 65535. Never round or clamp an invalid port.
  std::optional<std::uint16_t> value() const;
};

} // namespace uwd
