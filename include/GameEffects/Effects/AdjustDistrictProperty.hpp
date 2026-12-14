#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/World.hpp"

namespace GameEffects::Effects {

class AdjustDistrictProperty : public GameEffects::Effects::DistrictEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    explicit AdjustDistrictProperty(Simulation::Modifiers::WorldBindings& bindings);
    ~AdjustDistrictProperty() override;
    using GameEffects::Effects::DistrictEffect::Apply;
    using GameEffects::Effects::DistrictEffect::Remove;
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    bool Apply(Simulation::DistrictWork& district) override;
    bool Remove(Simulation::DistrictWork& district) override;
private:
    Simulation::Modifiers::WorldBindings& data_;
    uint32_t m_Key;  // 0x8
    int32_t m_Amount;  // 0xc
};

} // namespace GameEffects::Effects
