#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/ScenarioVictory.hpp"

namespace c6::requirements {

class TeamHasMostPromotionClass : public ScenarioRequirement {
public:
    // Linux XP2 RVA 0x2552710
    explicit TeamHasMostPromotionClass(ScenarioBindings& data) : ScenarioRequirement(data) {}
    // Linux XP2 RVA 0x2393b70
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_TEAM_HAS_MOST_PROMOTION_CLASS"; }
    ~TeamHasMostPromotionClass() override;
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    // XP2 declaration 0x2393b90
    void PushTextArguments(GameEffects::LocalizedString & str) const;
    bool CheckUnitCount(int& count, std::vector<const std::vector<int>*>& tied) const;
    void OnGameTurnStarted();
    void OnUnitCreatedOrDestroyed(const initialization::StartingUnit*);
    unsigned CountTeamScore(const std::vector<int>*) const;
    unsigned CountPromotionClass(const std::vector<int>*) const;
    int FindLowestPlayerID(const std::vector<int>*) const;
private:
    std::array<Unsubscribe, 3> handles_{};
    std::string m_promotionClass{};
    std::int32_t m_team{};
};

} // namespace c6::requirements
