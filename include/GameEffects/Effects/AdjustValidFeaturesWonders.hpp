#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/World.hpp"

namespace GameEffects::Effects {

class AdjustValidFeaturesWonders : public Simulation::Modifiers::CityEffectAdapter {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    explicit AdjustValidFeaturesWonders(Simulation::Modifiers::WorldBindings& bindings);
    ~AdjustValidFeaturesWonders() override;
    using Simulation::Modifiers::CityEffectAdapter::Apply;
    using Simulation::Modifiers::CityEffectAdapter::Remove;
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    bool Apply(GameCore::City::Instance& city) override;
    bool Remove(GameCore::City::Instance& city) override;
private:
    Simulation::Modifiers::WorldBindings& data_;
    GameCore::FeatureTypes m_Feature;  // 0x8
};

} // namespace GameEffects::Effects
