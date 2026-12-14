#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/World.hpp"

namespace GameEffects::Effects {

class CityRemoveOtherReligions : public GameEffects::Effects::CityEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    explicit CityRemoveOtherReligions(Simulation::Modifiers::WorldBindings& bindings);
    ~CityRemoveOtherReligions() override;
    using GameEffects::Effects::CityEffect::Apply;
    using GameEffects::Effects::CityEffect::Remove;
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    bool Apply(GameCore::City::Instance& city) override;
    bool Remove(GameCore::City::Instance& city) override;
private:
    Simulation::Modifiers::WorldBindings& data_;
    int m_Amount;  // 0x8
};

} // namespace GameEffects::Effects
