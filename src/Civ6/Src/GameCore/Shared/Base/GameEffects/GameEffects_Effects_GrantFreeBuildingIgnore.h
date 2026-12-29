#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_CityEffect.h"

namespace GameEffects::Effects {

class GrantFreeBuildingIgnore final : public GameEffects::Effects::CityEffect {
    GameCore::BuildingTypes m_Building;
public:
    // XP2 declaration 0x236a2d0
    static const char * GetTypeName();
    // XP2 declaration 0x236a2e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236a2f0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x236a360
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x236a400
    virtual bool Remove(GameEffects::CityReference object);
    // XP2 declaration 0x236a410
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
