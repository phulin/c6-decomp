#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Collections/SimpleCollection.hpp"

namespace xp2::GameEffects::Collections {

class AllianceUnits : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x239ade0
    // XP2 declaration 0x239ae50
    virtual ~AllianceUnits();
    // XP2 declaration 0x239ae80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25657c0
    AllianceUnits();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitCreatedEventHandle;  // 0x58
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitDestroyedEventHandle;  // 0x68
};

} // namespace xp2::GameEffects::Collections
