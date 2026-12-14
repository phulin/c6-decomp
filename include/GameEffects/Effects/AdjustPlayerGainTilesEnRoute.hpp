#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/World.hpp"

namespace GameEffects::Effects {

class AdjustPlayerGainTilesEnRoute : public Simulation::Modifiers::PlayerEffectAdapter {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    explicit AdjustPlayerGainTilesEnRoute(Simulation::Modifiers::WorldBindings& bindings);
    ~AdjustPlayerGainTilesEnRoute() override;
    using Simulation::Modifiers::PlayerEffectAdapter::Apply;
    using Simulation::Modifiers::PlayerEffectAdapter::Remove;
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    bool Apply(const Player& object) override;
    bool Remove(const Player& object) override;
private:
    int i_GainTileRadius;  // 0x8
};

} // namespace GameEffects::Effects
