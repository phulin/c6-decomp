#pragma once

#include "c6/requirements/requirements.hpp"

namespace c6::requirements {

struct GameConditions;

class GameClimateLevelAtLeast : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x262e490
    explicit GameClimateLevelAtLeast(GameConditions& data) : data_(&data) {}
    ~GameClimateLevelAtLeast() override { if (m_OnGameTurnStarted) m_OnGameTurnStarted(); }
    // Linux XP2 RVA 0x23f2520
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_GAME_CLIMATE_CHANGE_LEVEL_AT_LEAST"; }
    bool OnInitialize(const Parameters& p) override;
    State Test() override;
    void OnTurnStarted();
private:
    GameConditions* data_;
    Unsubscribe m_OnGameTurnStarted{};
    std::int32_t m_iClimateLevel{};
};

} // namespace c6::requirements
