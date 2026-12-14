#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/World.hpp"

namespace GameEffects::Effects {

class AdjustNeutralizeIndefinitely final : public Simulation::Modifiers::PlayerEffectAdapter {
public:
    explicit AdjustNeutralizeIndefinitely(Simulation::Modifiers::WorldBindings& data);
    ~AdjustNeutralizeIndefinitely() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo& info);
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    bool Apply(const Player&) override;
    bool Remove(const Player&) override;
private:
    bool m_bNeutralizedIndefinitely = false;
};

} // namespace GameEffects::Effects
