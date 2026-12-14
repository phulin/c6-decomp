#pragma once

#include "c6/modifiers/events/plot_events.hpp"
#include "c6/modifiers/attachment_effects.hpp"

namespace GameEffects::Effects {

class StealPopOnPlotToCreateUnit : public GameEffects::Effects::BaseEffect {
public:
    explicit StealPopOnPlotToCreateUnit(c6::modifiers::events::PlotEvents&);
    ~StealPopOnPlotToCreateUnit() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool Initialize(const c6::modifiers::Definition&) override;
    bool Apply(const c6::modifiers::Object&) override;
    bool Remove(const c6::modifiers::Object&) override;
    bool SupportsRemove() const override;
private:
    c6::modifiers::events::PlotEvents& data_;
    std::int32_t m_UnitType = -1;
    bool m_AllowUniqueOverride{}, m_AllowAlternative{};
    int m_Amount{};
};

} // namespace GameEffects::Effects
