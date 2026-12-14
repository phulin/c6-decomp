#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerFoundedReligionWithBelief : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x237f1d0
    static const char * GetTypeName();
    // XP2 declaration 0x237f1e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x237f300
    // XP2 declaration 0x237f360
    virtual ~PlayerFoundedReligionWithBelief();
private:
    GameCore::BeliefTypes m_BeliefType;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnBeliefAddedToReligion;  // 0x90
};

} // namespace xp2::GameEffects::Requirements
