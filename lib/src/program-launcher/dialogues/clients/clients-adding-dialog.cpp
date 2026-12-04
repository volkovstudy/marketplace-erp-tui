#include "program-launcher/dialogues/clients/clients-adding-dialog.hpp"

#include <cstdint>
#include <memory>
#include <print>
#include <string>
#include <utility>

#include "models/Client.h"
#include "program-launcher/dialogues/Menus.h"
#include "repositories/client-repository.hpp"
#include "utils/Utils.h"

namespace {

constexpr char kTab = '\t';

enum class CreationAction : std::uint8_t { Create, Edit, Cancel };

constexpr menus::Menu<CreationAction, 3> kMenu{
    {{'y', "(Y)es", CreationAction::Create},
     {'e', "(E)dit", CreationAction::Edit},
     {'c', "(C)ancel", CreationAction::Cancel}}};

}  // namespace

ClientsAddingDialog::ClientsAddingDialog(std::ostream& out, std::istream& in,
                                         std::shared_ptr<ClientRepository> repo)
    : out_(out), in_(in), repo_(std::move(repo)) {}

void ClientsAddingDialog::addClient() {
  std::print(out_, "Now you're going to add new client.\n");

  Client client = readClientDetails();

  while (true) {
    utils::PrintDelimiter(out_);

    std::println(out_, "Well, check the information about new client:");
    std::println(out_, "Name{}{}", kTab, client.getFullName());
    std::println(out_, "Email{}{}", kTab, client.getEmail());

    menus::PrintMenu(out_, kMenu, "\nIs it right?");

    switch (
        menus::ReadChoice(out_, in_, kMenu).value_or(CreationAction::Cancel)) {
      case CreationAction::Create:
        repo_->save(std::move(client));
        std::println(out_, "\nClient added.");
        return;

      case CreationAction::Edit:
        utils::PrintDelimiter(out_);
        client = readClientDetails();
        break;

      case CreationAction::Cancel:
        std::println(out_, "\nYou left adding new client.");
        return;
    }
  }
}

Client ClientsAddingDialog::readClientDetails() {
  std::string name;
  std::print(out_, "Write the name: ");
  while (name.empty()) {
    std::getline(in_, name);
  }

  std::string email;
  std::print(out_, "Write the email: ");
  while (email.empty()) {
    in_ >> email;
  }

  return Client(std::move(name), std::move(email));
}
