////////////////////////////////////////////////////////////////////////
/// \file    SRInteractionBranch.h
/// \brief   Reconstructed (top-level) particle interactions
/// \author  J. Wolcott <jwolcott@fnal.gov>

#ifndef DUNEANAOBJ_SRNEUTRINOINTERACTIONBRANCH_H
#define DUNEANAOBJ_SRNEUTRINOINTERACTIONBRANCH_H

#include <vector>

#include "duneanaobj/StandardRecord/SRRecoInteraction.h"

namespace caf
{
  class SRInteractionBranch
  {
    public:

      std::vector<SRRecoInteraction> dlp;       ///< Interactions from Deep Learn Physics machine learning reconstruction
      std::size_t ndlp;

      std::vector<SRRecoInteraction> pandora;   ///< Interactions from Pandora reconstruction
      std::size_t npandora;

      std::vector<SRRecoInteraction> sandreco;   ///< Interactions from sadreco reconstruction
      std::size_t nsandreco;
  };
}

#endif //DUNEANAOBJ_SRNEUTRINOINTERACTIONBRANCH_H
