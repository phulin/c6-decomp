#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Collections/SimpleCollection.hpp"

namespace xp2::GameEffects::Collections {

class PlayerBuiltCities : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x239e4d0
    // XP2 declaration 0x239e530
    virtual ~PlayerBuiltCities();
    // XP2 declaration 0x239e560
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x256b930
    PlayerBuiltCities();
private:
    GameCore::PlayerTypes m_OwningPlayer;  // 0x58
    xp2::Type<"GameCore::Message::Handle"> m_OnCityCreatedEventHandle;  // 0x60
};

} // namespace xp2::GameEffects::Collections
