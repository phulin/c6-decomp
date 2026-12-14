#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Collections/SimpleCollection.hpp"

namespace xp2::GameEffects::Collections {

class AllCities : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x2398b60
    // XP2 declaration 0x2398bd0
    virtual ~AllCities();
    // XP2 declaration 0x2398c00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2560a10
    AllCities();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnCityBuilt;  // 0x58
    xp2::Type<"GameCore::Message::Handle"> m_OnCityDestroyed;  // 0x68
};

} // namespace xp2::GameEffects::Collections
