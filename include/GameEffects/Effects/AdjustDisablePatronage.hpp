#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/World.hpp"

namespace GameEffects::Effects {

class AdjustDisablePatronage : public Simulation::Modifiers::PlayerEffectAdapter {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    using Simulation::Modifiers::PlayerEffectAdapter::Apply;
    using Simulation::Modifiers::PlayerEffectAdapter::Remove;
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    bool Apply(const Player&) override;
    bool Remove(const Player&) override;
    bool SupportsRemove() const override;
    ~AdjustDisablePatronage() override;
    explicit AdjustDisablePatronage(Simulation::Modifiers::WorldBindings&);
private:
    bool m_bDisable;  // 0x8
    GameCore::YieldTypes m_Yield;  // 0xc
};

} // namespace GameEffects::Effects
