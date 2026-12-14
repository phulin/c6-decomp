#pragma once

#include "c6/modifiers/events/plot_events.hpp"

namespace GameEffects::Requirements {

class UnitDeathKilledByUnit : public GameEffects::Requirements::ConstRequirement {
public:
    explicit UnitDeathKilledByUnit(c6::modifiers::events::PlotEvents&);
    ~UnitDeathKilledByUnit() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool OnInitialize(const c6::requirements::Parameters&) override;
private:
    c6::modifiers::events::PlotEvents& data_;
};

} // namespace GameEffects::Requirements
