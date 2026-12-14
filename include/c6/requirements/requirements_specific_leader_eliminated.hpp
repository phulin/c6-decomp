#pragma once

#include "xp2/types.hpp"

#include "c6/requirements/requirements.hpp"

namespace c6::requirements {

class SpecificLeaderEliminated : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x254fef0
    SpecificLeaderEliminated() = default;
    // Linux XP2 RVA 0x23917b0
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_SPECIFIC_LEADER_ELIMINATED"; }
private:
    Unsubscribe m_OnPlayerTurnStartHandle{};
    std::int32_t m_eSpecificLeader{};

public:
    // XP2 declaration 0x23917c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23917d0
    bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23918e0
    // XP2 declaration 0x2391940
    void Destruct();
    // XP2 declaration 0x2391960
    GameEffects::RequirementState Test();
    // XP2 declaration 0x2391a50
    void OnPlayerTurnStart(const GameEffects::PlayerReference & player);
};

} // namespace c6::requirements
