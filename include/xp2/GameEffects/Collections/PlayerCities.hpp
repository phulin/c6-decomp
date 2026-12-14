#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Collections/SimpleCollection.hpp"

namespace xp2::GameEffects::Collections {

class PlayerCities : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x239eaf0
    // XP2 declaration 0x239eb60
    virtual ~PlayerCities();
    // XP2 declaration 0x239eb90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x256ccb0
    PlayerCities();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnCityBuiltEventHandle;  // 0x58
    xp2::Type<"GameCore::Message::Handle"> m_OnCityDestroyedEventHandle;  // 0x68
};

} // namespace xp2::GameEffects::Collections
