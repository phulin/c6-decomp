#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Collections/SimpleCollection.hpp"

namespace xp2::GameEffects::Collections {

class UnitNearestOwnerCity : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x23a0650
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a0660
    // XP2 declaration 0x23a06d0
    virtual ~UnitNearestOwnerCity();
    // XP2 declaration 0x2571660
    UnitNearestOwnerCity();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnCityBuiltEventHandle;  // 0x58
    xp2::Type<"GameCore::Message::Handle"> m_OnCityDestroyedEventHandle;  // 0x68
};

} // namespace xp2::GameEffects::Collections
