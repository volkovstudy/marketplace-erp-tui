#pragma once

#include <memory>

#include "csv/reader.h"
#include "csv/writer.h"
#include "models/Order.h"
#include "repositories/client-repository.hpp"
#include "repositories/products-repository.hpp"
#include "services/id-service.hpp"

class OrderRepository {
 public:
  using OrderId = int;

  explicit OrderRepository(std::unique_ptr<csv::Reader> reader,
                           std::unique_ptr<csv::Writer> writer,
                           std::shared_ptr<ClientRepository> client_repo,
                           std::shared_ptr<ProductsRepository> products_repo,
                           std::shared_ptr<IdService> id_service);

  std::vector<Order>& getAll();
  const std::vector<Order>& getAll() const;

  OrderId save(Order order);

 private:
  std::vector<Order> orders_;

  std::unique_ptr<csv::Reader> csv_reader_;
  std::unique_ptr<csv::Writer> csv_writer_;

  std::shared_ptr<ClientRepository> client_repo_;
  std::shared_ptr<ProductsRepository> products_repo_;
  std::shared_ptr<IdService> id_service_;
};
