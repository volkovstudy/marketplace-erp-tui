#pragma once

#include <memory>
#include <vector>

#include "csv/reader.h"
#include "csv/writer.h"
#include "models/Product.h"

class ProductsRepository {
 public:
  explicit ProductsRepository(std::unique_ptr<csv::Reader> reader,
                              std::unique_ptr<csv::Writer> writer);

  std::vector<Product> getForOrderId(int id) const;

  void save(const std::vector<Product>& products, int order_id);

 private:
  std::unique_ptr<csv::Reader> csv_reader_;
  std::unique_ptr<csv::Writer> csv_writer_;
};
