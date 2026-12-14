#pragma once

#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameCore::Unit { struct Instance; }

namespace Simulation::Requirements {

struct Scenario;

}

namespace GameEffects::Requirements {

class UnitHasAbility : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x2559c00
    UnitHasAbility() = default;
    // Linux XP2 RVA 0x2396ca0
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_UNIT_HAS_ABILITY"; }
    explicit UnitHasAbility(Simulation::Requirements::Scenario& data) : data_(&data) {}
    static void GetTypeInfo(GameEffects::TypeInfo&);
    ~UnitHasAbility() override;
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
private:
    Simulation::Requirements::Scenario* data_ = nullptr;
    Simulation::Requirements::Unsubscribe m_OnUnitAbilityEarnedHandle{};
    Simulation::Requirements::Unsubscribe m_OnUnitAbilityRevokedHandle{};
    std::int32_t m_AbilityType{};
    void OnUnitAbilityChanged(const GameCore::Unit::Instance* unit, int ability);
};

} // namespace GameEffects::Requirements
