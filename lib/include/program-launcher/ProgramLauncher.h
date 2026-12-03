#pragma once

#include <istream>
#include <memory>
#include <ostream>

#include "repositories/client-csv-repository.hpp"
#include "repositories/orders-csv-repository.hpp"
#include "repositories/products-csv-repository.hpp"
#include "services/id-csv-service.hpp"

class ProgramLauncher {
 public:
  explicit ProgramLauncher(std::ostream& out, std::istream& in);

  void start();

 private:
  void printProgramSections();
  bool handleUserChoice();

  std::ostream& out_;
  std::istream& in_;

  std::shared_ptr<IdCsvService> id_service_;
  std::shared_ptr<ClientCsvRepository> clients_repo_;
  std::shared_ptr<ProductsCsvRepository> products_repo_;
  std::shared_ptr<OrdersCsvRepository> orders_repo_;
};
