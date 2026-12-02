#include "duneanaobj/StandardRecord/SRRecoInteraction.h"

namespace caf
{
    bool SRRecoInteraction::contained() const
    {
        for (const auto& p : part.dlp) {
            if (!p.contained) {
                return false;
            }
        }

        for (const auto& p : part.pandora) {
            if (!p.contained) {
                return false;
            }
        }
        for (const auto& p : part.pida) {
            if (!p.contained) {
                return false;
            }
        }

        // Add other reco stacks as needed
        // If all particles are contained, return true
        return true;
    }
}
