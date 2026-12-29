#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_CityEffect.h"

namespace GameEffects::Effects {

class AdjustExtraGreatWorkSlots final : public GameEffects::Effects::CityEffect {
    GameCore::BuildingTypes m_eBuilding;
    GameCore::GreatWorkSlotTypes m_eSlotType;
    int m_iAmount;
public:
    // XP2 declaration 0x234b6c0
    static const char * GetTypeName();
    // XP2 declaration 0x234b6d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234b6e0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x234b820
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x234b870
    virtual bool Remove(GameEffects::CityReference object);
    // XP2 declaration 0x234b880
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
