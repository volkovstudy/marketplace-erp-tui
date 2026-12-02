#pragma once

#include <istream>
#include <memory>
#include <ostream>

#include "repositories/client-repository.hpp"

class ClientDialog {
 public:
  explicit ClientDialog(std::ostream& out, std::istream& in,
                        std::shared_ptr<ClientRepository> repo);

  void openManagement();
  void addNewClient();
  void listAllClients();

 private:
  std::ostream& out_;
  std::istream& in_;

  std::shared_ptr<ClientRepository> repo_;
};
