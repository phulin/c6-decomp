#pragma once

#include "c6/requirements.hpp"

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

#if 0 // XP2 scaffold
// GameEffects::Requirements::GameClimateLevelAtLeast
namespace GameEffects::Requirements {
class GameClimateLevelAtLeast : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23f2680
    // XP2 declaration 0x23f26e0
    virtual ~GameClimateLevelAtLeast();  // virtual slot 0
    // XP2 declaration 0x23f2530
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    GameCore::Message::Handle m_OnGameTurnStarted;  // offset 0x88
    int m_iClimateLevel;  // offset 0x98
};
}
#endif // XP2 scaffold
