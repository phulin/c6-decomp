#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Collections/SimpleCollection.hpp"

namespace xp2::GameEffects::Collections {

class PlayerDistricts : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x239f430
    // XP2 declaration 0x239f4a0
    virtual ~PlayerDistricts();
    // XP2 declaration 0x239f4d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x256dee0
    PlayerDistricts();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnDistrictBuiltEventHandle;  // 0x58
    xp2::Type<"GameCore::Message::Handle"> m_OnDistrictDestroyedEventHandle;  // 0x68
};

} // namespace xp2::GameEffects::Collections
