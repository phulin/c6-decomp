#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/World.hpp"

namespace GameEffects::Effects {

class AdjustAccumulatingBonus : public Simulation::Modifiers::PlayerEffectAdapter {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    explicit AdjustAccumulatingBonus(Simulation::Modifiers::WorldBindings& bindings);
    ~AdjustAccumulatingBonus() override;
    using Simulation::Modifiers::PlayerEffectAdapter::Apply;
    using Simulation::Modifiers::PlayerEffectAdapter::Remove;
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    bool Apply(const Player&) override;
    bool Remove(const Player&) override;
    int m_iIncrement;  // 0x8
    int m_iInterval;  // 0xc
    GameCore::GovernmentBonusTypes m_eBonus;  // 0x10
};

} // namespace GameEffects::Effects
