#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Collections/SimpleCollection.hpp"

namespace xp2::GameEffects::Collections {

class EmergencyUnits : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x239da40
    // XP2 declaration 0x239dab0
    virtual ~EmergencyUnits();
    // XP2 declaration 0x239dae0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x256a790
    EmergencyUnits();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitCreatedEventHandle;  // 0x58
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitDestroyedEventHandle;  // 0x68
};

} // namespace xp2::GameEffects::Collections
