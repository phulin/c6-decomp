#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_UnitEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustUnitValidTerrain final : public GameEffects::Effects::UnitEffect {
    GameCore::TerrainTypes m_Terrain;
    bool m_Valid;
public:
    // XP2 declaration 0x23a9cd0
    static const char * GetTypeName();
    // XP2 declaration 0x23a9ce0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a9d70
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a9e10
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23a9e30
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
