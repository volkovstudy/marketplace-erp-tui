#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "mocks/mock-client-repository.h"
#include "mocks/mock-id-service.h"
#include "mocks/mock-products-repository.h"
#include "mocks/mock-reader.h"
#include "mocks/mock-writer.h"
#include "models/Property.h"
#include "repositories/OrderRepository.h"

namespace {

using ::testing::ElementsAreArray;
using ::testing::Return;
using ::testing::StrictMock;

std::vector<Property> MakeProperties(OrderRepository::OrderId order_id,
                                     int client_id) {
  return {{"id", {std::to_string(order_id)}},
          {"client_id", {std::to_string(client_id)}}};
}

class OrderRepositoryTests : public ::testing::Test {
 public:
  void ExpectEmptyStorage() const { ExpectStorage({}); }

  void ExpectWriteOfOrderWith(OrderRepository::OrderId order_id,
                              int client_id) const {
    EXPECT_CALL(*writer_,
                write(ElementsAreArray(MakeProperties(order_id, client_id))));
  }

  void ExpectSaveOfProducts(const std::vector<Product>& products,
                            OrderRepository::OrderId order_id) const {
    EXPECT_CALL(*products_repo_, save(ElementsAreArray(products), order_id));
  }

  void ExpectNextId(OrderRepository::OrderId id) const {
    EXPECT_CALL(*id_service_, getNextId()).WillOnce(Return(id));
  }

  OrderRepository CreateRepository() {
    return OrderRepository{std::move(reader_), std::move(writer_), client_repo_,
                           products_repo_, id_service_};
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

  std::shared_ptr<StrictMock<MockClientRepository>> client_repo_ =
      std::make_shared<StrictMock<MockClientRepository>>();

  std::shared_ptr<StrictMock<MockIdService>> id_service_ =
      std::make_shared<StrictMock<MockIdService>>();

  std::shared_ptr<StrictMock<MockProductsRepository>> products_repo_ =
      std::make_shared<StrictMock<MockProductsRepository>>();
};

constexpr int kClientId = 100;
const Client kClient{kClientId, "Foo", "foo@example.com"};

std::vector<Product> MakeProducts() { return {{"playstation", 1}, {"tv", 1}}; }

}  // namespace

TEST_F(OrderRepositoryTests, Save_EmptyStorageAndUseOwnId_WritesAllFields) {
  const std::vector<Product> products = MakeProducts();
  const OrderRepository::OrderId kOrderId = 200;

  ExpectEmptyStorage();
  ExpectWriteOfOrderWith(kOrderId, kClientId);
  ExpectSaveOfProducts(products, kOrderId);
  OrderRepository repository = CreateRepository();

  const Order order{kOrderId, kClient, products};
  const OrderRepository::OrderId id = repository.save(order);

  ASSERT_EQ(id, kOrderId);
}

TEST_F(OrderRepositoryTests, Save_EmptyStorageAndUseConfigId_WritesAllFields) {
  const std::vector<Product> products = MakeProducts();
  const OrderRepository::OrderId kOrderId = 1;

  ExpectEmptyStorage();
  ExpectNextId(kOrderId);
  ExpectWriteOfOrderWith(kOrderId, kClientId);
  ExpectSaveOfProducts(products, kOrderId);
  OrderRepository repository = CreateRepository();

  const Order order{kClient, products};
  const OrderRepository::OrderId id = repository.save(order);

  ASSERT_EQ(id, kOrderId);
}
