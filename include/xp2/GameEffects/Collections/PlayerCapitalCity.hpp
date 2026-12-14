#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Collections/SimpleCollection.hpp"

namespace xp2::GameEffects::Collections {

class PlayerCapitalCity : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x2340f60
    // XP2 declaration 0x2340fd0
    virtual ~PlayerCapitalCity();
    // XP2 declaration 0x2341000
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2461fb0
    PlayerCapitalCity();
private:
    xp2::Type<"GameCore::Message::Handle"> m_CityDestroyedEventHandle;  // 0x58
    xp2::Type<"GameCore::Message::Handle"> m_PlayerCapitalCityChangedEventHandle;  // 0x68
};

} // namespace xp2::GameEffects::Collections
