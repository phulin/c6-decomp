#pragma once

#include "c6/requirements.hpp"

namespace c6::requirements {

class PlayerEnvironment : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x251a5c0
    PlayerEnvironment() = default;
    // Linux XP2 RVA 0x237db20
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLAYER_ENVIRONMENT"; }
private:
    std::int32_t m_iPlotFeatureRemovedValue{};
    std::int32_t m_iNationalParkConstructedValue{};
    std::int32_t m_iForestPlacedValue{};
    std::int32_t m_iOveralExploitationScoreThreshold{};
    bool m_bBelowThreshold{};
    Unsubscribe m_OnTurnStartedHandle{};
};

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerEnvironment
namespace GameEffects::Requirements {
class PlayerEnvironment : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x237ddb0
    // XP2 declaration 0x237de10
    virtual ~PlayerEnvironment();  // virtual slot 0
    // XP2 declaration 0x237db30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x237db40
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 22
    // XP2 declaration 0x237de30
    virtual GameEffects::RequirementState Test();  // virtual slot 23
    // XP2 declaration 0x237df40
    void OnTurnStarted(const GameEffects::PlayerReference player);
    int m_iPlotFeatureRemovedValue;  // offset 0x88
    int m_iNationalParkConstructedValue;  // offset 0x8c
    int m_iForestPlacedValue;  // offset 0x90
    int m_iOveralExploitationScoreThreshold;  // offset 0x94
    bool m_bBelowThreshold;  // offset 0x98
    GameCore::Message::Handle m_OnTurnStartedHandle;  // offset 0xa0
};
}
#endif // XP2 scaffold
