#pragma once

#include <memory>

#include "csv/reader.h"
#include "csv/writer.h"

class ConfigurationService {
 public:
  explicit ConfigurationService(const csv::Reader& reader,
                                std::unique_ptr<csv::Writer> writer);

  ~ConfigurationService();

  int getNextId();
  void save();

 private:
  std::unique_ptr<csv::Writer> csv_writer_;

  int current_id_ = 0;
};
