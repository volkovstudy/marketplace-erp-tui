#pragma once

#include <optional>
#include <vector>

#include "models/Client.h"

class ClientRepository {
 public:
  using ClientId = int;

  virtual ~ClientRepository() = default;

  virtual std::vector<Client>& getAll() = 0;
  virtual const std::vector<Client>& getAll() const = 0;

  virtual std::optional<Client> getById(int id) const = 0;

  virtual ClientId save(Client client) = 0;
};
