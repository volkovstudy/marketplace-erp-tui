#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <memory>
#include <vector>

#include "mocks/mock-id-service.h"
#include "mocks/mock-reader.h"
#include "mocks/mock-writer.h"
#include "models/Property.h"
#include "repositories/ClientRepository.h"

namespace {

using ::testing::ElementsAre;
using ::testing::ElementsAreArray;
using ::testing::Return;
using ::testing::StrictMock;

class ClientRepositoryTests : public ::testing::Test {
 protected:
  ClientRepository MakeReadOnlyRepository(
      const std::vector<Property>& stored) const {
    auto reader = std::make_unique<StrictMock<MockReader>>();
    EXPECT_CALL(*reader, getAllProperties).WillOnce(Return(stored));

    return ClientRepository{std::move(reader),
                            std::make_unique<StrictMock<MockWriter>>(),
                            std::make_shared<StrictMock<MockIdService>>()};
  }
};

std::vector<Property> MakeProperties(const Client& client) {
  return {{"id", {std::to_string(client.getId())}},
          {"fullName", {client.getFullName()}},
          {"email", {client.getEmail()}}};
}

}  // namespace

TEST_F(ClientRepositoryTests, Save_EmptyStorageAndUseOwnId_WritesAllFields) {
  const Client kClient{1, "Foo", "foo@example.com"};
  const std::vector<Property> kExpectedOutput = MakeProperties(kClient);

  auto reader = std::make_unique<StrictMock<MockReader>>();
  EXPECT_CALL(*reader, getAllProperties());

  auto writer = std::make_unique<StrictMock<MockWriter>>();
  EXPECT_CALL(*writer, write(ElementsAreArray(kExpectedOutput)));

  auto id_service = std::make_shared<StrictMock<MockIdService>>();

  ClientRepository client_repo{std::move(reader), std::move(writer),
                               std::move(id_service)};

  ClientRepository::ClientId id = client_repo.save(kClient);

  EXPECT_EQ(id, 1);
}

TEST_F(ClientRepositoryTests, Save_EmptyStorageAndUseConfigId_WritesAllFields) {
  const std::vector<Property> kExpectedOutput =
      MakeProperties({50, "Foo", "foo@example.com"});

  auto reader = std::make_unique<StrictMock<MockReader>>();
  EXPECT_CALL(*reader, getAllProperties());

  auto writer = std::make_unique<StrictMock<MockWriter>>();
  EXPECT_CALL(*writer, write(ElementsAreArray(kExpectedOutput)));

  auto id_service = std::make_shared<StrictMock<MockIdService>>();
  EXPECT_CALL(*id_service, getNextId()).WillOnce(Return(50));

  ClientRepository client_repo{std::move(reader), std::move(writer),
                               std::move(id_service)};

  const Client kClient{"Foo", "foo@example.com"};
  ClientRepository::ClientId id = client_repo.save(kClient);

  EXPECT_EQ(id, 50);
}

TEST_F(ClientRepositoryTests, GetAll_OneClientInStorage_ReturnsThatClient) {
  const Client kClient{1, "Foo", "foo@example.com"};
  const std::vector<Property> kStoredProperties = MakeProperties(kClient);

  ClientRepository client_repo = MakeReadOnlyRepository(kStoredProperties);

  const std::vector<Client>& clients = client_repo.getAll();

  EXPECT_THAT(clients, ElementsAre(kClient));
}

TEST_F(ClientRepositoryTests, GetById_OneClientInStorage_ReturnsThatClient) {
  const Client kClient{1, "Foo", "foo@example.com"};
  const std::vector<Property> kStoredProperties = MakeProperties(kClient);

  ClientRepository client_repo = MakeReadOnlyRepository(kStoredProperties);

  std::optional<Client> client = client_repo.getById(1);

  ASSERT_TRUE(client.has_value());
  ASSERT_EQ(client.value(), kClient);
}

TEST_F(ClientRepositoryTests, GetById_EmptyStorage_ReturnsEmptyOptional) {
  ClientRepository client_repo = MakeReadOnlyRepository({});

  std::optional<Client> client = client_repo.getById(1);

  ASSERT_FALSE(client.has_value());
}
