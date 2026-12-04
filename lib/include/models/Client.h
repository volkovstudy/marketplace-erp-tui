#pragma once

#include <format>
#include <ostream>
#include <print>
#include <ranges>
#include <string>
#include <string_view>

class Client {
 public:
  Client() = default;
  Client(std::string_view full_name, std::string_view email);
  Client(int id, std::string_view full_name, std::string_view email);

  int getId() const;
  void setId(int id);

  const std::string& getFullName() const;
  void setFullName(std::string_view full_name);

  const std::string& getEmail() const;
  void setEmail(std::string_view email);

  bool operator==(const Client& other) const = default;

 private:
  int id_ = -1;
  std::string full_name_{};
  std::string email_{};
};

std::ostream& operator<<(std::ostream& out, const Client& client);

template <>
struct std::formatter<Client> : std::formatter<std::string> {
  auto format(const Client& client, std::format_context& ctx) const {
    return std::formatter<std::string>::format(
        std::format("{} <{}>", client.getFullName(), client.getEmail()), ctx);
  }
};
