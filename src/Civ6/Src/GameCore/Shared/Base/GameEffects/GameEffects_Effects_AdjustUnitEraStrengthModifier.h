#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_UnitEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustUnitEraStrengthModifier final : public GameEffects::Effects::UnitEffect {
    int m_Amount;
public:
    // XP2 declaration 0x2357110
    static const char * GetTypeName();
    // XP2 declaration 0x2357120
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2357130
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23571b0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23571e0
    virtual bool Remove(GameEffects::UnitReference object);
    // XP2 declaration 0x2357210
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
