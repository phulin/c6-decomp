#pragma once

#include "xp2/types.hpp"
#include "c6/modifiers/world_effects.hpp"

namespace GameEffects::Effects {

class AdjustDisablePatronage : public GameEffects::Effects::PlayerEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const c6::modifiers::Definition&) override;
    bool Apply(const Player&) override;
    bool Remove(const Player&) override;
    bool SupportsRemove() const override;
    ~AdjustDisablePatronage() override;
    explicit AdjustDisablePatronage(c6::modifiers::WorldBindings&);
private:
    bool m_bDisable;  // 0x8
    GameCore::YieldTypes m_Yield;  // 0xc
};

} // namespace GameEffects::Effects
