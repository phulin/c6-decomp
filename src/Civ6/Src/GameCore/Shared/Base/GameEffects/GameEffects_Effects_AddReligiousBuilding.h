#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_BeliefEffect.h"

namespace GameEffects::Effects {

class AddReligiousBuilding final : public GameEffects::Effects::BeliefEffect {
    GameCore::BuildingTypes m_Building;
public:
    // XP2 declaration 0x2344390
    static const char * GetTypeName();
    // XP2 declaration 0x23443a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23443b0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2344420
    virtual bool Apply(GameEffects::BeliefReference object);
    // XP2 declaration 0x2344470
    virtual bool Remove(GameEffects::BeliefReference object);
    // XP2 declaration 0x2344480
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
