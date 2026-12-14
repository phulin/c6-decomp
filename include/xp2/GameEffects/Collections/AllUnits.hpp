#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Collections/SimpleCollection.hpp"

namespace xp2::GameEffects::Collections {

class AllUnits : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x233f340
    // XP2 declaration 0x233f3b0
    virtual ~AllUnits();
    // XP2 declaration 0x233f3e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x245b970
    AllUnits();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitCreatedEventHandle;  // 0x58
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitDestroyedEventHandle;  // 0x68
};

} // namespace xp2::GameEffects::Collections
