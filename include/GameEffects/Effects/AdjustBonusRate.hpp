#pragma once

#include "xp2/types.hpp"
#include "c6/modifiers/world_effects.hpp"

namespace GameEffects::Effects {

class AdjustBonusRate : public GameEffects::Effects::PlayerEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    explicit AdjustBonusRate(c6::modifiers::WorldBindings& bindings);
    ~AdjustBonusRate() override;
    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const c6::modifiers::Definition&) override;
    bool Apply(const Player&) override;
    bool Remove(const Player&) override;
    int m_iBonusRate;  // 0x8
    GameCore::GovernmentBonusTypes m_eBonus;  // 0xc
};

} // namespace GameEffects::Effects
