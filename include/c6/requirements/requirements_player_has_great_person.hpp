#pragma once

#include "xp2/types.hpp"

#include "c6/requirements/requirements.hpp"

namespace c6::requirements {

class PlayerHasGreatPerson : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x25c5a20
    PlayerHasGreatPerson() = default;
    // Linux XP2 RVA 0x23bd7a0
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLAYER_HAS_GREAT_PERSON"; }
private:
    Unsubscribe m_OnGreatPersonCreated{};
    Unsubscribe m_OnGreatPersonActivated{};
    Unsubscribe m_OnUnitRetreated{};
    Unsubscribe m_OnUnitDestroyed{};
    std::int32_t m_eGreatPerson{};

public:
    // XP2 declaration 0x23bd7b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23bd7c0
    bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23bda60
    // XP2 declaration 0x23bdb30
    void Destruct();
    // XP2 declaration 0x23bdb50
    GameEffects::RequirementState Test();
    // XP2 declaration 0x23bdcc0
    void OnUnitChanged(GameCore::Unit::Instance * pkUnit);
};

} // namespace c6::requirements
