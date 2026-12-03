#pragma once

#include <memory>

#include "repositories/client-repository.hpp"
#include "repositories/orders-repository.hpp"

class OrderAddingDialog {
 public:
  explicit OrderAddingDialog(std::shared_ptr<OrdersRepository> orders_repo,
                             std::shared_ptr<ClientRepository> clients_repo);

  void addOrder();

 private:
  std::shared_ptr<OrdersRepository> orders_repo_;
  std::shared_ptr<ClientRepository> clients_repo_;
};
