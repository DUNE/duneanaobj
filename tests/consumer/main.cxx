#include "duneanaobj/StandardRecord/StandardRecord.h"

#include <iostream>

int main()
{
  caf::StandardRecord record;
  const caf::SRVector3D position(1, 2, 3);
  const TVector3 rootPosition = position;
  if (rootPosition.X() != 1 || rootPosition.Y() != 2 || rootPosition.Z() != 3) {
    std::cerr << "StandardRecord vector conversion failed\n";
    return 1;
  }
  std::cout << position << '\n';
  return 0;
}
