#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_BeliefEffect.h"

namespace GameEffects::Effects {

class AddReligiousUnit final : public GameEffects::Effects::BeliefEffect {
    GameCore::UnitTypes m_Unit;
public:
    // XP2 declaration 0x23445f0
    static const char * GetTypeName();
    // XP2 declaration 0x2344600
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2344610
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2344680
    virtual bool Apply(GameEffects::BeliefReference object);
    // XP2 declaration 0x23446d0
    virtual bool Remove(GameEffects::BeliefReference object);
    // XP2 declaration 0x23446e0
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
