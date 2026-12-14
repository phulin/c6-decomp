#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerConqueredXCityStates : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x237cc60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x237cc70
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;
    // XP2 declaration 0x237cf30
    virtual ~PlayerConqueredXCityStates();
private:
    GameEffects::ArgumentNumeric m_conqueredTriggerCount;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnCityConqueredEventHandle;  // 0x90
    xp2::Type<"GameCore::Message::Handle"> m_OnWMDDirectCityHitsChangedEventHandle;  // 0xa0
};

} // namespace xp2::GameEffects::Requirements
