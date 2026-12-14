#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/ScenarioVictory.hpp"

namespace GameEffects::Requirements {

class PlayerDominationVictory final : public Simulation::Requirements::ScenarioRequirement {
public:
    // Linux XP2 RVA 0x25bed80
    explicit PlayerDominationVictory(Simulation::Requirements::ScenarioBindings& data) : Simulation::Requirements::ScenarioRequirement(data) {}
    // Linux XP2 RVA 0x23ba680
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLAYER_DOMINATION_VICTORY"; }
private:
    int m_PlayerId = -1;
    std::array<Simulation::Requirements::Unsubscribe, 4> handles_{};

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    bool GetProgress(int& current, int& total) const override;
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    ~PlayerDominationVictory() override;
    GameEffects::RequirementState Test() override;
    void OnCityBuiltOrDestroyed(const GameCore::City::Instance*);
    void OnCityRazed(int, const GameCore::City::Instance*);
    void OnPlayerRemoved(int player);
};

} // namespace GameEffects::Requirements
