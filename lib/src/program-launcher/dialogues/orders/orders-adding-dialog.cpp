#include "program-launcher/dialogues/orders/orders-adding-dialog.hpp"

#include <cstddef>
#include <istream>
#include <memory>
#include <ostream>
#include <print>
#include <ranges>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "models/Client.h"
#include "models/Order.h"
#include "program-launcher/dialogues/Menus.h"
#include "repositories/client-repository.hpp"
#include "repositories/orders-repository.hpp"
#include "utils/Utils.h"

namespace {

constexpr char kYesChar = 'y';
constexpr char kNoChar = 'n';
constexpr char kEditChar = 'e';
constexpr char kCancelChar = 'c';

enum class ConfirmAction { Yes, No };

constexpr menus::Menu<ConfirmAction, 2> kConfirmMenu{
    {{'y', "(Y)es", ConfirmAction::Yes}, {'n', "(N)o", ConfirmAction::No}}};

enum class CreationAction { Create, Edit, Cancel };

constexpr menus::Menu<CreationAction, 3> kCreationMenu{
    {{'y', "(Y)es", CreationAction::Create},
     {'e', "(E)dit", CreationAction::Edit},
     {'c', "(C)ancel", CreationAction::Cancel}}};

void PrintAllClients(std::ostream& out, const std::vector<Client>& clients) {
  for (auto [idx, client] : std::views::enumerate(clients)) {
    std::println(out, "{}) {}", idx + 1, client);
  }
}

const Client& ChooseClient(std::ostream& out, std::istream& in,
                           const std::vector<Client>& clients) {
  std::println(out, "All clients:");
  PrintAllClients(out, clients);

  std::size_t index = 0;
  while (true) {
    std::print(out, "Choose a client (1 — {}): ", clients.size());

    std::string input;
    std::getline(in, input);

    try {
      const int number = std::stoi(input);

      if (number > clients.size()) {
        std::println(out, "There are fewer clients!");
        continue;
      }

      index = number - 1;
      break;
    } catch (std::invalid_argument&) {
      std::println(out, "Write a number!");
    } catch (std::out_of_range&) {
      std::println(out, "Write a smaller number!");
    }
  }

  return clients.at(index);
}

Product ReadProduct(std::ostream& out, std::istream& in) {
  std::string name;
  std::print(out, "Name: ");
  while (name.empty()) {
    std::getline(in, name);
  }

  int amount = -1;
  while (amount < 0) {
    std::print(out, "Amount: ");
    std::string input;
    std::getline(in, input);

    try {
      amount = std::stoi(input);
    } catch (std::invalid_argument&) {
      amount = -1;
      std::println(out, "Write a number!");
    } catch (std::out_of_range&) {
      amount = -1;
      std::println(out, "Write a smaller number!");
    }
  }

  return {name, amount};
}

Order ReadOrderDetails(std::ostream& out, std::istream& in,
                       const std::vector<Client>& clients) {
  if (clients.empty()) throw std::invalid_argument{"Empty clients!"};

  const Client& client = ChooseClient(out, in, clients);

  std::vector<Product> products;
  std::println(out, "\nWrite the products: ");
  products.emplace_back(ReadProduct(out, in));

  while (true) {
    using enum ConfirmAction;

    static const std::string kQuestion = "Do you want to add one more?";
    switch (menus::ReadChoice(out, in, kConfirmMenu, kQuestion).value_or(No)) {
      case Yes:
        std::println(out);
        products.emplace_back(ReadProduct(out, in));
        break;
      case No:
        return {client, products};
    }
  }
}

void PrintProducts(std::ostream& out, const std::vector<Product>& products) {
  for (const auto& product : products) {
    const int amount = product.getAmount();

    std::print(out, "{} — {}", product.getName(), amount);

    if (amount == 1) {
      std::print(out, " unit");
    } else {
      std::print(out, " units");
    }

    std::println(out);
  }
}

}  // namespace

OrdersAddingDialog::OrdersAddingDialog(
    std::ostream& out, std::istream& in,
    std::shared_ptr<OrdersRepository> orders_repo,
    std::shared_ptr<ClientRepository> clients_repo)
    : out_(out),
      in_(in),
      orders_repo_(std::move(orders_repo)),
      clients_repo_(std::move(clients_repo)) {}

void OrdersAddingDialog::addOrder() {
  std::println(out_, "Now you're going to add new order.\n");

  while (true) {
    Order order;

    try {
      order = ReadOrderDetails(out_, in_, clients_repo_->getAll());
    } catch (std::invalid_argument&) {
      std::println(out_, "There are no clients! Add new client!");
      return;
    }

    utils::PrintDelimiter(out_);

    std::println(out_, "Well, check the information about new order:\n");
    std::println(out_, "Client: {}", order.getClient());
    std::println(out_, "Products:");
    PrintProducts(out_, order.getProducts());

    menus::PrintMenu(out_, kCreationMenu, "Is it right?");

    using enum CreationAction;
    switch (menus::ReadChoice(out_, in_, kCreationMenu).value_or(Cancel)) {
      case Create:
        orders_repo_->save(order);
        std::println(out_, "\nOrder saved.");
        return;

      case Edit:
        utils::PrintDelimiter(out_);
        break;

      case Cancel:
        std::println(out_, "\nYou left adding new order.");
        return;
    }
  }
}
