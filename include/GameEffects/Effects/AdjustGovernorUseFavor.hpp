#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/World.hpp"

namespace GameEffects::Effects {

class AdjustGovernorUseFavor : public GameEffects::Effects::PlayerEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    using GameEffects::Effects::PlayerEffect::Apply;
    using GameEffects::Effects::PlayerEffect::Remove;
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    bool Apply(const Player&) override;
    bool Remove(const Player&) override;
    ~AdjustGovernorUseFavor() override;
    explicit AdjustGovernorUseFavor(Simulation::Modifiers::WorldBindings&);
private:
    GameCore::GovernorTypes m_GovernorType;  // 0x8
    bool m_bNeutralize;  // 0xc
    int m_iFavorAmount;  // 0x10
};

} // namespace GameEffects::Effects
