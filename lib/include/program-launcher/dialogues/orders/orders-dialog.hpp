#pragma once

#include <istream>
#include <memory>
#include <ostream>

#include "repositories/client-repository.hpp"
#include "repositories/orders-repository.hpp"

class OrdersDialog {
 public:
  explicit OrdersDialog(std::ostream& out, std::istream& in,
                        std::shared_ptr<OrdersRepository> orders_repo,
                        std::shared_ptr<ClientRepository> clients_repo);

  void openManagement();
  void addNewOrder();
  void listAllOrders() const;

 private:
  std::ostream& out_;
  std::istream& in_;

  std::shared_ptr<OrdersRepository> orders_repo_;
  std::shared_ptr<ClientRepository> clients_repo_;
};
