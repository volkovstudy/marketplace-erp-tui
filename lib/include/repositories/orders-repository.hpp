#pragma once

#include <vector>

#include "models/Order.h"

class OrdersRepository {
 public:
  using OrderId = int;

  virtual ~OrdersRepository() = default;

  virtual const std::vector<Order>& getAll() const = 0;

  virtual OrderId save(Order order) = 0;
};
