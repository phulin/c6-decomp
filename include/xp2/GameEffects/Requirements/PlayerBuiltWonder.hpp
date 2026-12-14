#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerBuiltWonder : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x237c060
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x237c1a0
    // XP2 declaration 0x237c200
    virtual ~PlayerBuiltWonder();
private:
    float m_WonderRatio;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnBuildingConstructedHandle;  // 0x90
};

} // namespace xp2::GameEffects::Requirements
