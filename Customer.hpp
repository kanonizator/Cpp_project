#pragma once
#include <string>
#include <utility>

class Customer final {
private:
  std::string id_;
  std::string name_;

public:
  Customer(std::string id, std::string name)
      : id_(std::move(id)), name_(std::move(name)) {}

  const std::string& id() const { return id_; }
  const std::string& name() const { return name_; }
};
