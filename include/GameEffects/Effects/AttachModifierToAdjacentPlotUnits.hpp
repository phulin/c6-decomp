#pragma once

#include "xp2/types.hpp"
#include "c6/modifiers/attachment_effects.hpp"

namespace GameEffects::Effects {

class AttachModifierToAdjacentPlotUnits final : public c6::modifiers::BaseEffect {
public:
    explicit AttachModifierToAdjacentPlotUnits(c6::modifiers::AttachmentBindings& data);
    ~AttachModifierToAdjacentPlotUnits() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo& info);
    bool Initialize(const c6::modifiers::Definition&) override;
    bool Apply(const c6::modifiers::Object&) override;
    bool Remove(const c6::modifiers::Object&) override;
    bool SupportsRemove() const override;
private:
    c6::modifiers::AttachmentBindings& data_;
    c6::modifiers::ModifierSystem* system_ = nullptr;
    std::string m_ModifierId;
    c6::modifiers::ModifierArguments m_Arguments;
};

} // namespace GameEffects::Effects
