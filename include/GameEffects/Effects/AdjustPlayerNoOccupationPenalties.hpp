#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/World.hpp"

namespace GameEffects::Effects {

class AdjustPlayerNoOccupationPenalties : public GameEffects::Effects::PlayerEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    using GameEffects::Effects::PlayerEffect::Apply;
    using GameEffects::Effects::PlayerEffect::Remove;
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    bool Apply(const Player&) override;
    bool Remove(const Player&) override;
    ~AdjustPlayerNoOccupationPenalties() override;
    explicit AdjustPlayerNoOccupationPenalties(Simulation::Modifiers::WorldBindings&);
private:
    bool m_bNoPenalties;  // 0x8
};

} // namespace GameEffects::Effects
