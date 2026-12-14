#pragma once

#include "GameEffects/Effects/World.hpp"

namespace GameEffects::Effects {

class AdjustUnitEnableWallAttackWholeGame : public Simulation::Modifiers::PlayerEffectAdapter {
public:
    explicit AdjustUnitEnableWallAttackWholeGame(Simulation::Modifiers::WorldBindings&);
    ~AdjustUnitEnableWallAttackWholeGame() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo&);
    using Simulation::Modifiers::PlayerEffectAdapter::Apply;
    using Simulation::Modifiers::PlayerEffectAdapter::Remove;
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    bool Apply(const Player&) override;
    bool Remove(const Player&) override;
private:
    bool m_Enable;
};

} // namespace GameEffects::Effects
