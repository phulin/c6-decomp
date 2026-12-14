#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/ScenarioVictory.hpp"

namespace c6::requirements {

class TeamHasMostReligionFollowers : public ScenarioRequirement {
public:
    // Linux XP2 RVA 0x2553410
    explicit TeamHasMostReligionFollowers(ScenarioBindings& data) : ScenarioRequirement(data) {}
    // Linux XP2 RVA 0x2394660
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_TEAM_HAS_MOST_RELIGION_FOLLOWERS"; }
    ~TeamHasMostReligionFollowers() override;
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    // XP2 declaration 0x2394680
    void PushTextArguments(GameEffects::LocalizedString & str) const;
    bool CheckFollowerCount(int& count, std::vector<const std::vector<int>*>& tied) const;
    void OnGameTurnStarted();
private:
    std::array<Unsubscribe, 1> handles_{};
};

} // namespace c6::requirements
