// Copyright (c) 2027 Mikhail Grushinskiy

#include "uwd/controls/network_input.hpp"

#include <charconv>

namespace uwd {
namespace {

std::optional<std::uint16_t> port_number(std::string_view text) {
  if (text.empty()) return {};
  std::uint16_t port{};
  const auto end = text.data() + text.size();
  const auto result = std::from_chars(text.data(), end, port);
  if (result.ec != std::errc{} || result.ptr != end || !port) return {};
  return port;
}

bool ipv4(std::string_view text) {
  for (int i = 0; i < 4; ++i) {
    const auto dot = text.find('.');
    if ((dot == text.npos) != (i == 3)) return false;
    const auto part = text.substr(0, dot);
    if (part.empty() || part.size() > 3 || (part.size() > 1 && part.front() == '0')) return false;
    unsigned octet{};
    const auto end = part.data() + part.size();
    const auto result = std::from_chars(part.data(), end, octet);
    if (result.ec != std::errc{} || result.ptr != end || octet > 255) return false;
    if (dot != text.npos) text.remove_prefix(dot + 1);
  }
  return true;
}

// Count 16-bit groups on either side of a possible "::". An embedded IPv4
// address may occupy the final two groups. Keep core independent of socket APIs.
int groups(std::string_view text, bool allow_ipv4) {
  if (text.empty()) return 0;
  int count = 0;
  for (;;) {
    const auto colon = text.find(':');
    const auto part = text.substr(0, colon);
    if (allow_ipv4 && colon == text.npos && ipv4(part)) return count + 2;
    if (part.empty() || part.size() > 4 || part.find_first_not_of("0123456789abcdefABCDEF") != part.npos) return -1;
    ++count;
    if (colon == text.npos) return count;
    text.remove_prefix(colon + 1);
  }
}

bool host(std::string_view text) {
  // Each label has a length byte and the wire name ends in a root byte.
  // Without a trailing dot the maximum presentation length is 253 bytes.
  if (text.empty() || text.size() > 253) return false;
  if (text.starts_with('[') && text.ends_with(']')) {
    text = text.substr(1, text.size() - 2);
    const auto split = text.find("::");
    if (split == text.npos) return groups(text, true) == 8;
    const auto left = groups(text.substr(0, split), false);
    const auto right = groups(text.substr(split + 2), true);
    return left >= 0 && right >= 0 && left + right < 8;
  }
  if (text.find_first_not_of("0123456789.") == text.npos) return ipv4(text);
  if (text.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789.-_") != text.npos) return false;
  for (;;) {
    const auto dot = text.find('.');
    const auto label = text.substr(0, dot);
    if (label.empty() || label.size() > 63 || label.front() == '-' || label.back() == '-') return false;
    if (dot == text.npos) return true;
    text.remove_prefix(dot + 1);
  }
}

} // namespace

bool HostInput::valid() const { return host(text()); }

bool HostInput::valid_server(std::string_view address) {
  const auto colon = address.rfind(':');
  if (colon == address.npos || address.ends_with(']')) return host(address);
  return host(address.substr(0, colon)) && port_number(address.substr(colon + 1)).has_value();
}

bool IPv4Input::valid() const { return ipv4(text()); }

std::optional<std::uint16_t> PortInput::value() const { return port_number(text()); }

} // namespace uwd
