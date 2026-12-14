#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Collections/SimpleCollection.hpp"

namespace xp2::GameEffects::Collections {

class PlayerUnits : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x2341fc0
    // XP2 declaration 0x2342030
    virtual ~PlayerUnits();
    // XP2 declaration 0x2342060
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2464970
    PlayerUnits();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitCreatedEventHandle;  // 0x58
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitDestroyedEventHandle;  // 0x68
};

} // namespace xp2::GameEffects::Collections
