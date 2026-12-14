#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Collections/SimpleCollection.hpp"

namespace xp2::GameEffects::Collections {

class AllianceTrainedUnits : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x239abd0
    // XP2 declaration 0x239ac30
    virtual ~AllianceTrainedUnits();
    // XP2 declaration 0x239ac60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2564e20
    AllianceTrainedUnits();
private:
    GameEffects::AllianceReference m_Alliance;  // 0x58
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitCreatedEventHandle;  // 0x68
};

} // namespace xp2::GameEffects::Collections
