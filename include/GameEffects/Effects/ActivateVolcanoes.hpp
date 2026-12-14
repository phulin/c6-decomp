#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/World.hpp"

namespace GameEffects::Effects {

class ActivateVolcanoes : public GameEffects::Effects::GameEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    bool Apply(Game&) override;
    bool Remove(Game&) override;
    virtual ~ActivateVolcanoes();
    explicit ActivateVolcanoes(Simulation::Modifiers::WorldBindings&);
    using GameEffects::Effects::GameEffect::Apply;
    using GameEffects::Effects::GameEffect::Remove;
private:
    int m_Percentage;  // 0x8
};

} // namespace GameEffects::Effects
