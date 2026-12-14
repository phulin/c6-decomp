#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Collections/SimpleCollection.hpp"

namespace xp2::GameEffects::Collections {

class AllDistricts : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x2398ea0
    // XP2 declaration 0x2398f10
    virtual ~AllDistricts();
    // XP2 declaration 0x2398f40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25612e0
    AllDistricts();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnDistrictConstructed;  // 0x58
    xp2::Type<"GameCore::Message::Handle"> m_OnDistrictDestroyed;  // 0x68
};

} // namespace xp2::GameEffects::Collections
