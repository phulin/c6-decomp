#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace Simulation::Requirements {

struct GameConditions;

}

namespace GameEffects::Requirements {

class GameTurnAtLeast : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x250fdd0
    explicit GameTurnAtLeast(Simulation::Requirements::GameConditions& data) : data_(&data) {}
    // Linux XP2 RVA 0x237a680
    // Linux XP2 RVA 0x237a6e0
    ~GameTurnAtLeast() override { if (m_OnGameTurnIncrementedEventHandle) m_OnGameTurnIncrementedEventHandle(); }
    // Linux XP2 RVA 0x237a3c0
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_GAME_TURN_ATLEAST"; }
    bool OnInitialize(const Simulation::Requirements::Parameters& p) override;
    bool IsTurnAtLeast() const;
    GameEffects::RequirementState Test() override;
    void OnGameTurnIncremented();
private:
    Simulation::Requirements::GameConditions* data_;
    Simulation::Requirements::Unsubscribe m_OnGameTurnIncrementedEventHandle{};
    std::int32_t m_MinGameTurn{};
    bool m_AdjustForGameSpeed{};

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x237a3e0
    void PushTextArguments(GameEffects::LocalizedString & str) const;
};

} // namespace GameEffects::Requirements
