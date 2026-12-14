#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class CityTransferTypeMatches : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x23779c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435000
    virtual ~CityTransferTypeMatches();
    // XP2 declaration 0x2505970
    CityTransferTypeMatches();
};

} // namespace xp2::GameEffects::Requirements
