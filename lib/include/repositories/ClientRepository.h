#pragma once

#include <memory>
#include <optional>
#include <vector>

#include "csv/reader.h"
#include "csv/writer.h"
#include "models/Client.h"
#include "services/id-service.hpp"

class ClientRepository {
 public:
  using ClientId = int;

  explicit ClientRepository(std::unique_ptr<csv::Reader> reader,
                            std::unique_ptr<csv::Writer> writer,
                            std::shared_ptr<IdService> id_service);

  std::vector<Client>& getAll();
  const std::vector<Client>& getAll() const;

  std::optional<Client> getById(int id) const;

  ClientId save(Client client);

 private:
  std::vector<Client> clients_;

  std::unique_ptr<csv::Reader> csv_reader_;
  std::unique_ptr<csv::Writer> csv_writer_;
  std::shared_ptr<IdService> id_service_;
};
