#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Collections/SimpleCollection.hpp"

namespace xp2::GameEffects::Collections {

class CityDistricts : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x239b280
    // XP2 declaration 0x239b2f0
    virtual ~CityDistricts();
    // XP2 declaration 0x239b320
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2566090
    CityDistricts();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnDistrictBuiltEventHandle;  // 0x58
    xp2::Type<"GameCore::Message::Handle"> m_OnDistrictDestroyedEventHandle;  // 0x68
};

} // namespace xp2::GameEffects::Collections
