#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_CityEffect.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameEffects::Effects {

class AdjustCityYieldChange final : public GameEffects::Effects::CityEffect {
    ::Types::Vector<GameCore::YieldTypes, ::Types::LinearAlloc::Default<1, 0> > m_Yields;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > m_Amounts;
public:
    // XP2 declaration 0x2348db0
    static const char * GetTypeName();
    // XP2 declaration 0x2348dc0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2348dd0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2348f30
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x2348fc0
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
