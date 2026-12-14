#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace Simulation::Requirements {

struct GameConditions;

}

namespace GameEffects::Requirements {

class GameClimateLevelAtLeast : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x262e490
    explicit GameClimateLevelAtLeast(Simulation::Requirements::GameConditions& data) : data_(&data) {}
    // Linux XP2 RVA 0x23f2680
    // Linux XP2 RVA 0x23f26e0
    ~GameClimateLevelAtLeast() override { if (m_OnGameTurnStarted) m_OnGameTurnStarted(); }
    // Linux XP2 RVA 0x23f2520
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_GAME_CLIMATE_CHANGE_LEVEL_AT_LEAST"; }
    bool OnInitialize(const Simulation::Requirements::Parameters& p) override;
    GameEffects::RequirementState Test() override;
    void OnTurnStarted();
private:
    Simulation::Requirements::GameConditions* data_;
    Simulation::Requirements::Unsubscribe m_OnGameTurnStarted{};
    std::int32_t m_iClimateLevel{};

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace GameEffects::Requirements
