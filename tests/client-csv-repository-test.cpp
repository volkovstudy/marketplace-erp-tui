#include "repositories/client-csv-repository.hpp"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <memory>
#include <optional>
#include <vector>

#include "mocks/mock-id-service.h"
#include "mocks/mock-reader.h"
#include "mocks/mock-writer.h"
#include "models/Property.h"

namespace {

using ::testing::ElementsAre;
using ::testing::ElementsAreArray;
using ::testing::Optional;
using ::testing::Return;
using ::testing::StrictMock;

constexpr ClientRepository::ClientId kGeneratedId = 50;

std::vector<Property> MakeProperties(const Client& client) {
  return {{"id", {std::to_string(client.getId())}},
          {"fullName", {client.getFullName()}},
          {"email", {client.getEmail()}}};
}

class ClientCsvRepositoryTests : public testing::Test {
 protected:
  void ExpectEmptyStorage() const { ExpectStorage({}); }

  void ExpectStorageContains(const Client& client) const {
    ExpectStorage(MakeProperties(client));
  }

  void ExpectWriteOf(const Client& client) const {
    EXPECT_CALL(*writer_, write(ElementsAreArray(MakeProperties(client))));
  }

  void ExpectNextId(ClientRepository::ClientId id) const {
    EXPECT_CALL(*id_service_, getNextId()).WillOnce(Return(id));
  }

  ClientCsvRepository CreateRepository() {
    return ClientCsvRepository{std::move(reader_), std::move(writer_),
                               id_service_};
  }

 private:
  void ExpectStorage(std::vector<Property>&& stored) const {
    EXPECT_CALL(*reader_, getAllProperties())
        .WillOnce(Return(std::move(stored)));
  }

  std::unique_ptr<StrictMock<MockReader>> reader_ =
      std::make_unique<StrictMock<MockReader>>();
  std::unique_ptr<StrictMock<MockWriter>> writer_ =
      std::make_unique<StrictMock<MockWriter>>();
  std::shared_ptr<StrictMock<MockIdService>> id_service_ =
      std::make_shared<StrictMock<MockIdService>>();
};

}  // namespace

TEST_F(ClientCsvRepositoryTests, Save_EmptyStorageAndUseOwnId_WritesAllFields) {
  const Client client{1, "Foo", "foo@example.com"};

  ExpectEmptyStorage();
  ExpectWriteOf(client);
  ClientCsvRepository repository = CreateRepository();

  const ClientRepository::ClientId id = repository.save(client);

  EXPECT_EQ(id, 1);
}

TEST_F(ClientCsvRepositoryTests,
       Save_EmptyStorageAndUseConfigId_WritesAllFields) {
  const Client client{"Foo", "foo@example.com"};

  ExpectEmptyStorage();
  ExpectNextId(kGeneratedId);
  ExpectWriteOf({kGeneratedId, "Foo", "foo@example.com"});
  ClientCsvRepository repository = CreateRepository();

  const ClientRepository::ClientId id = repository.save(client);

  EXPECT_EQ(id, kGeneratedId);
}

TEST_F(ClientCsvRepositoryTests, GetAll_OneClientInStorage_ReturnsThatClient) {
  const Client client{1, "Foo", "foo@example.com"};

  ExpectStorageContains(client);
  const ClientCsvRepository repository = CreateRepository();

  EXPECT_THAT(repository.getAll(), ElementsAre(client));
}

TEST_F(ClientCsvRepositoryTests, GetById_OneClientInStorage_ReturnsThatClient) {
  const Client client{1, "Foo", "foo@example.com"};

  ExpectStorageContains(client);
  const ClientCsvRepository repository = CreateRepository();

  EXPECT_THAT(repository.getById(1), Optional(client));
}

TEST_F(ClientCsvRepositoryTests, GetById_EmptyStorage_ReturnsEmptyOptional) {
  ExpectEmptyStorage();
  const ClientCsvRepository repository = CreateRepository();

  EXPECT_EQ(repository.getById(1), std::nullopt);
}
