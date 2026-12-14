#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class CityOwnerAllyIsAtWar : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23b3f80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b41a0
    // XP2 declaration 0x23b4220
    virtual ~CityOwnerAllyIsAtWar();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnWarDeclaredHandle;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnPeaceDeclaredHandle;  // 0x98
    GameCore::PlayerTypes m_Ally;  // 0xa8
};

} // namespace xp2::GameEffects::Requirements
