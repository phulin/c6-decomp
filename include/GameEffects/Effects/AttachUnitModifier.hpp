#pragma once

#include "c6/modifiers/attachment_effects.hpp"

namespace GameEffects::Effects {

class AttachUnitModifier : public GameEffects::Effects::BaseEffect {
public:
    explicit AttachUnitModifier(c6::modifiers::AttachmentBindings&);
    ~AttachUnitModifier() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool Initialize(const c6::modifiers::Definition&) override;
    bool Apply(const c6::modifiers::Object&) override;
    bool Remove(const c6::modifiers::Object&) override;
private:
    c6::modifiers::Object Target(const c6::modifiers::Object&) const;
    c6::modifiers::AttachmentBindings& data_;
    c6::modifiers::ModifierSystem* system_ = nullptr;
    c6::modifiers::Object m_Owner;
    std::string m_ModifierId;
};

} // namespace GameEffects::Effects
