#pragma once

#include <gmock/gmock.h>

#include <optional>
#include <vector>

#include "models/Client.h"
#include "repositories/client-repository.hpp"

class MockClientRepository : public ClientRepository {
 public:
  MOCK_METHOD(std::vector<Client>&, getAll, ());
  MOCK_METHOD(const std::vector<Client>&, getAll, (), (const));
  MOCK_METHOD(std::optional<Client>, getById, (int), (const));
  MOCK_METHOD(ClientRepository::ClientId, save, (Client));
};
