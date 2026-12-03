#pragma once

#include <vector>

#include "models/Product.h"

class ProductsRepository {
 public:
  virtual ~ProductsRepository() = default;

  virtual std::vector<Product> getForOrderId(int id) const = 0;

  virtual void save(const std::vector<Product>& products, int order_id) = 0;
};
