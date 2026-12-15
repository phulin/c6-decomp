#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/ScenarioVictory.hpp"

namespace GameEffects::Requirements {

class TeamHasMostPromotionClass : public Simulation::Requirements::ScenarioRequirement {
public:
    // Linux XP2 RVA 0x2552710
    explicit TeamHasMostPromotionClass(Simulation::Requirements::ScenarioBindings& data) : Simulation::Requirements::ScenarioRequirement(data) {}
    // Linux XP2 RVA 0x2393b70
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_TEAM_HAS_MOST_PROMOTION_CLASS"; }
    ~TeamHasMostPromotionClass() override;
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    // XP2 declaration 0x2393b90
    void PushTextArguments(GameEffects::LocalizedString & str) const;
    bool CheckUnitCount(int& count, std::vector<const GameCore::Player::List*>& tied) const;
    void OnGameTurnStarted();
    void OnUnitCreatedOrDestroyed(const GameCore::Unit::Instance*);
    unsigned CountTeamScore(const GameCore::Player::List*) const;
    unsigned CountPromotionClass(const GameCore::Player::List*) const;
    int FindLowestPlayerID(const GameCore::Player::List*) const;
private:
    std::array<Simulation::Requirements::Unsubscribe, 3> handles_{};
    std::string m_promotionClass{};
    std::int32_t m_team{};
};

} // namespace GameEffects::Requirements
