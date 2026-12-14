#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/World.hpp"

namespace GameEffects::Effects {

class AdjustCityProperty : public Simulation::Modifiers::CityEffectAdapter {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    explicit AdjustCityProperty(Simulation::Modifiers::WorldBindings& bindings);
    ~AdjustCityProperty() override;
    using Simulation::Modifiers::CityEffectAdapter::Apply;
    using Simulation::Modifiers::CityEffectAdapter::Remove;
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    bool Apply(GameCore::City::Instance& city) override;
    bool Remove(GameCore::City::Instance& city) override;
private:
    Simulation::Modifiers::WorldBindings& data_;
    uint32_t m_Key;  // 0x8
    int32_t m_Amount;  // 0xc
};

} // namespace GameEffects::Effects
