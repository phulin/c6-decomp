#pragma once

#include "xp2/types.hpp"
#include "c6/modifiers/world_effects.hpp"

namespace GameEffects::Effects {

class AdjustGovernorUseFavor : public GameEffects::Effects::PlayerEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const c6::modifiers::Definition&) override;
    bool Apply(const Player&) override;
    bool Remove(const Player&) override;
    ~AdjustGovernorUseFavor() override;
    explicit AdjustGovernorUseFavor(c6::modifiers::WorldBindings&);
private:
    GameCore::GovernorTypes m_GovernorType;  // 0x8
    bool m_bNeutralize;  // 0xc
    int m_iFavorAmount;  // 0x10
};

} // namespace GameEffects::Effects
