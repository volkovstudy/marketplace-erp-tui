#pragma once

#include <istream>
#include <memory>
#include <ostream>
#include <string>

#include "csv/file-reader.h"
#include "csv/file-writer.h"
#include "repositories/client-csv-repository.hpp"
#include "repositories/orders-csv-repository.hpp"
#include "repositories/products-csv-repository.hpp"
#include "services/id-csv-service.hpp"

static const std::string kConfigFile = "marketplace-erp/config.csv";
static const std::string kClientsFile = "marketplace-erp/clients.csv";
static const std::string kProductsFile = "marketplace-erp/products.csv";
static const std::string kOrdersFile = "marketplace-erp/orders.csv";

class ProgramLauncher {
 public:
  explicit ProgramLauncher(std::ostream& out, std::istream& in);

  void start();

 private:
  void printProgramSections();
  bool handleUserChoice();

  std::ostream& out_;
  std::istream& in_;

  std::shared_ptr<IdCsvService> id_service_ = std::make_shared<IdCsvService>(
      csv::FileReader{kConfigFile},
      std::make_unique<csv::FileWriter>(kConfigFile));

  std::shared_ptr<ClientCsvRepository> clients_repo_ =
      std::make_shared<ClientCsvRepository>(
          std::make_unique<csv::FileReader>(kClientsFile),
          std::make_unique<csv::FileWriter>(kClientsFile), id_service_);

  std::shared_ptr<ProductsCsvRepository> products_repo_ =
      std::make_shared<ProductsCsvRepository>(
          std::make_unique<csv::FileReader>(kProductsFile),
          std::make_unique<csv::FileWriter>(kProductsFile));

  std::shared_ptr<OrdersCsvRepository> orders_repo_ =
      std::make_shared<OrdersCsvRepository>(
          std::make_unique<csv::FileReader>(kOrdersFile),
          std::make_unique<csv::FileWriter>(kOrdersFile), clients_repo_,
          products_repo_, id_service_);
};
