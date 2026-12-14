#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/World.hpp"

namespace GameEffects::Effects {

class AdjustPlayerBanPolicy : public Simulation::Modifiers::PlayerEffectAdapter {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    using Simulation::Modifiers::PlayerEffectAdapter::Apply;
    using Simulation::Modifiers::PlayerEffectAdapter::Remove;
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    bool Apply(const Player&) override;
    bool Remove(const Player&) override;
    bool SupportsRemove() const override;
    ~AdjustPlayerBanPolicy() override;
    explicit AdjustPlayerBanPolicy(Simulation::Modifiers::WorldBindings&);
private:
    GameCore::PolicyTypes m_ePolicy;  // 0x8
};

} // namespace GameEffects::Effects
