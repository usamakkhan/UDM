#pragma once
#include "Core.hpp"

namespace udm::test {
// Keep a single physical writer through successive real application lifetimes.
// Retrieve current() again after each restart, including inside fixture callbacks.
class RestartTestCatalog {
 const fs::path directory;
 std::unique_ptr<Manager> writer;
public:
 explicit RestartTestCatalog(fs::path root)
  : directory(std::move(root)), writer(std::make_unique<Manager>(directory)) {}
 Manager& current() const { return *writer; }
 Manager& restart() {
  writer->stop();
  writer.reset();
  writer=std::make_unique<Manager>(directory);
  return *writer;
 }
};

// For tests that need to continue editing the original live model after
// checking only persisted settings or queue rows. Never copy ownership seals.
inline fs::path savedClassicCatalog(const Manager& writer) {
 const auto file=writer.root/L"state.json";
 const auto folder=writer.root.parent_path()/wide("saved-"+guid());
 if(!fs::create_directory(folder))throw std::runtime_error("Fixture folder already exists.");
 fs::copy_file(file,folder/L"state.json");
 return folder;
}
}
