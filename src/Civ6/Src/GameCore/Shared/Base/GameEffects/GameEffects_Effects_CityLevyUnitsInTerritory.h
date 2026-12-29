#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_CityEffect.h"

namespace GameEffects::Effects {

class CityLevyUnitsInTerritory final : public GameEffects::Effects::CityEffect {
    GameCore::UnitTypes m_eUnitType;
    int m_iTurnDuration;
public:
    // XP2 declaration 0x235eec0
    static const char * GetTypeName();
    // XP2 declaration 0x235eed0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235eee0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x235efa0
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x235f280
    virtual bool Remove(GameEffects::CityReference object);
    // XP2 declaration 0x235f290
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
