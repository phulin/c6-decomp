#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerDefaultDefeat : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x237d2d0
    static const char * GetTypeName();
    // XP2 declaration 0x237d2e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x237d7f0
    virtual ~PlayerDefaultDefeat();
private:
    bool m_bIgnoreUnits;  // 0x88
    bool m_bIgnoreCities;  // 0x89
    GameCore::UnitTypes m_SettlerType;  // 0x8c
    GameCore::PlayerTypes m_PlayerId;  // 0x90
    xp2::Type<"GameCore::Message::Handle"> m_OnCityDestroyedEventHandle;  // 0x98
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitDestroyedEventHandle;  // 0xa8
};

} // namespace xp2::GameEffects::Requirements
