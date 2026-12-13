#pragma once

#include "c6/requirements.hpp"

namespace c6::requirements {

class TeamHasMostTerritory : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x2553c40
    TeamHasMostTerritory() = default;
    // Linux XP2 RVA 0x2394ba0
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_TEAM_HAS_MOST_TERRITORY"; }
private:
    Unsubscribe m_OnGameTurnIncrementedEventHandle{};
};

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameEffects::Requirements::TeamHasMostTerritory
namespace GameEffects::Requirements {
class TeamHasMostTerritory : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2394e00
    // XP2 declaration 0x2394e60
    virtual ~TeamHasMostTerritory();  // virtual slot 0
    // XP2 declaration 0x2394bb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2394bc0
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;  // virtual slot 21
private:
    // XP2 declaration 0x2394d50
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 22
    // XP2 declaration 0x2394e80
    virtual GameEffects::RequirementState Test();  // virtual slot 23
    // XP2 declaration 0x2395240
    void OnGameTurnStarted();
    // XP2 declaration 0x2394d40
    static int GetTerritorySize(const GameCore::Player::Instance * p);
    GameCore::Message::Handle m_OnGameTurnIncrementedEventHandle;  // offset 0x88
};
}
#endif // XP2 scaffold
