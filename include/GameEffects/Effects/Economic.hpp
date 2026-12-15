#pragma once

#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2433bc0
struct CityGrantRandomResourceProduct : CityEffect {
    CityGrantRandomResourceProduct();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;
    bool SupportsRemove() const override;

private:
    GameCore::ResourceTypes m_eResourceType;
};

} // namespace GameEffects::Effects
