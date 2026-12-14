#pragma once

#include "xp2/types.hpp"
#include "c6/modifiers/world_effects.hpp"

namespace GameEffects::Effects {

class AdjustAccumulatingBonus : public GameEffects::Effects::PlayerEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    explicit AdjustAccumulatingBonus(c6::modifiers::WorldBindings& bindings);
    ~AdjustAccumulatingBonus() override;
    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const c6::modifiers::Definition&) override;
    bool Apply(const Player&) override;
    bool Remove(const Player&) override;
    int m_iIncrement;  // 0x8
    int m_iInterval;  // 0xc
    GameCore::GovernmentBonusTypes m_eBonus;  // 0x10
};

} // namespace GameEffects::Effects
