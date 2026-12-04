#include "program-launcher/dialogues/orders/orders-dialog.hpp"

#include <cstdint>
#include <istream>
#include <memory>
#include <ostream>
#include <print>
#include <utility>
#include <vector>

#include "program-launcher/dialogues/Menus.h"
#include "program-launcher/dialogues/orders/orders-adding-dialog.hpp"
#include "repositories/client-repository.hpp"
#include "repositories/orders-repository.hpp"
#include "table-printer/TablePrinter.h"
#include "utils/Utils.h"

namespace {

enum class SectionAction : std::uint8_t { Add, List, Quit };

constexpr menus::Menu<SectionAction, 3> kSectionMenu{
    {{'a', "(A)dd new order", SectionAction::Add},
     {'l', "(L)ist all orders", SectionAction::List},
     {'q', "(Q)uit from the section", SectionAction::Quit}}};

enum class ListAction : std::uint8_t { Quit };

constexpr menus::Menu<ListAction, 1> kListMenu{
    {{'q', "(Q)uit", ListAction::Quit}}};

}  // namespace

OrdersDialog::OrdersDialog(std::ostream& out, std::istream& in,
                           std::shared_ptr<OrdersRepository> orders_repo,
                           std::shared_ptr<ClientRepository> clients_repo)
    : out_(out),
      in_(in),
      orders_repo_(std::move(orders_repo)),
      clients_repo_(std::move(clients_repo)) {}

void OrdersDialog::openManagement() {
  std::print(out_, "You opened orders management section. ");

  while (true) {
    menus::PrintMenu(out_, kSectionMenu);

    switch (menus::ReadChoice(out_, in_, kSectionMenu)
                .value_or(SectionAction::Quit)) {
      case SectionAction::Add:
        utils::PrintDelimiter(out_);
        addNewOrder();
        break;

      case SectionAction::List:
        utils::PrintDelimiter(out_);
        listAllOrders();
        break;

      case SectionAction::Quit:
        std::println(out_, "\nYou left orders management section.");
        utils::PrintDelimiter(out_);
        return;
    }

    utils::PrintDelimiter(out_);

    std::println(out_, "You came back to the orders management section.");
  }
}

void OrdersDialog::addNewOrder() {
  OrdersAddingDialog dialog{out_, in_, orders_repo_, clients_repo_};
  dialog.addOrder();
}

void OrdersDialog::listAllOrders() const {
  const std::vector<Order>& orders = orders_repo_->getAll();

  if (orders.empty()) {
    std::println(out_, "There are no orders!");
    return;
  }

  std::println(out_, "All orders:");
  TablePrinter printer(out_);
  printer.print(orders);

  std::println(out_);
  menus::PrintMenu(out_, kListMenu);

  switch (menus::ReadChoice(out_, in_, kListMenu).value_or(ListAction::Quit)) {
    case ListAction::Quit:
      return;
  }
}
