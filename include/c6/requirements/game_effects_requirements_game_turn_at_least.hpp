#pragma once

#include "c6/requirements.hpp"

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
};

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameEffects::Requirements::GameTurnAtLeast
namespace GameEffects::Requirements {
class GameTurnAtLeast : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x237a680
    // XP2 declaration 0x237a6e0
    virtual ~GameTurnAtLeast();  // virtual slot 0
    // XP2 declaration 0x237a3d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x237a3e0
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;  // virtual slot 21
private:
    GameCore::Message::Handle m_OnGameTurnIncrementedEventHandle;  // offset 0x88
    int m_MinGameTurn;  // offset 0x98
    bool m_AdjustForGameSpeed;  // offset 0x9c
};
}
#endif // XP2 scaffold
