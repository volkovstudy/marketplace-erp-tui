#include "program-launcher/ProgramLauncher.h"

#include <istream>
#include <memory>
#include <ostream>
#include <string>

#include "csv/file-reader.h"
#include "csv/file-writer.h"
#include "program-launcher/dialogues/client/ClientDialog.h"
#include "program-launcher/dialogues/order/OrdersDialog.h"
#include "repositories/client-csv-repository.hpp"
#include "repositories/orders-csv-repository.hpp"
#include "repositories/products-csv-repository.hpp"
#include "services/id-csv-service.hpp"
#include "utils/Utils.h"

namespace {

constexpr std::string_view kIdsFile = "marketplace-erp/ids.csv";
constexpr std::string_view kClientsFile = "marketplace-erp/clients.csv";
constexpr std::string_view kProductsFile = "marketplace-erp/products.csv";
constexpr std::string_view kOrdersFile = "marketplace-erp/orders.csv";

const std::string kClientsManagementProgram = "c";
const std::string kOrdersManagementProgram = "o";
const std::string kQuitProgram = "q";

}  // namespace

ProgramLauncher::ProgramLauncher(std::ostream& out, std::istream& in)
    : out_(out),
      in_(in),
      id_service_(std::make_shared<IdCsvService>(
          csv::FileReader{kIdsFile},
          std::make_unique<csv::FileWriter>(kIdsFile))),
      clients_repo_(std::make_shared<ClientCsvRepository>(
          std::make_unique<csv::FileReader>(kClientsFile),
          std::make_unique<csv::FileWriter>(kClientsFile), id_service_)),
      products_repo_(std::make_shared<ProductsCsvRepository>(
          std::make_unique<csv::FileReader>(kProductsFile),
          std::make_unique<csv::FileWriter>(kProductsFile))),
      orders_repo_(std::make_shared<OrdersCsvRepository>(
          std::make_unique<csv::FileReader>(kOrdersFile),
          std::make_unique<csv::FileWriter>(kOrdersFile), clients_repo_,
          products_repo_, id_service_)) {}

void ProgramLauncher::start() {
  out_ << "Hello! ";
  printProgramSections();

  while (true) {
    bool doesUserWantToLeft = handleUserChoice();
    if (doesUserWantToLeft) return;

    out_ << "You came back to the main section." << std::endl;
    printProgramSections();
  }
}

void ProgramLauncher::printProgramSections() {
  out_ << "What do you want to open?" << std::endl << std::endl;

  out_ << "(C)lients management;" << std::endl;
  out_ << "(O)rders management;" << std::endl;
  out_ << "(Q)uit;" << std::endl;
}

bool ProgramLauncher::handleUserChoice() {
  while (true) {
    out_ << std::endl << "Your choice (C, O, Q): ";

    std::string program;
    in_ >> program;
    utils::toLowerCase(program);

    if (program == kClientsManagementProgram) {
      utils::PrintDelimiter(out_);

      ClientDialog dialog(out_, in_, clients_repo_);
      dialog.openManagement();

      return false;
    } else if (program == kOrdersManagementProgram) {
      utils::PrintDelimiter(out_);

      OrdersDialog dialog{orders_repo_, clients_repo_};
      dialog.openManagementDialog();

      return false;
    } else if (program == kQuitProgram) {
      out_ << std::endl << "Bye!" << std::endl;
      return true;
    } else {
      out_ << std::endl << "Wrong input. Try again." << std::endl;
    }
  }
}
