#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerHasDesiredLuxury : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23811b0
    static const char * GetTypeName();
    // XP2 declaration 0x23811c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2381640
    // XP2 declaration 0x23817b0
    virtual ~PlayerHasDesiredLuxury();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnImprovementConstructedHandle;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnImprovementDestroyedHandle;  // 0x98
    xp2::Type<"GameCore::Message::Handle"> m_OnImprovementPillagedHandle;  // 0xa8
    xp2::Type<"GameCore::Message::Handle"> m_OnImprovementRepairedHandle;  // 0xb8
    xp2::Type<"GameCore::Message::Handle"> m_OnCityConqueredHandle;  // 0xc8
    xp2::Type<"GameCore::Message::Handle"> m_OnTradeDealEnacted;  // 0xd8
    xp2::Type<"GameCore::Message::Handle"> m_OnTradeDealExpired;  // 0xe8
    xp2::Type<"GameCore::Message::Handle"> m_OnTradeDealReneged;  // 0xf8
};

} // namespace xp2::GameEffects::Requirements
