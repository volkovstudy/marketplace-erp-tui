#pragma once

#include <ostream>
#include <string>
#include <string_view>

class Product {
 public:
  Product(std::string_view name, int amount);

  const std::string& getName() const;
  void setName(std::string_view name);

  int getAmount() const;
  void setAmount(int amount);

  bool operator==(const Product& other) const = default;

 private:
  std::string name_;
  int amount_;
};

std::ostream& operator<<(std::ostream& out, const Product& p);
