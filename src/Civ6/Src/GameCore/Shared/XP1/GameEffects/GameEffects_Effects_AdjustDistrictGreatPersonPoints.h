#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_DistrictEffect.h"

namespace GameEffects::Effects {

class AdjustDistrictGreatPersonPoints final : public GameEffects::Effects::DistrictEffect {
    GameCore::FixedPoint m_Amount;
    bool m_Type;
    GameCore::GreatPersonClassTypes m_GreatPersonClassType;
public:
    // XP2 declaration 0x23a4a10
    static const char * GetTypeName();
    // XP2 declaration 0x23a4a20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a4a30
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a4b20
    virtual bool Apply(GameEffects::DistrictReference object);
    // XP2 declaration 0x23a4ba0
    virtual bool Remove(GameEffects::DistrictReference object);
};

} // namespace GameEffects::Effects
