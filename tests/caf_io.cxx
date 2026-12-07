#include "duneanaobj/StandardRecord/StandardRecord.h"

#include "TFile.h"
#include "TTree.h"
#include "TTreeReader.h"
#include "TTreeReaderValue.h"

#include <iostream>
#include <stdexcept>
#include <string>

namespace
{
  void check(bool condition, const std::string& message)
  {
    if (!condition) throw std::runtime_error(message);
  }

  void writeCAF(const char* path)
  {
    TFile file(path, "RECREATE");
    check(!file.IsZombie(), "Could not create CAF");

    caf::StandardRecord record{};
    TTree events("cafTree", "CAF round-trip test");
    check(events.Branch("rec", &record) != nullptr, "Could not create rec branch");

    check(events.Fill() > 0, "Could not write empty StandardRecord");
    check(events.Write() > 0, "Could not save cafTree");
    file.Flush();
    check(!file.TestBit(TFile::kWriteError), "Error flushing CAF to disk");
  }

  void readCAF(const char* path)
  {
    TFile file(path, "READ");
    check(!file.IsZombie(), "Could not open CAF");
    auto* events = file.Get<TTree>("cafTree");
    check(events != nullptr, "Missing cafTree");
    check(events->GetEntries() == 1, "Expected one CAF entry");

    TTreeReader reader(events);
    TTreeReaderValue<caf::StandardRecord> record(reader, "rec");
    check(reader.Next(), "Could not read CAF entry");
    check(record.Get() != nullptr, "Could not deserialize StandardRecord");
    check(!reader.Next(), "Unexpected extra CAF entry");
  }
}

int main(int argc, char** argv)
{
  if (argc != 3 || (std::string(argv[1]) != "write" && std::string(argv[1]) != "read")) {
    std::cerr << "Usage: caf_io <write|read> <file.root>\n";
    return 1;
  }
  try {
    if (std::string(argv[1]) == "write") writeCAF(argv[2]);
    else readCAF(argv[2]);
  }
  catch (const std::runtime_error& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
