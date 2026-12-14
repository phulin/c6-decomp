#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/World.hpp"

namespace GameEffects::Effects {

class GrantYieldPerResourceTypeInCity final : public Simulation::Modifiers::CityEffectAdapter {
public:
    explicit GrantYieldPerResourceTypeInCity(Simulation::Modifiers::WorldBindings& data);
    ~GrantYieldPerResourceTypeInCity() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo& info);
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    bool Apply(GameCore::City::Instance&) override;
    bool Remove(GameCore::City::Instance&) override;
    bool SupportsRemove() const override;
private:
    Simulation::Modifiers::WorldBindings& data_;
    int m_Resource = -1, m_Yield = -1, m_Amount = 0;
    bool m_Improved = false;
};

} // namespace GameEffects::Effects
