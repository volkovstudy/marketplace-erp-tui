#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <memory>
#include <utility>
#include <vector>

#include "mocks/mock-reader.h"
#include "mocks/mock-writer.h"
#include "models/Property.h"
#include "repositories/ProductsRepository.h"

namespace {

using ::testing::ElementsAre;
using ::testing::ElementsAreArray;
using ::testing::Return;
using ::testing::StrictMock;

class ProductsRepositoryTests : public ::testing::Test {
 protected:
  ProductsRepository MakeRepository(const std::vector<Property>& stored,
                                    int read_attempts,
                                    const std::vector<Property>& out,
                                    int write_attempts) const {
    auto reader = std::make_unique<StrictMock<MockReader>>();
    EXPECT_CALL(*reader, getAllProperties())
        .Times(read_attempts)
        .WillRepeatedly(Return(stored));

    auto writer = std::make_unique<StrictMock<MockWriter>>();
    EXPECT_CALL(*writer, write(ElementsAreArray(out))).Times(write_attempts);

    return ProductsRepository{std::move(reader), std::move(writer)};
  }
};

}  // namespace

TEST_F(ProductsRepositoryTests, Save_EmptyStorage_WritesAllFields) {
  const std::vector<Property> kExpectedOut = {
      {"name", {"tomato", "cucumbers", "tv"}},
      {"amount", {"10", "3", "1"}},
      {"order_id", {"1", "1", "1"}}};

  ProductsRepository products_repo = MakeRepository({}, 0, kExpectedOut, 1);

  const std::vector<Product> products = {
      {"tomato", 10}, {"cucumbers", 3}, {"tv", 1}};

  products_repo.save(products, 1);
}

TEST_F(ProductsRepositoryTests,
       GetForOrderId_TwoProductsInStorage_ReturnsTheseProducts) {
  const std::vector<Property> kStored = {{"name", {"tomato", "tv"}},
                                         {"amount", {"10", "1"}},
                                         {"order_id", {"1", "1"}}};

  const ProductsRepository products_repo = MakeRepository(kStored, 1, {}, 0);

  const std::vector<Product> products = products_repo.getForOrderId(1);

  ASSERT_THAT(products, ElementsAre(Product{"tomato", 10}, Product{"tv", 1}));
}

TEST_F(ProductsRepositoryTests, GetForOrderId_WrongOrderId_ReturnsEmpty) {
  const std::vector<Property> kStored = {{"name", {"tomato", "tv"}},
                                         {"amount", {"10", "1"}},
                                         {"order_id", {"1", "1"}}};

  const ProductsRepository products_repo = MakeRepository(kStored, 1, {}, 0);

  const std::vector<Product> products = products_repo.getForOrderId(2);

  ASSERT_TRUE(products.empty());
}

TEST_F(ProductsRepositoryTests, GetForOrderId_EmptyStorage_ReturnsEmpty) {
  const ProductsRepository products_repo = MakeRepository({}, 1, {}, 0);

  const std::vector<Product> products = products_repo.getForOrderId(1);

  ASSERT_TRUE(products.empty());
}
