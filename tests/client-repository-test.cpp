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

enum class Options { READ_ONLY, ONE_WRITE, ONE_WRITE_AND_ID };

ClientRepository MakeRepository(const std::vector<Property>& stored,
                                const std::vector<Property>& out,
                                Options options, int generated_id = 0) {
  auto reader = std::make_unique<StrictMock<MockReader>>();
  EXPECT_CALL(*reader, getAllProperties()).WillOnce(Return(stored));

  auto writer = std::make_unique<StrictMock<MockWriter>>();
  auto id_service = std::make_shared<StrictMock<MockIdService>>();

  switch (options) {
    case Options::ONE_WRITE_AND_ID:
      EXPECT_CALL(*id_service, getNextId()).WillOnce(Return(generated_id));
      [[fallthrough]];
    case Options::ONE_WRITE:
      EXPECT_CALL(*writer, write(ElementsAreArray(out)));
      break;
    default:
      break;
  }

  return ClientRepository{std::move(reader), std::move(writer),
                          std::move(id_service)};
}

std::vector<Property> MakeProperties(const Client& client) {
  return {{"id", {std::to_string(client.getId())}},
          {"fullName", {client.getFullName()}},
          {"email", {client.getEmail()}}};
}

}  // namespace

TEST(ClientRepositoryTests, Save_EmptyStorageAndUseOwnId_WritesAllFields) {
  const Client kClient{1, "Foo", "foo@example.com"};
  const std::vector<Property> kExpectedOut = MakeProperties(kClient);

  auto client_repo = MakeRepository({}, kExpectedOut, Options::ONE_WRITE);

  ClientRepository::ClientId id = client_repo.save(kClient);

  EXPECT_EQ(id, 1);
}

TEST(ClientRepositoryTests, Save_EmptyStorageAndUseConfigId_WritesAllFields) {
  const std::vector<Property> kExpectedOut =
      MakeProperties({50, "Foo", "foo@example.com"});

  auto client_repo =
      MakeRepository({}, kExpectedOut, Options::ONE_WRITE_AND_ID, 50);

  const Client kClient{"Foo", "foo@example.com"};
  ClientRepository::ClientId id = client_repo.save(kClient);

  EXPECT_EQ(id, 50);
}

TEST(ClientRepositoryTests, GetAll_OneClientInStorage_ReturnsThatClient) {
  const Client kClient{1, "Foo", "foo@example.com"};
  const std::vector<Property> kStored = MakeProperties(kClient);

  auto client_repo = MakeRepository(kStored, {}, Options::READ_ONLY);

  const std::vector<Client>& clients = client_repo.getAll();

  EXPECT_THAT(clients, ElementsAre(kClient));
}

TEST(ClientRepositoryTests, GetById_OneClientInStorage_ReturnsThatClient) {
  const Client kClient{1, "Foo", "foo@example.com"};
  const std::vector<Property> kStored = MakeProperties(kClient);

  auto client_repo = MakeRepository(kStored, {}, Options::READ_ONLY);

  std::optional<Client> client = client_repo.getById(1);

  ASSERT_TRUE(client.has_value());
  ASSERT_EQ(client.value(), kClient);
}

TEST(ClientRepositoryTests, GetById_EmptyStorage_ReturnsEmptyOptional) {
  auto client_repo = MakeRepository({}, {}, Options::READ_ONLY);

  std::optional<Client> client = client_repo.getById(1);

  ASSERT_FALSE(client.has_value());
}
