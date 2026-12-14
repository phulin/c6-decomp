#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerPopulationLead : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23c2b20
    static const char * GetTypeName();
    // XP2 declaration 0x23c2b30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23c2d60
    // XP2 declaration 0x23c2de0
    virtual ~PlayerPopulationLead();
private:
    int m_MinimumDelta;  // 0x88
    float m_PopulationRatio;  // 0x8c
    xp2::Type<"GameCore::Message::Handle"> m_OnCityConstructedHandle;  // 0x90
    xp2::Type<"GameCore::Message::Handle"> m_OnCityPopulationChangedHandle;  // 0xa0
};

} // namespace xp2::GameEffects::Requirements
