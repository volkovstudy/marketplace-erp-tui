#include "repositories/orders-csv-repository.hpp"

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
#include "repositories/orders-repository.hpp"

namespace {

using ::testing::ElementsAreArray;
using ::testing::Return;
using ::testing::StrictMock;

using OrderId = OrdersRepository::OrderId;
using ClientId = int;

std::vector<Property> MakeProperties(OrderId order_id, ClientId client_id) {
  return {{"id", {std::to_string(order_id)}},
          {"client_id", {std::to_string(client_id)}}};
}

class OrdersCsvRepositoryTests : public ::testing::Test {
 public:
  void ExpectEmptyStorage() const { ExpectStorage({}); }

  void ExpectWriteOfOrderWith(OrderId order_id, ClientId client_id) const {
    EXPECT_CALL(*writer_,
                write(ElementsAreArray(MakeProperties(order_id, client_id))));
  }

  void ExpectSaveOfProducts(const std::vector<Product>& products,
                            OrderId order_id) const {
    EXPECT_CALL(*products_repo_, save(ElementsAreArray(products), order_id));
  }

  void ExpectNextId(OrderId id) const {
    EXPECT_CALL(*id_service_, getNextId()).WillOnce(Return(id));
  }

  OrdersCsvRepository CreateRepository() {
    return OrdersCsvRepository{std::move(reader_), std::move(writer_),
                               client_repo_, products_repo_, id_service_};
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

constexpr ClientId kClientId = 100;
const Client kClient{kClientId, "Foo", "foo@example.com"};

std::vector<Product> MakeProducts() { return {{"playstation", 1}, {"tv", 1}}; }

}  // namespace

TEST_F(OrdersCsvRepositoryTests, Save_EmptyStorageAndUseOwnId_WritesAllFields) {
  const std::vector<Product> products = MakeProducts();
  const OrderId kOrderId = 200;

  ExpectEmptyStorage();
  ExpectWriteOfOrderWith(kOrderId, kClientId);
  ExpectSaveOfProducts(products, kOrderId);
  OrdersCsvRepository repository = CreateRepository();

  const Order order{kOrderId, kClient, products};
  const OrderId id = repository.save(order);

  ASSERT_EQ(id, kOrderId);
}

TEST_F(OrdersCsvRepositoryTests,
       Save_EmptyStorageAndUseConfigId_WritesAllFields) {
  const std::vector<Product> products = MakeProducts();
  const OrderId kOrderId = 1;

  ExpectEmptyStorage();
  ExpectNextId(kOrderId);
  ExpectWriteOfOrderWith(kOrderId, kClientId);
  ExpectSaveOfProducts(products, kOrderId);
  OrdersCsvRepository repository = CreateRepository();

  const Order order{kClient, products};
  const OrderId id = repository.save(order);

  ASSERT_EQ(id, kOrderId);
}
