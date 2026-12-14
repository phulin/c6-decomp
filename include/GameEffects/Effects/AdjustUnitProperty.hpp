#pragma once

#include "xp2/types.hpp"
#include "c6/modifiers/attachment_effects.hpp"

namespace GameEffects::Effects {

class AdjustUnitProperty : public GameEffects::Effects::UnitEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    explicit AdjustUnitProperty(c6::modifiers::AttachmentBindings& bindings);
    ~AdjustUnitProperty() override;
    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const c6::modifiers::Definition&) override;
    bool Apply(const Unit& object) override;
    bool Remove(const Unit& object) override;
private:
    uint32_t m_Key;  // 0x8
    int32_t m_Amount;  // 0xc
};

} // namespace GameEffects::Effects
