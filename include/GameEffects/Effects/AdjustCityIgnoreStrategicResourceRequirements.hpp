#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/Attachment.hpp"

namespace GameEffects::Effects {

class AdjustCityIgnoreStrategicResourceRequirements : public Simulation::Modifiers::CityEffectAdapter {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    AdjustCityIgnoreStrategicResourceRequirements();
    ~AdjustCityIgnoreStrategicResourceRequirements() override;
    using Simulation::Modifiers::CityEffectAdapter::Apply;
    using Simulation::Modifiers::CityEffectAdapter::Remove;
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    bool Apply(GameCore::City::Instance&) override;
    bool Remove(GameCore::City::Instance&) override;
private:
    bool m_Ignore;  // 0x8
};

} // namespace GameEffects::Effects
