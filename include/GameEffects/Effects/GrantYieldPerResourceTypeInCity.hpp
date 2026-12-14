#pragma once

#include "xp2/types.hpp"
#include "c6/modifiers/world_effects.hpp"

namespace GameEffects::Effects {

class GrantYieldPerResourceTypeInCity final : public c6::modifiers::CityEffect {
public:
    explicit GrantYieldPerResourceTypeInCity(c6::modifiers::WorldBindings& data);
    ~GrantYieldPerResourceTypeInCity() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo& info);
    bool Initialize(const c6::modifiers::Definition&) override;
    bool Apply(c6::found_city::Record&) override;
    bool Remove(c6::found_city::Record&) override;
    bool SupportsRemove() const override;
private:
    c6::modifiers::WorldBindings& data_;
    int m_Resource = -1, m_Yield = -1, m_Amount = 0;
    bool m_Improved = false;
};

} // namespace GameEffects::Effects
