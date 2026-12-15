#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/Attachment.hpp"

namespace GameEffects::Effects {

class AdjustUnitDisasterCharges : public GameEffects::Effects::UnitEffect {
public:
    bool Initialize(const EffectParameters&) override;
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;
    virtual ~AdjustUnitDisasterCharges();
    AdjustUnitDisasterCharges();
    using GameEffects::Effects::UnitEffect::Apply;
    using GameEffects::Effects::UnitEffect::Remove;
private:
    int m_Amount;  // 0x8
    ModifierObjectReference m_Owner;  // 0x10
};

} // namespace GameEffects::Effects
