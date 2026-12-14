#pragma once

#include "GameEffects/Effects/Attachment.hpp"

namespace GameEffects::Effects {

class AttachUnitModifier : public Simulation::Modifiers::ObjectEffectAdapter {
public:
    explicit AttachUnitModifier(Simulation::Modifiers::AttachmentBindings&);
    ~AttachUnitModifier() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    bool Apply(const Simulation::Modifiers::Object&) override;
    bool Remove(const Simulation::Modifiers::Object&) override;
private:
    Simulation::Modifiers::Object Target(const Simulation::Modifiers::Object&) const;
    Simulation::Modifiers::AttachmentBindings& data_;
    GameEffects::ModifierSystem* system_ = nullptr;
    Simulation::Modifiers::Object m_Owner;
    std::string m_ModifierId;
};

} // namespace GameEffects::Effects
