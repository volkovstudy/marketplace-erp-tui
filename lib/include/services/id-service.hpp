#pragma once

class IdService {
 public:
  virtual ~IdService() = default;

  virtual int getNextId() = 0;
  virtual void save() = 0;
};
