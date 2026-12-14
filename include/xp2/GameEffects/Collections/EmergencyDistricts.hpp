#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Collections/SimpleCollection.hpp"

namespace xp2::GameEffects::Collections {

class EmergencyDistricts : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x239c5b0
    // XP2 declaration 0x239c620
    virtual ~EmergencyDistricts();
    // XP2 declaration 0x239c650
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2568ca0
    EmergencyDistricts();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnDistrictBuiltEventHandle;  // 0x58
    xp2::Type<"GameCore::Message::Handle"> m_OnDistrictDestroyedEventHandle;  // 0x68
};

} // namespace xp2::GameEffects::Collections
