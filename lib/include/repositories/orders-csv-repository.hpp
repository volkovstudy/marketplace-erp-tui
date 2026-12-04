#pragma once

#include <memory>
#include <vector>

#include "csv/reader.h"
#include "csv/writer.h"
#include "models/Order.h"
#include "repositories/client-repository.hpp"
#include "repositories/orders-repository.hpp"
#include "repositories/products-repository.hpp"
#include "services/id-service.hpp"

class OrdersCsvRepository : public OrdersRepository {
 public:
  explicit OrdersCsvRepository(
      std::unique_ptr<csv::Reader> reader, std::unique_ptr<csv::Writer> writer,
      std::shared_ptr<ClientRepository> client_repo,
      std::shared_ptr<ProductsRepository> products_repo,
      std::shared_ptr<IdService> id_service);

  const std::vector<Order>& getAll() const override;

  OrdersRepository::OrderId save(Order order) override;

 private:
  std::vector<Order> orders_;

  std::unique_ptr<csv::Reader> csv_reader_;
  std::unique_ptr<csv::Writer> csv_writer_;

  std::shared_ptr<ClientRepository> client_repo_;
  std::shared_ptr<ProductsRepository> products_repo_;
  std::shared_ptr<IdService> id_service_;
};
