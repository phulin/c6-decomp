#pragma once

#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace c6::initialization { struct StartingUnit; }

namespace c6::requirements {

struct Scenario;

class UnitHasAbility : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x2559c00
    UnitHasAbility() = default;
    // Linux XP2 RVA 0x2396ca0
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_UNIT_HAS_ABILITY"; }
    explicit UnitHasAbility(Scenario& data) : data_(&data) {}
    static void GetTypeInfo(GameEffects::TypeInfo&);
    ~UnitHasAbility() override;
    bool OnInitialize(const c6::requirements::Parameters&) override;
    c6::requirements::State Test() override;
private:
    c6::requirements::Scenario* data_ = nullptr;
    Unsubscribe m_OnUnitAbilityEarnedHandle{};
    Unsubscribe m_OnUnitAbilityRevokedHandle{};
    std::int32_t m_AbilityType{};
    void OnUnitAbilityChanged(const initialization::StartingUnit* unit, int ability);
};

} // namespace c6::requirements
