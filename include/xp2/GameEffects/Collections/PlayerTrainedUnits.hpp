#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Collections/SimpleCollection.hpp"

namespace xp2::GameEffects::Collections {

class PlayerTrainedUnits : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x239fa40
    // XP2 declaration 0x239faa0
    virtual ~PlayerTrainedUnits();
    // XP2 declaration 0x239fad0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x256f270
    PlayerTrainedUnits();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitInitializedEventHandle;  // 0x58
};

} // namespace xp2::GameEffects::Collections
