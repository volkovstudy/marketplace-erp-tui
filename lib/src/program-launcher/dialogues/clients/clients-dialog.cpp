#include "program-launcher/dialogues/clients/clients-dialog.hpp"

#include <cstdint>
#include <istream>
#include <memory>
#include <ostream>
#include <print>
#include <string>
#include <utility>
#include <vector>

#include "program-launcher/dialogues/Menus.h"
#include "program-launcher/dialogues/clients/clients-adding-dialog.hpp"
#include "repositories/client-repository.hpp"
#include "table-printer/TablePrinter.h"

namespace {

enum class SectionAction : std::uint8_t { AddNew, ListAll, Quit };

constexpr menus::Menu<SectionAction, 3> kSectionMenu{
    {{'a', "(A)dd new client", SectionAction::AddNew},
     {'l', "(L)ist all clients", SectionAction::ListAll},
     {'q', "(Q)uit from the section", SectionAction::Quit}}};

enum class ListAction : std::uint8_t { Quit };

constexpr menus::Menu<ListAction, 1> kListMenu{
    {{'q', "(Q)uit from the section", ListAction::Quit}}};

}  // namespace

ClientsDialog::ClientsDialog(std::ostream& out, std::istream& in,
                             std::shared_ptr<ClientRepository> repo)
    : out_(out), in_(in), repo_(std::move(repo)) {}

void ClientsDialog::openManagement() {
  std::print(out_, "You opened clients management section. ");

  while (true) {
    menus::PrintMenu(out_, kSectionMenu);

    switch (menus::ReadChoice(out_, in_, kSectionMenu)
                .value_or(SectionAction::Quit)) {
      using enum SectionAction;

      case AddNew:
        utils::PrintDelimiter(out_);
        addNewClient();
        break;

      case ListAll:
        utils::PrintDelimiter(out_);
        listAllClients();
        break;

      case Quit:
        std::println(out_, "\nYou left clients management section.");
        utils::PrintDelimiter(out_);
        return;
    }

    utils::PrintDelimiter(out_);
    std::println(out_, "You came back to the clients management section.");
  }
}

void ClientsDialog::addNewClient() {
  ClientsAddingDialog dialog(out_, in_, repo_);
  dialog.addClient();
}

void ClientsDialog::listAllClients() {
  const std::vector<Client>& clients = repo_->getAll();

  if (clients.empty()) {
    std::println(out_, "There are no clients!");
    return;
  }

  std::println(out_, "All clients:");

  TablePrinter printer(out_);
  printer.print(clients);
  std::println(out_, "");

  menus::PrintMenu(out_, kListMenu);

  menus::ReadChoice(out_, in_, kListMenu);
}
