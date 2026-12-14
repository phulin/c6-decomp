#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/Attachment.hpp"

namespace GameEffects::Effects {

class GrantPlayerYieldUnitCost : public GameEffects::Effects::UnitEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    explicit GrantPlayerYieldUnitCost(Simulation::Modifiers::AttachmentBindings&);
    ~GrantPlayerYieldUnitCost() override;
    using GameEffects::Effects::UnitEffect::Apply;
    using GameEffects::Effects::UnitEffect::Remove;
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    bool Apply(const Unit&) override;
    bool Remove(const Unit&) override;
private:
    int m_Yield;  // 0x8
    int m_UnitCostPercent;  // 0xc
};

} // namespace GameEffects::Effects
