#pragma once

#include <memory>

#include "repositories/client-repository.hpp"
#include "repositories/orders-repository.hpp"

class OrdersDialog {
 public:
  explicit OrdersDialog(std::shared_ptr<OrdersRepository> orders_repo,
                        std::shared_ptr<ClientRepository> clients_repo);

  void openManagementDialog();
  void addNewOrder();
  void listAllOrders();

 private:
  bool getChoiceAndExecuteActionAndReturnQuitResult();

  std::shared_ptr<OrdersRepository> orders_repo_;
  std::shared_ptr<ClientRepository> clients_repo_;
};
