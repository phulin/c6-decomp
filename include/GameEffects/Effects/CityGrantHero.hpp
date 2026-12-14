#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/World.hpp"

namespace GameEffects::Effects {

class CityGrantHero : public Simulation::Modifiers::CityEffectAdapter {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    explicit CityGrantHero(Simulation::Modifiers::WorldBindings& bindings);
    ~CityGrantHero() override;
    using Simulation::Modifiers::CityEffectAdapter::Apply;
    using Simulation::Modifiers::CityEffectAdapter::Remove;
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    bool Apply(GameCore::City::Instance& city) override;
    bool Remove(GameCore::City::Instance& city) override;
    bool SupportsRemove() const override;
private:
    Simulation::Modifiers::WorldBindings& data_;
    GameCore::HeroClassTypes m_HeroClassType;  // 0x8
    GameCore::BuildingTypes m_LocationBuildingType;  // 0xc
};

} // namespace GameEffects::Effects
