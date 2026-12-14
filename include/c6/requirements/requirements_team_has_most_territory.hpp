#pragma once

#include "xp2/types.hpp"

#include "c6/requirements/requirements.hpp"

namespace c6::requirements {

class TeamHasMostTerritory : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x2553c40
    TeamHasMostTerritory() = default;
    // Linux XP2 RVA 0x2394ba0
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_TEAM_HAS_MOST_TERRITORY"; }
private:
    Unsubscribe m_OnGameTurnIncrementedEventHandle{};

public:
    // XP2 declaration 0x2394bb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2394bc0
    void PushTextArguments(GameEffects::LocalizedString & str) const;
    // XP2 declaration 0x2394d40
    static int GetTerritorySize(const GameCore::Player::Instance * p);
    // XP2 declaration 0x2394d50
    bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2394e00
    // XP2 declaration 0x2394e60
    void Destruct();
    // XP2 declaration 0x2394e80
    GameEffects::RequirementState Test();
    // XP2 declaration 0x2395240
    void OnGameTurnStarted();
};

} // namespace c6::requirements
