#pragma once

#include "xp2/types.hpp"

#include "c6/requirements/requirements.hpp"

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

public:
    // XP2 declaration 0x2396530
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2396540
    bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2396770
    // XP2 declaration 0x23967d0
    void Destruct();
    // XP2 declaration 0x23967f0
    GameEffects::RequirementState Test();
};

} // namespace c6::requirements
