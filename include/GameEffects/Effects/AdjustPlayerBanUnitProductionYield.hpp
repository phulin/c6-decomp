#pragma once

#include "GameEffects/Effects/World.hpp"

namespace GameEffects::Effects {

class AdjustPlayerBanUnitProductionYield : public GameEffects::Effects::PlayerEffect {
public:
    explicit AdjustPlayerBanUnitProductionYield(Simulation::Modifiers::WorldBindings&);
    ~AdjustPlayerBanUnitProductionYield() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo&);
    using GameEffects::Effects::PlayerEffect::Apply;
    using GameEffects::Effects::PlayerEffect::Remove;
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    bool Apply(const Player&) override;
    bool Remove(const Player&) override;
    bool SupportsRemove() const override;
private:
    GameCore::YieldTypes m_eProductionYield;
};

} // namespace GameEffects::Effects
