#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Collections/SimpleCollection.hpp"

namespace xp2::GameEffects::Collections {

class EmergencyCapitalCities : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x239b890
    // XP2 declaration 0x239b900
    virtual ~EmergencyCapitalCities();
    // XP2 declaration 0x239b930
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2567210
    EmergencyCapitalCities();
private:
    xp2::Type<"GameCore::Message::Handle"> m_PlayerCapitalCityChangedEventHandle;  // 0x58
    xp2::Type<"GameCore::Message::Handle"> m_PlayerRemovedFromGameEventHandle;  // 0x68
};

} // namespace xp2::GameEffects::Collections
