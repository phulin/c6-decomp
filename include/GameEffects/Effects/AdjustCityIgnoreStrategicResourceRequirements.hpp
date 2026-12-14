#pragma once

#include "xp2/types.hpp"
#include "c6/modifiers/attachment_effects.hpp"

namespace GameEffects::Effects {

class AdjustCityIgnoreStrategicResourceRequirements : public GameEffects::Effects::CityEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    AdjustCityIgnoreStrategicResourceRequirements();
    ~AdjustCityIgnoreStrategicResourceRequirements() override;
    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const c6::modifiers::Definition&) override;
    bool Apply(c6::found_city::Record&) override;
    bool Remove(c6::found_city::Record&) override;
private:
    bool m_Ignore;  // 0x8
};

} // namespace GameEffects::Effects
