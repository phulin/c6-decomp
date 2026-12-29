#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustUnitNoBarbXPLimit final : public GameEffects::Effects::UnitEffect {
    bool m_bNoLimit;
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    bool Initialize(const GameEffects::EffectParameters & parameters) override;
    bool Apply(GameEffects::UnitReference object) override;
    bool Remove(GameEffects::UnitReference object) override;
};

} // namespace GameEffects::Effects
