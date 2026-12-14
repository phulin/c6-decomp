#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class TeamConqueredXCityStates : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2391a70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2391a80
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;
    // XP2 declaration 0x2391f20
    virtual ~TeamConqueredXCityStates();
private:
    GameEffects::ArgumentNumeric m_conqueredTriggerCount;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnCityConqueredEventHandle;  // 0x90
    xp2::Type<"GameCore::Message::Handle"> m_OnCityCededEventHandle;  // 0xa0
    xp2::Type<"GameCore::Message::Handle"> m_OnCityReturnedEventHandle;  // 0xb0
    xp2::Type<"GameCore::Message::Handle"> m_OnWMDDirectCityHitsChangedEventHandle;  // 0xc0
};

} // namespace xp2::GameEffects::Requirements
