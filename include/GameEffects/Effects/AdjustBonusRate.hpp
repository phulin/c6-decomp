#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/World.hpp"

namespace GameEffects::Effects {

class AdjustBonusRate : public Simulation::Modifiers::PlayerEffectAdapter {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    explicit AdjustBonusRate(Simulation::Modifiers::WorldBindings& bindings);
    ~AdjustBonusRate() override;
    using Simulation::Modifiers::PlayerEffectAdapter::Apply;
    using Simulation::Modifiers::PlayerEffectAdapter::Remove;
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    bool Apply(const Player&) override;
    bool Remove(const Player&) override;
    int m_iBonusRate;  // 0x8
    GameCore::GovernmentBonusTypes m_eBonus;  // 0xc
};

} // namespace GameEffects::Effects
