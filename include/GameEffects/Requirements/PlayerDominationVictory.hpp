#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/ScenarioVictory.hpp"

namespace c6::requirements {

class PlayerDominationVictory final : public ScenarioRequirement {
public:
    // Linux XP2 RVA 0x25bed80
    explicit PlayerDominationVictory(ScenarioBindings& data) : ScenarioRequirement(data) {}
    // Linux XP2 RVA 0x23ba680
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLAYER_DOMINATION_VICTORY"; }
private:
    int m_PlayerId = -1;
    std::array<Unsubscribe, 4> handles_{};

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    bool GetProgress(int& current, int& total) const override;
    bool OnInitialize(const Parameters&) override;
    ~PlayerDominationVictory() override;
    State Test() override;
    void OnCityBuiltOrDestroyed(const found_city::Record*);
    void OnCityRazed(int, const found_city::Record*);
    void OnPlayerRemoved(int player);
};

} // namespace c6::requirements
