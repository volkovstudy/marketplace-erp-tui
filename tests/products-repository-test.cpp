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
 public:
  void ExpectEmptyStorage() const { ExpectStorage({}); }

  void ExpectStorage(const std::vector<Property>& stored) const {
    EXPECT_CALL(*reader_, getAllProperties()).WillOnce(Return(stored));
  }

  void ExpectWriteOf(const std::vector<Property>& out) const {
    EXPECT_CALL(*writer_, write(ElementsAreArray(out)));
  }

  ProductsRepository CreateRepository() {
    return ProductsRepository{std::move(reader_), std::move(writer_)};
  }

 private:
  std::unique_ptr<StrictMock<MockReader>> reader_ =
      std::make_unique<StrictMock<MockReader>>();
  std::unique_ptr<StrictMock<MockWriter>> writer_ =
      std::make_unique<StrictMock<MockWriter>>();
};

}  // namespace

TEST_F(ProductsRepositoryTests, Save_EmptyStorage_WritesAllFields) {
  ExpectWriteOf({{"name", {"tomato", "cucumbers", "tv"}},
                 {"amount", {"10", "3", "1"}},
                 {"order_id", {"1", "1", "1"}}});
  ProductsRepository products_repo = CreateRepository();

  const std::vector<Product> products = {
      {"tomato", 10}, {"cucumbers", 3}, {"tv", 1}};

  products_repo.save(products, 1);
}

TEST_F(ProductsRepositoryTests,
       GetForOrderId_TwoProductsInStorage_ReturnsTheseProducts) {
  ExpectStorage({{"name", {"tomato", "tv"}},
                 {"amount", {"10", "1"}},
                 {"order_id", {"1", "1"}}});
  const ProductsRepository products_repo = CreateRepository();

  const std::vector<Product> products = products_repo.getForOrderId(1);

  ASSERT_THAT(products, ElementsAre(Product{"tomato", 10}, Product{"tv", 1}));
}

TEST_F(ProductsRepositoryTests, GetForOrderId_WrongOrderId_ReturnsEmpty) {
  ExpectStorage({{"name", {"tomato", "tv"}},
                 {"amount", {"10", "1"}},
                 {"order_id", {"1", "1"}}});
  const ProductsRepository products_repo = CreateRepository();

  const std::vector<Product> products = products_repo.getForOrderId(2);

  ASSERT_TRUE(products.empty());
}

TEST_F(ProductsRepositoryTests, GetForOrderId_EmptyStorage_ReturnsEmpty) {
  ExpectEmptyStorage();
  const ProductsRepository products_repo = CreateRepository();

  const std::vector<Product> products = products_repo.getForOrderId(1);

  ASSERT_TRUE(products.empty());
}
