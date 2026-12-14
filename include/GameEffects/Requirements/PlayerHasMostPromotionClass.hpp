#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/ScenarioVictory.hpp"

namespace GameEffects::Requirements {

class PlayerHasMostPromotionClass : public Simulation::Requirements::ScenarioRequirement {
public:
    // Linux XP2 RVA 0x2526dc0
    explicit PlayerHasMostPromotionClass(Simulation::Requirements::ScenarioBindings& data) : Simulation::Requirements::ScenarioRequirement(data) {}
    // Linux XP2 RVA 0x23837d0
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLAYER_HAS_MOST_PROMOTION_CLASS"; }
    ~PlayerHasMostPromotionClass() override;
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    // XP2 declaration 0x23837f0
    void PushTextArguments(GameEffects::LocalizedString & str) const;
    bool CheckUnitCount(int& count, std::vector<int>& tied) const;
    void OnGameTurnStarted();
    void OnUnitCreatedOrDestroyed(const GameCore::Unit::Instance*);
private:
    std::array<Simulation::Requirements::Unsubscribe, 3> handles_{};
    std::string m_promotionClass{};
};

} // namespace GameEffects::Requirements
