#pragma once

#include "xp2/types.hpp"
#include "c6/modifiers/attachment_effects.hpp"

#include <string>

namespace GameEffects::Effects {

class AssignUnitProperty : public GameEffects::Effects::UnitEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    explicit AssignUnitProperty(c6::modifiers::AttachmentBindings&);
    ~AssignUnitProperty() override;
    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const c6::modifiers::Definition&) override;
    bool Apply(const Unit&) override;
    bool Remove(const Unit&) override;
private:
    uint32_t m_Key;  // 0x8
    std::string m_Value;  // 0x10
    std::string m_RemoveValue;  // 0x28
};

} // namespace GameEffects::Effects
