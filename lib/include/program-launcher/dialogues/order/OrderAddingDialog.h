#pragma once

#include <memory>

#include "repositories/OrderRepository.h"
#include "repositories/client-repository.hpp"

class OrderAddingDialog {
 public:
  explicit OrderAddingDialog(OrderRepository& orders_repo,
                             std::shared_ptr<ClientRepository> clients_repo);

  void addOrder();

 private:
  OrderRepository& orders_repo_;
  std::shared_ptr<ClientRepository> clients_repo_;
};
