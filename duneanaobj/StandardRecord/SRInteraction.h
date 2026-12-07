////////////////////////////////////////////////////////////////////////
/// \file    SRInteraction.h
/// \brief   Common attributes of true and reconstructed interactions

#ifndef DUNEANAOBJ_SRINTERACTION_H
#define DUNEANAOBJ_SRINTERACTION_H

#include <limits>

#include "duneanaobj/StandardRecord/SRVector3D.h"

namespace caf
{
  class SRInteraction
  {
    private:
      static constexpr float NaN = std::numeric_limits<float>::signaling_NaN();

    public:
      int pdg = 0;      ///< Probe PDG code; 0 if unknown
      float Enu = NaN;  ///< Probe energy [GeV]
      SRVector3D vtx;   ///< Interaction vertex position [cm]
      SRVector3D dir;   ///< Probe direction
      float time = NaN; ///< Interaction time
  };
}

#endif // DUNEANAOBJ_SRINTERACTION_H
