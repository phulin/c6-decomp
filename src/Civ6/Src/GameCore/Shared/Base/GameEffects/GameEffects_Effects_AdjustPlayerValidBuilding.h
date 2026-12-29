#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustPlayerValidBuilding final : public GameEffects::Effects::PlayerEffect {
    GameCore::BuildingTypes m_Building;
    GameCore::BuildingTypes m_BuildingToReplace;
public:
    // XP2 declaration 0x2352040
    static const char * GetTypeName();
    // XP2 declaration 0x2352050
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2352060
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2352110
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x2352130
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
