#pragma once

#include "xp2/types.hpp"
#include "c6/modifiers/world_effects.hpp"

namespace GameEffects::Effects {

class PlayerDiscoverHero : public GameEffects::Effects::PlayerEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    explicit PlayerDiscoverHero(c6::modifiers::WorldBindings& bindings);
    ~PlayerDiscoverHero() override;
    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const c6::modifiers::Definition&) override;
    bool Apply(const Player& object) override;
    bool Remove(const Player& object) override;
    bool SupportsRemove() const override;
private:
    GameCore::HeroClassTypes m_eHeroClassType;  // 0x8
    bool m_bRandomHero;  // 0xc
};

} // namespace GameEffects::Effects
