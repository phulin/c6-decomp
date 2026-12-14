#pragma once

#include "GameEffects/Objects/PlotEvents.hpp"

namespace GameEffects::Requirements {

class UnitDeathSpecificUnitType : public GameEffects::Requirements::ConstRequirement {
public:
    explicit UnitDeathSpecificUnitType(c6::modifiers::events::PlotEvents&);
    ~UnitDeathSpecificUnitType() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool OnInitialize(const c6::requirements::Parameters&) override;
private:
    c6::modifiers::events::PlotEvents& data_;
};

} // namespace GameEffects::Requirements
