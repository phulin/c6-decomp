#pragma once

#include "GameEffects/Objects/PlotEvents.hpp"

namespace GameEffects::Requirements {

class CombatResultsDefenderIsDistrict : public GameEffects::Requirements::ConstRequirement {
public:
    explicit CombatResultsDefenderIsDistrict(Simulation::Modifiers::Events::PlotEvents&);
    ~CombatResultsDefenderIsDistrict() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
private:
    Simulation::Modifiers::Events::PlotEvents& data_;
};

} // namespace GameEffects::Requirements
