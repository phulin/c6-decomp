#pragma once

#include "GameEffects/Objects/PlotEvents.hpp"
#include "GameEffects/Effects/Attachment.hpp"

namespace GameEffects::Effects {

class GrantFreeUnitOnPlot : public GameEffects::Effects::BaseEffect {
public:
    explicit GrantFreeUnitOnPlot(c6::modifiers::events::PlotEvents&);
    ~GrantFreeUnitOnPlot() override;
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
};

} // namespace GameEffects::Effects
