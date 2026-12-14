#pragma once

#include "GameEffects/Objects/PlotEvents.hpp"

namespace GameEffects::Requirements {

class UnitDeathSpecificUnitType : public GameEffects::Requirements::ConstRequirement {
public:
    explicit UnitDeathSpecificUnitType(Simulation::Modifiers::Events::PlotEvents&);
    ~UnitDeathSpecificUnitType() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
private:
    Simulation::Modifiers::Events::PlotEvents& data_;
};

} // namespace GameEffects::Requirements
