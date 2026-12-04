////////////////////////////////////////////////////////////////////////
/// \file    SRRecoInteraction.h
/// \brief   Reconstructed top-level particle interaction
/// \author  J. Wolcott <jwolcott@fnal.gov>

#ifndef DUNEANAOBJ_SRRECOINTERACTION_H
#define DUNEANAOBJ_SRRECOINTERACTION_H

#include <limits>
#include <vector>

#include "duneanaobj/StandardRecord/SRDirectionBranch.h"
#include "duneanaobj/StandardRecord/SREnums.h"
#include "duneanaobj/StandardRecord/SRNeutrinoEnergyBranch.h"
#include "duneanaobj/StandardRecord/SRNeutrinoHypothesisBranch.h"
#include "duneanaobj/StandardRecord/SRRecoParticle.h"

namespace caf
{

  /// Top-level particle interaction.  (Usually neutrinos, but cosmics, etc. can live here too)
  class SRRecoInteraction
  {
    private:
      static constexpr float NaN = std::numeric_limits<float>::signaling_NaN();

    public:
      long int id = -1;

      /// Reconstructed vertex location (if any)
      SRVector3D vtx;

      /// Reconstructed time of the interaction (if any)
      float time = NaN;

      /// Selected parent particle direction; components are NaN if not set.
      /// When set, this must equal the estimate identified by dir_method.
      SRVector3D dir;

      /// Method corresponding to dir; kUnknownDirMethod means no estimate was selected.
      DirMethod dir_method = DirMethod::kUnknownDirMethod;

      /// Available estimates of the parent particle direction.
      SRDirectionBranch dir_estimates;

      /// Selected probe PDG code, or 0 if no estimate was selected.
      int pdg = 0;

      /// Method corresponding to pdg; kUnknownPdgMethod means no estimate was selected.
      PdgMethod pdg_method = PdgMethod::kUnknownPdgMethod;

      /// Available neutrino identity and other classification scores.
      SRNeutrinoHypothesisBranch pdg_estimates;

      /// Selected neutrino energy [GeV], or NaN if no estimate was selected.
      /// When set, this must equal the estimate identified by Enu_method.
      float Enu = NaN;

      /// Method corresponding to Enu; kUnknownEnuMethod means no estimate was selected.
      EnuMethod Enu_method = EnuMethod::kUnknownEnuMethod;

      /// Available neutrino energy estimates and hadronic energy components.
      SRNeutrinoEnergyBranch Enu_estimates;

      /// Reconstructed particles belonging to this interaction
      std::vector<SRRecoParticle> part;

      std::vector<std::size_t>    truth;              ///< Indices of SRTrueInteraction(s), if relevant (use this index in SRTruthBranch::nu to get them)
      std::vector<float>   truthOverlap;              ///< Fractional overlap between this reco interaction and each true interaction

      bool preselected = false; ///< Was this interaction preselected?  (Useful for workflows where CAFs are preprocessed / filtered in the process of making concatenated files)

      bool contained() const; ///< Convenience function to check if the interaction is contained in the detector by checking the contained flag of all reco particles

      bool isFromTrigger = true;  ///< Did this interaction arise from the physics process that triggered this readout?
                                  ///< e.g. for a neutrino beam trigger, this is true for beam-induced neutrino                                            
                                  ///< interactions and false for cosmic overlays; for a ProtoDUNE test-beam trigger,                                    
                                  ///< true for the beam particle interaction and false for cosmics in the readout window.                                 
                                  ///< In the ND with significant pileup, multiple interactions in the same SR may be true.                              
                                  ///< Defaults to true since in most contexts beam-induced interactions are the expected case.  
    };

} // caf

#endif //DUNEANAOBJ_SRRECOINTERACTION_H
