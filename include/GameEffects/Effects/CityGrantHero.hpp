#pragma once

#include "xp2/types.hpp"
#include "c6/modifiers/world_effects.hpp"

namespace GameEffects::Effects {

class CityGrantHero : public GameEffects::Effects::CityEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    explicit CityGrantHero(c6::modifiers::WorldBindings& bindings);
    ~CityGrantHero() override;
    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const c6::modifiers::Definition&) override;
    bool Apply(c6::found_city::Record& city) override;
    bool Remove(c6::found_city::Record& city) override;
    bool SupportsRemove() const override;
private:
    c6::modifiers::WorldBindings& data_;
    GameCore::HeroClassTypes m_HeroClassType;  // 0x8
    GameCore::BuildingTypes m_LocationBuildingType;  // 0xc
};

} // namespace GameEffects::Effects
