#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_CityEffect.h"

namespace GameEffects::Effects {

class AdjustUnitTagEraProduction final : public GameEffects::Effects::CityEffect {
    std::string m_ClassTag;
    GameCore::EraTypes m_EraType;
    int m_Amount;
public:
    // XP2 declaration 0x235b940
    static const char * GetTypeName();
    // XP2 declaration 0x235b950
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235b960
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x235bad0
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x235bbf0
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
