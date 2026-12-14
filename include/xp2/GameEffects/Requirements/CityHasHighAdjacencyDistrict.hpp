#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class CityHasHighAdjacencyDistrict : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23b1b60
    static const char * GetTypeName();
    // XP2 declaration 0x23b1b70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b1db0
    // XP2 declaration 0x23b1e30
    virtual ~CityHasHighAdjacencyDistrict();
private:
    int m_Amount;  // 0x88
    GameCore::YieldTypes m_Yield;  // 0x8c
    GameCore::DistrictTypes m_District;  // 0x90
    xp2::Type<"GameCore::Message::Handle"> m_OnDistrictConstructedHandle;  // 0x98
    xp2::Type<"GameCore::Message::Handle"> m_OnDistrictDestroyedHandle;  // 0xa8
};

} // namespace xp2::GameEffects::Requirements
