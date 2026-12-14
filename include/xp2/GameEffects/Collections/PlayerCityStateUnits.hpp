#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Collections/SimpleCollection.hpp"

namespace xp2::GameEffects::Collections {

class PlayerCityStateUnits : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x239ee40
    // XP2 declaration 0x239ef30
    virtual ~PlayerCityStateUnits();
    // XP2 declaration 0x239ef60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x256d5a0
    PlayerCityStateUnits();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitCreatedEventHandle;  // 0x58
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitDestroyedEventHandle;  // 0x68
    xp2::Type<"GameCore::Message::Handle"> m_OnInfluenceTokenEventHandle;  // 0x78
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerMurderedEventHandle;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerRevivedEventHandle;  // 0x98
};

} // namespace xp2::GameEffects::Collections
