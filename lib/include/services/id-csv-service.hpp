#pragma once

#include <memory>

#include "csv/reader.h"
#include "csv/writer.h"
#include "services/id-service.hpp"

class IdCsvService : public IdService {
 public:
  explicit IdCsvService(const csv::Reader& reader,
                        std::unique_ptr<csv::Writer> writer);

  ~IdCsvService() override;

  int getNextId() override;
  void save() override;

 private:
  std::unique_ptr<csv::Writer> csv_writer_;

  int current_id_ = 0;
};
