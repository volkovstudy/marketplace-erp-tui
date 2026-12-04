#pragma once

#include <istream>
#include <memory>
#include <ostream>
#include <string>

#include "models/Client.h"
#include "repositories/client-repository.hpp"

class ClientAddingDialog {
 public:
  explicit ClientAddingDialog(std::ostream& out, std::istream& in,
                              std::shared_ptr<ClientRepository> repo);

  void addClient();

 private:
  Client readClientDetails();

  std::ostream& out_;
  std::istream& in_;

  std::shared_ptr<ClientRepository> repo_;
};
