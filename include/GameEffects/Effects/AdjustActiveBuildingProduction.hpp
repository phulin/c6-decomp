#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/World.hpp"

namespace GameEffects::Effects {

class AdjustActiveBuildingProduction : public Simulation::Modifiers::CityEffectAdapter {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    explicit AdjustActiveBuildingProduction(Simulation::Modifiers::WorldBindings& bindings);
    ~AdjustActiveBuildingProduction() override;
    using Simulation::Modifiers::CityEffectAdapter::Apply;
    using Simulation::Modifiers::CityEffectAdapter::Remove;
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    bool Apply(GameCore::City::Instance& city) override;
    bool Remove(GameCore::City::Instance& city) override;
private:
    Simulation::Modifiers::WorldBindings& data_;
    GameCore::BuildingTypes m_Building;  // 0x8
    int m_ProductionModifier;  // 0xc
};

} // namespace GameEffects::Effects
