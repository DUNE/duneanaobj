////////////////////////////////////////////////////////////////////////
/// \file    SRParticle.h
/// \brief   Common attributes of true and reconstructed particles

#ifndef DUNEANAOBJ_SRPARTICLE_H
#define DUNEANAOBJ_SRPARTICLE_H

#include <limits>
#include <vector>

#include "duneanaobj/StandardRecord/SRVector3D.h"

namespace caf
{
  class SRParticle
  {
    private:
      static constexpr float NaN = std::numeric_limits<float>::signaling_NaN();

    public:
      int pdg = 0;      ///< Particle PDG code; 0 if unknown
      bool primary = false; ///< Is this particle primary?
      float E = NaN;    ///< Total energy [GeV]
      SRVector3D p;     ///< Momentum
      SRVector3D start; ///< Start position [cm]
      SRVector3D end;   ///< End position [cm]
      int parent = -1;  ///< Index of parent in the same interaction; -1 if not stored
      std::vector<unsigned int> children; ///< Indices of children in the same interaction
  };
}

#endif // DUNEANAOBJ_SRPARTICLE_H
