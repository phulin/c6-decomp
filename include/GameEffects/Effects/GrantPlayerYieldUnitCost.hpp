#pragma once

#include "xp2/types.hpp"
#include "c6/modifiers/attachment_effects.hpp"

namespace GameEffects::Effects {

class GrantPlayerYieldUnitCost : public GameEffects::Effects::UnitEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    explicit GrantPlayerYieldUnitCost(c6::modifiers::AttachmentBindings&);
    ~GrantPlayerYieldUnitCost() override;
    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const c6::modifiers::Definition&) override;
    bool Apply(const Unit&) override;
    bool Remove(const Unit&) override;
private:
    int m_Yield;  // 0x8
    int m_UnitCostPercent;  // 0xc
};

} // namespace GameEffects::Effects
