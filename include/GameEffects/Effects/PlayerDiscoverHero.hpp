#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/World.hpp"

namespace GameEffects::Effects {

class PlayerDiscoverHero : public GameEffects::Effects::PlayerEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    explicit PlayerDiscoverHero(Simulation::Modifiers::WorldBindings& bindings);
    ~PlayerDiscoverHero() override;
    using GameEffects::Effects::PlayerEffect::Apply;
    using GameEffects::Effects::PlayerEffect::Remove;
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    bool Apply(const Player& object) override;
    bool Remove(const Player& object) override;
    bool SupportsRemove() const override;
private:
    GameCore::HeroClassTypes m_eHeroClassType;  // 0x8
    bool m_bRandomHero;  // 0xc
};

} // namespace GameEffects::Effects
