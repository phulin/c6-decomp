#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/Attachment.hpp"

namespace GameEffects::Effects {

class AttachModifierPlotUnitsEffect final : public Simulation::Modifiers::ObjectEffectAdapter {
public:
    explicit AttachModifierPlotUnitsEffect(Simulation::Modifiers::AttachmentBindings& data);
    ~AttachModifierPlotUnitsEffect() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo& info);
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    bool Apply(const Simulation::Modifiers::Object&) override;
    bool Remove(const Simulation::Modifiers::Object&) override;
    bool SupportsRemove() const override;
private:
    Simulation::Modifiers::AttachmentBindings& data_;
    GameEffects::ModifierSystem* system_ = nullptr;
    std::string m_ModifierId;
    Simulation::Modifiers::ModifierArguments m_Arguments;
};

} // namespace GameEffects::Effects
