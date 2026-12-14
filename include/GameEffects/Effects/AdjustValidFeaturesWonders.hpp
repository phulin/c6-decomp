#pragma once

#include "xp2/types.hpp"
#include "c6/modifiers/world_effects.hpp"

namespace GameEffects::Effects {

class AdjustValidFeaturesWonders : public GameEffects::Effects::CityEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    explicit AdjustValidFeaturesWonders(c6::modifiers::WorldBindings& bindings);
    ~AdjustValidFeaturesWonders() override;
    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const c6::modifiers::Definition&) override;
    bool Apply(c6::found_city::Record& city) override;
    bool Remove(c6::found_city::Record& city) override;
private:
    c6::modifiers::WorldBindings& data_;
    GameCore::FeatureTypes m_Feature;  // 0x8
};

} // namespace GameEffects::Effects
