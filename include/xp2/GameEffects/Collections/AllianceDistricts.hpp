#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Collections/SimpleCollection.hpp"

namespace xp2::GameEffects::Collections {

class AllianceDistricts : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x2399a20
    // XP2 declaration 0x2399a90
    virtual ~AllianceDistricts();
    // XP2 declaration 0x2399ac0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2563120
    AllianceDistricts();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnDistrictBuiltEventHandle;  // 0x58
    xp2::Type<"GameCore::Message::Handle"> m_OnDistrictDestroyedEventHandle;  // 0x68
};

} // namespace xp2::GameEffects::Collections
