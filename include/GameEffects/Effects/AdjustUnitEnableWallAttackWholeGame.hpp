#pragma once

#include "c6/modifiers/world_effects.hpp"

namespace GameEffects::Effects {

class AdjustUnitEnableWallAttackWholeGame : public GameEffects::Effects::PlayerEffect {
public:
    explicit AdjustUnitEnableWallAttackWholeGame(c6::modifiers::WorldBindings&);
    ~AdjustUnitEnableWallAttackWholeGame() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo&);
    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const c6::modifiers::Definition&) override;
    bool Apply(const Player&) override;
    bool Remove(const Player&) override;
private:
    bool m_Enable;
};

} // namespace GameEffects::Effects
