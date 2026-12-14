#pragma once

#include "GameEffects/Objects/PlotEvents.hpp"
#include "GameEffects/Effects/Attachment.hpp"

namespace GameEffects::Effects {

class GrantFreeUnitOnPlot : public Simulation::Modifiers::ObjectEffectAdapter {
public:
    explicit GrantFreeUnitOnPlot(Simulation::Modifiers::Events::PlotEvents&);
    ~GrantFreeUnitOnPlot() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    bool Apply(const Simulation::Modifiers::Object&) override;
    bool Remove(const Simulation::Modifiers::Object&) override;
    bool SupportsRemove() const override;
private:
    Simulation::Modifiers::Events::PlotEvents& data_;
    std::int32_t m_UnitType = -1;
    bool m_AllowUniqueOverride{}, m_AllowAlternative{};
};

} // namespace GameEffects::Effects
