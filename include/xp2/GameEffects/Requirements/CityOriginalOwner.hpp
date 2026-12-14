#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/ConstRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class CityOriginalOwner : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x23778e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434fe0
    virtual ~CityOriginalOwner();
    // XP2 declaration 0x2505180
    CityOriginalOwner();
};

} // namespace xp2::GameEffects::Requirements
