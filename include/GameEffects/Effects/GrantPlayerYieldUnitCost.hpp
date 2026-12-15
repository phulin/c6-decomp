#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/Attachment.hpp"

namespace GameEffects::Effects {

class GrantPlayerYieldUnitCost : public GameEffects::Effects::UnitEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    GrantPlayerYieldUnitCost();
    ~GrantPlayerYieldUnitCost() override;
    using GameEffects::Effects::UnitEffect::Apply;
    using GameEffects::Effects::UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;
private:
    int m_Yield;  // 0x8
    int m_UnitCostPercent;  // 0xc
};

} // namespace GameEffects::Effects
