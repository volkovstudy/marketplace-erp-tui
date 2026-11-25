#include <gtest/gtest.h>

#include <filesystem>
#include <memory>
#include <string>
#include <vector>

#include "csv/file-reader.h"
#include "csv/file-writer.h"
#include "file-services/ConfigurationService.h"
#include "repositories/ClientRepository.h"

namespace {

namespace fs = std::filesystem;

class ClientRepositoryTests : public ::testing::Test {
 public:
  std::unique_ptr<ConfigurationService> config_service_;

 protected:
  static inline fs::path dir_;
  static inline std::string config_file_;
  static inline std::string clients_file_;

  static void SetUpTestSuite() {
    dir_ = fs::path(::testing::TempDir()) / "marketplace_erp_tui_tests";

    std::error_code ec;
    fs::create_directories(dir_, ec);
    ASSERT_FALSE(ec) << "Cannot create " << dir_ << ": " << ec.message();

    clients_file_ = dir_ / "clients-test.csv";
    config_file_ = dir_ / "config-test.csv";
  }

  static void TearDownTestSuite() {
    std::error_code ec;
    fs::remove_all(dir_, ec);
  }

  void SetUp() override {
    config_service_ = std::make_unique<ConfigurationService>(
        csv::FileReader{config_file_},
        std::make_unique<csv::FileWriter>(config_file_));
  }

  void TearDown() override { config_service_.reset(); }
};

}  // namespace

TEST_F(ClientRepositoryTests, saveAndWriteClientToFile) {
  ConfigurationService& config_service = *config_service_;

  ClientRepository clientRepository{
      std::make_unique<csv::FileReader>(clients_file_),
      std::make_unique<csv::FileWriter>(clients_file_), config_service};

  Client client(1, "test client", "test.client@example.com");

  clientRepository.save(client);
}

TEST_F(ClientRepositoryTests, getAllClientsFromFile) {
  ConfigurationService& config_service = *config_service_;

  ClientRepository clientRepository{
      std::make_unique<csv::FileReader>(clients_file_),
      std::make_unique<csv::FileWriter>(clients_file_), config_service};

  const std::vector<Client>& suppliers = clientRepository.getAll();

  ASSERT_FALSE(suppliers.empty());
}

TEST_F(ClientRepositoryTests, getClientById) {
  ConfigurationService& config_service = *config_service_;

  ClientRepository clientRepository{
      std::make_unique<csv::FileReader>(clients_file_),
      std::make_unique<csv::FileWriter>(clients_file_), config_service};

  std::optional<Client> client = clientRepository.getById(1);

  ASSERT_TRUE(client.has_value());
}
