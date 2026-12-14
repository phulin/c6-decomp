#pragma once

#include "xp2/types.hpp"
#include "c6/modifiers/world_effects.hpp"

namespace GameEffects::Effects {

class AdjustActiveBuildingProduction : public GameEffects::Effects::CityEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    explicit AdjustActiveBuildingProduction(c6::modifiers::WorldBindings& bindings);
    ~AdjustActiveBuildingProduction() override;
    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const c6::modifiers::Definition&) override;
    bool Apply(c6::found_city::Record& city) override;
    bool Remove(c6::found_city::Record& city) override;
private:
    c6::modifiers::WorldBindings& data_;
    GameCore::BuildingTypes m_Building;  // 0x8
    int m_ProductionModifier;  // 0xc
};

} // namespace GameEffects::Effects
