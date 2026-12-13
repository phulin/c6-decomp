#pragma once

#include "c6/requirements.hpp"

namespace c6::requirements {

class UnitDeathXTurnsAgo : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x2557c50
    UnitDeathXTurnsAgo() = default;
    // Linux XP2 RVA 0x2396520
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_UNITDEATH_X_TURNS_AGO"; }
private:
    Unsubscribe m_OnTurnProgressed{};
    std::int32_t m_TurnDifference{};
    bool m_bScale{};
    std::int32_t m_eScalingType{};
};

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameEffects::Requirements::UnitDeathXTurnsAgo
namespace GameEffects::Requirements {
class UnitDeathXTurnsAgo : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2396770
    // XP2 declaration 0x23967d0
    virtual ~UnitDeathXTurnsAgo();  // virtual slot 0
    // XP2 declaration 0x2396530
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2396540
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 22
    // XP2 declaration 0x23967f0
    virtual GameEffects::RequirementState Test();  // virtual slot 23
    GameCore::Message::Handle m_OnTurnProgressed;  // offset 0x88
    int m_TurnDifference;  // offset 0x98
    bool m_bScale;  // offset 0x9c
    GameCore::GameSpeed_ScalingTypes m_eScalingType;  // offset 0xa0
};
}
#endif // XP2 scaffold
