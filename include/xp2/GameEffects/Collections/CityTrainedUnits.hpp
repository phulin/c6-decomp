#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Collections/SimpleCollection.hpp"

namespace xp2::GameEffects::Collections {

class CityTrainedUnits : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x239b6f0
    // XP2 declaration 0x239b750
    virtual ~CityTrainedUnits();
    // XP2 declaration 0x239b780
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2566960
    CityTrainedUnits();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitInitializedEventHandle;  // 0x58
};

} // namespace xp2::GameEffects::Collections
