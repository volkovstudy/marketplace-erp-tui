#pragma once

#include <memory>
#include <vector>

#include "csv/reader.h"
#include "csv/writer.h"
#include "models/Product.h"
#include "repositories/products-repository.hpp"

class ProductsCsvRepository : public ProductsRepository {
 public:
  explicit ProductsCsvRepository(std::unique_ptr<csv::Reader> reader,
                                 std::unique_ptr<csv::Writer> writer);

  std::vector<Product> getForOrderId(int id) const override;

  void save(const std::vector<Product>& products, int order_id) override;

 private:
  std::unique_ptr<csv::Reader> csv_reader_;
  std::unique_ptr<csv::Writer> csv_writer_;
};
