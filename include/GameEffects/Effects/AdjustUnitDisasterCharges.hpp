#pragma once

#include "xp2/types.hpp"
#include "c6/modifiers/attachment_effects.hpp"

namespace GameEffects::Effects {

class AdjustUnitDisasterCharges : public GameEffects::Effects::UnitEffect {
public:
    bool Initialize(const c6::modifiers::Definition&) override;
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    bool Apply(const Unit&) override;
    bool Remove(const Unit&) override;
    virtual ~AdjustUnitDisasterCharges();
    explicit AdjustUnitDisasterCharges(c6::modifiers::AttachmentBindings&);
    using UnitEffect::Apply;
    using UnitEffect::Remove;
private:
    int m_Amount;  // 0x8
    c6::modifiers::Object m_Owner;  // 0x10
};

} // namespace GameEffects::Effects
