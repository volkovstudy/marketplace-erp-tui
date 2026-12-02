#pragma once

#include <memory>

#include "repositories/OrderRepository.h"
#include "repositories/client-repository.hpp"

class OrdersDialog {
 public:
  explicit OrdersDialog(OrderRepository& orders_repo,
                        std::shared_ptr<ClientRepository> clients_repo);

  void openManagementDialog();
  void addNewOrder();
  void listAllOrders();

 private:
  bool getChoiceAndExecuteActionAndReturnQuitResult();

  OrderRepository& orders_repo_;
  std::shared_ptr<ClientRepository> clients_repo_;
};
