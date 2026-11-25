#pragma once

#include <memory>

#include "csv/reader.h"
#include "csv/writer.h"
#include "file-services/ConfigurationService.h"
#include "models/Order.h"
#include "repositories/ClientRepository.h"
#include "repositories/ProductsRepository.h"

class OrderRepository {
 public:
  using OrderId = int;

  explicit OrderRepository(std::unique_ptr<csv::Reader> reader,
                           std::unique_ptr<csv::Writer> writer,
                           ClientRepository& client_repo,
                           ProductsRepository& products_repo,
                           ConfigurationService& config_service);

  std::vector<Order>& getAll();
  const std::vector<Order>& getAll() const;

  OrderId save(Order order);

 private:
  std::vector<Order> orders_;

  std::unique_ptr<csv::Reader> csv_reader_;
  std::unique_ptr<csv::Writer> csv_writer_;

  ClientRepository& client_repo_;
  ProductsRepository& products_repo_;
  ConfigurationService& config_service_;
};
