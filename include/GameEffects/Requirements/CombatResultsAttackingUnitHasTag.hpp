#pragma once

#include "GameEffects/Objects/PlotEvents.hpp"

namespace GameEffects::Requirements {

class CombatResultsAttackingUnitHasTag : public GameEffects::Requirements::ConstRequirement {
public:
    explicit CombatResultsAttackingUnitHasTag(c6::modifiers::events::PlotEvents&);
    ~CombatResultsAttackingUnitHasTag() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool OnInitialize(const c6::requirements::Parameters&) override;
private:
    c6::modifiers::events::PlotEvents& data_;
};

} // namespace GameEffects::Requirements
