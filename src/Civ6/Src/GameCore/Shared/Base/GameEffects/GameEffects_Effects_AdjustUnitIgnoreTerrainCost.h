#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects::Effects {

enum IgnoreTypes { ALL = -1, FOREST = -2, HILLS = -3, };

} // namespace GameEffects::Effects

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_UnitEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustUnitIgnoreTerrainCost final : public GameEffects::Effects::UnitEffect {
    bool m_Ignore;
    int m_Type;
    bool m_IsTerrain;
    bool m_IsFeature;
public:
    // XP2 declaration 0x2358c00
    static const char * GetTypeName();
    // XP2 declaration 0x2358c10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2358c20
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2358f10
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23590d0
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
