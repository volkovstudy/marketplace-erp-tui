#include "repositories/client-csv-repository.hpp"

#include <memory>
#include <optional>
#include <ranges>
#include <string>
#include <utility>
#include <vector>

#include "csv/reader.h"
#include "csv/writer.h"
#include "models/Client.h"
#include "models/Property.h"
#include "services/id-service.hpp"
#include "utils/Utils.h"

namespace {

void Write(const Client& client, csv::Writer& csv_writer) {
  Property id("id", {std::to_string(client.getId())});
  Property fullName("fullName", {client.getFullName()});
  Property email("email", {client.getEmail()});

  csv_writer.write({id, fullName, email});
}

std::vector<Client> ReadClients(const csv::Reader& csv_reader) {
  const std::vector<Property> data = csv_reader.getAllProperties();

  if (data.empty()) return {};

  const auto& ids = utils::FindColumn("id", data).getValues();
  const auto& names = utils::FindColumn("fullName", data).getValues();
  const auto& emails = utils::FindColumn("email", data).getValues();

  return std::views::zip(ids, names, emails) |
         std::views::transform([](const auto& row) {
           auto [id, name, email] = row;
           return Client{utils::MapStringToInt(id), name, email};
         }) |
         std::ranges::to<std::vector>();
}

}  // namespace

ClientCsvRepository::ClientCsvRepository(std::unique_ptr<csv::Reader> reader,
                                         std::unique_ptr<csv::Writer> writer,
                                         std::shared_ptr<IdService> id_service)
    : clients_(ReadClients(*reader)),
      csv_reader_(std::move(reader)),
      csv_writer_(std::move(writer)),
      id_service_(std::move(id_service)) {}

std::vector<Client>& ClientCsvRepository::getAll() { return clients_; }

const std::vector<Client>& ClientCsvRepository::getAll() const {
  return clients_;
}

std::optional<Client> ClientCsvRepository::getById(int id) const {
  const auto it = std::ranges::find(clients_, id, &Client::getId);

  return it == clients_.end() ? std::nullopt : std::optional{*it};
}

ClientRepository::ClientId ClientCsvRepository::save(Client client) {
  const ClientId id =
      client.getId() == -1 ? id_service_->getNextId() : client.getId();
  client.setId(id);

  const Client& stored = clients_.emplace_back(std::move(client));

  Write(stored, *csv_writer_);

  return id;
}
