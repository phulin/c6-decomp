#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/ScenarioVictory.hpp"

namespace c6::requirements {

class PlayerHasMostReligionFollowers : public ScenarioRequirement {
public:
    // Linux XP2 RVA 0x2527a30
    explicit PlayerHasMostReligionFollowers(ScenarioBindings& data) : ScenarioRequirement(data) {}
    // Linux XP2 RVA 0x23840f0
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLAYER_HAS_MOST_RELIGION_FOLLOWERS"; }
    ~PlayerHasMostReligionFollowers() override;
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    // XP2 declaration 0x2384110
    void PushTextArguments(GameEffects::LocalizedString & str) const;
    bool CheckFollowerCount(int& count, std::vector<int>& tied) const;
    void OnGameTurnStarted();
private:
    std::array<Unsubscribe, 1> handles_{};
};

} // namespace c6::requirements
