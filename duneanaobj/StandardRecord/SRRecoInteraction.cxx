#include "duneanaobj/StandardRecord/SRRecoInteraction.h"

namespace caf
{
    bool SRRecoInteraction::contained() const
    {
        for (const auto& p : part) {
            if (!p.contained) {
                return false;
            }
        }

        return true;
    }
}
