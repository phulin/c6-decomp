#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class TeamHasMostTerritory : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2394bb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2394bc0
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;
private:
    // XP2 declaration 0x2394d40
    static int GetTerritorySize(const GameCore::Player::Instance * p);
    // XP2 declaration 0x2394d50
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
public:
    // XP2 declaration 0x2394e00
    // XP2 declaration 0x2394e60
    virtual ~TeamHasMostTerritory();
private:
    // XP2 declaration 0x2394e80
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2395240
    void OnGameTurnStarted();
    xp2::Type<"GameCore::Message::Handle"> m_OnGameTurnIncrementedEventHandle;  // 0x88
};

} // namespace xp2::GameEffects::Requirements
