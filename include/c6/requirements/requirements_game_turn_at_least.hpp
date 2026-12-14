#pragma once

#include "xp2/types.hpp"

#include "c6/requirements/requirements.hpp"

namespace c6::requirements {

struct GameConditions;

class GameTurnAtLeast : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x250fdd0
    explicit GameTurnAtLeast(GameConditions& data) : data_(&data) {}
    ~GameTurnAtLeast() override { if (m_OnGameTurnIncrementedEventHandle) m_OnGameTurnIncrementedEventHandle(); }
    // Linux XP2 RVA 0x237a3c0
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_GAME_TURN_ATLEAST"; }
    bool OnInitialize(const Parameters& p) override;
    bool IsTurnAtLeast() const;
    State Test() override;
    void OnGameTurnIncremented();
private:
    GameConditions* data_;
    Unsubscribe m_OnGameTurnIncrementedEventHandle{};
    std::int32_t m_MinGameTurn{};
    bool m_AdjustForGameSpeed{};

public:
    // XP2 declaration 0x237a3d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x237a3e0
    void PushTextArguments(GameEffects::LocalizedString & str) const;
    // XP2 declaration 0x237a680
    // XP2 declaration 0x237a6e0
    void Destruct();
};

} // namespace c6::requirements
