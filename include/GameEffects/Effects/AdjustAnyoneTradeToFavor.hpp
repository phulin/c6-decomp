#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/World.hpp"

namespace GameEffects::Effects {

class AdjustAnyoneTradeToFavor : public GameEffects::Effects::PlayerEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    using GameEffects::Effects::PlayerEffect::Apply;
    using GameEffects::Effects::PlayerEffect::Remove;
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    bool Apply(const Player&) override;
    bool Remove(const Player&) override;
    ~AdjustAnyoneTradeToFavor() override;
    explicit AdjustAnyoneTradeToFavor(Simulation::Modifiers::WorldBindings&);
private:
    int m_iAmount;  // 0x8
};

} // namespace GameEffects::Effects
