#pragma once

#include <memory>
#include <optional>
#include <vector>

#include "csv/reader.h"
#include "csv/writer.h"
#include "models/Client.h"
#include "repositories/client-repository.hpp"
#include "services/id-service.hpp"

class ClientCsvRepository : public ClientRepository {
 public:
  explicit ClientCsvRepository(std::unique_ptr<csv::Reader> reader,
                               std::unique_ptr<csv::Writer> writer,
                               std::shared_ptr<IdService> id_service);

  std::vector<Client>& getAll() override;
  const std::vector<Client>& getAll() const override;

  std::optional<Client> getById(int id) const override;

  ClientId save(Client client) override;

 private:
  std::vector<Client> clients_;

  std::unique_ptr<csv::Reader> csv_reader_;
  std::unique_ptr<csv::Writer> csv_writer_;
  std::shared_ptr<IdService> id_service_;
};
