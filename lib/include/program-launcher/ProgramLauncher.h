#pragma once

#include <istream>
#include <memory>
#include <ostream>
#include <string>

#include "csv/file-reader.h"
#include "csv/file-writer.h"
#include "file-services/ConfigurationService.h"
#include "repositories/ClientRepository.h"
#include "repositories/OrderRepository.h"
#include "repositories/ProductsRepository.h"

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

  ConfigurationService config_service_{
      csv::FileReader{kConfigFile},
      std::make_unique<csv::FileWriter>(kConfigFile)};

  ClientRepository clients_repo_{
      std::make_unique<csv::FileReader>(kClientsFile),
      std::make_unique<csv::FileWriter>(kClientsFile), config_service_};

  ProductsRepository products_repo_{
      std::make_unique<csv::FileReader>(kProductsFile),
      std::make_unique<csv::FileWriter>(kProductsFile)};

  OrderRepository orders_repo_{std::make_unique<csv::FileReader>(kOrdersFile),
                               std::make_unique<csv::FileWriter>(kOrdersFile),
                               clients_repo_, products_repo_, config_service_};
};
