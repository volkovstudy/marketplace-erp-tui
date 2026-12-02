#include "repositories/OrderRepository.h"

#include <memory>
#include <ranges>
#include <string>
#include <utility>
#include <vector>

#include "csv/reader.h"
#include "csv/writer.h"
#include "models/Order.h"
#include "models/Product.h"
#include "models/Property.h"
#include "repositories/ProductsRepository.h"
#include "repositories/client-repository.hpp"
#include "services/id-service.hpp"
#include "utils/Utils.h"

namespace {

void Write(const Order& order, csv::Writer& csv_writer,
           ProductsRepository& products_repo) {
  Property id("id", {std::to_string(order.getId())});
  Property clientId("client_id", {std::to_string(order.getClient().getId())});

  csv_writer.write({id, clientId});

  products_repo.save(order.getProducts(), order.getId());
}

std::vector<Order> ReadAll(const csv::Reader& csv_reader,
                           const ClientRepository& client_repo,
                           const ProductsRepository& products_repo) {
  const std::vector<Property> data = csv_reader.getAllProperties();

  if (data.empty()) return {};

  const auto& ids = utils::FindColumn("id", data).getValues();
  const auto& client_ids = utils::FindColumn("client_id", data).getValues();

  return std::views::zip(ids, client_ids) |
         std::views::transform([&client_repo, &products_repo](auto row) {
           auto [id_str, client_id] = row;
           int id = utils::MapStringToInt(id_str);

           Client client = client_repo.getById(utils::MapStringToInt(client_id))
                               .value_or(Client{});
           std::vector<Product> products = products_repo.getForOrderId(id);

           return Order{id, client, products};
         }) |
         std::ranges::to<std::vector>();
}

}  // namespace

OrderRepository::OrderRepository(std::unique_ptr<csv::Reader> reader,
                                 std::unique_ptr<csv::Writer> writer,
                                 std::shared_ptr<ClientRepository> client_repo,
                                 ProductsRepository& products_repo,
                                 std::shared_ptr<IdService> id_service)
    : orders_(ReadAll(*reader, *client_repo, products_repo)),
      csv_reader_(std::move(reader)),
      csv_writer_(std::move(writer)),
      client_repo_(std::move(client_repo)),
      products_repo_(products_repo),
      id_service_(std::move(id_service)) {}

std::vector<Order>& OrderRepository::getAll() { return orders_; }

const std::vector<Order>& OrderRepository::getAll() const { return orders_; }

OrderRepository::OrderId OrderRepository::save(Order order) {
  const OrderId id =
      order.getId() == -1 ? id_service_->getNextId() : order.getId();
  order.setId(id);

  const Order& stored = orders_.emplace_back(std::move(order));

  Write(stored, *csv_writer_, products_repo_);

  return id;
}
