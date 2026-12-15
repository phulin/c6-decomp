#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/ScenarioVictory.hpp"

namespace GameEffects::Requirements {

class TeamHasMostReligionFollowers : public Simulation::Requirements::ScenarioRequirement {
public:
    // Linux XP2 RVA 0x2553410
    explicit TeamHasMostReligionFollowers(Simulation::Requirements::ScenarioBindings& data) : Simulation::Requirements::ScenarioRequirement(data) {}
    // Linux XP2 RVA 0x2394660
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_TEAM_HAS_MOST_RELIGION_FOLLOWERS"; }
    ~TeamHasMostReligionFollowers() override;
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    // XP2 declaration 0x2394680
    void PushTextArguments(GameEffects::LocalizedString & str) const;
    bool CheckFollowerCount(int& count, std::vector<const GameCore::Player::List*>& tied) const;
    void OnGameTurnStarted();
private:
    std::array<Simulation::Requirements::Unsubscribe, 1> handles_{};
};

} // namespace GameEffects::Requirements
