#pragma once

#include <gmock/gmock.h>

#include <vector>

#include "models/Product.h"
#include "repositories/products-repository.hpp"

class MockProductsRepository : public ProductsRepository {
 public:
  MOCK_METHOD(std::vector<Product>, getForOrderId, (int), (const));
  MOCK_METHOD(void, save, (const std::vector<Product>&, int));
};
