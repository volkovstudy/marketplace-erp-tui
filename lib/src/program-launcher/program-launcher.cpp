#include "program-launcher/program-launcher.hpp"

#include <istream>
#include <memory>
#include <ostream>
#include <print>
#include <string>

#include "csv/file-reader.h"
#include "csv/file-writer.h"
#include "program-launcher/dialogues/Menus.h"
#include "program-launcher/dialogues/clients/clients-dialog.hpp"
#include "program-launcher/dialogues/orders/orders-dialog.hpp"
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

enum class SectionAction { OpenClients, OpenOrders, Quit };

constexpr menus::Menu<SectionAction, 3> kMenu{
    {{'c', "(C)lients management", SectionAction::OpenClients},
     {'o', "(O)rders management", SectionAction::OpenOrders},
     {'q', "(Q)uit", SectionAction::Quit}}};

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
  std::print(out_, "Hello! ");

  while (true) {
    menus::PrintMenu(out_, kMenu);

    switch (menus::ReadChoice(out_, in_, kMenu).value_or(SectionAction::Quit)) {
      case SectionAction::OpenClients:
        utils::PrintDelimiter(out_);
        openClientsDialog();
        break;

      case SectionAction::OpenOrders:
        utils::PrintDelimiter(out_);
        openOrdersDialog();
        break;

      case SectionAction::Quit:
        std::println(out_, "\nBye!");
        return;
    }

    std::println(out_, "You came back to the main section.");
  }
}

void ProgramLauncher::openClientsDialog() {
  ClientsDialog dialog(out_, in_, clients_repo_);
  dialog.openManagement();
}

void ProgramLauncher::openOrdersDialog() {
  OrdersDialog dialog{out_, in_, orders_repo_, clients_repo_};
  dialog.openManagement();
}
