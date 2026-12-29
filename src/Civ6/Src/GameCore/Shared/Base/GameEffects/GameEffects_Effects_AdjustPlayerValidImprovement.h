#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameEffects::Effects {

class AdjustPlayerValidImprovement final : public GameEffects::Effects::PlayerEffect {
    ::Types::Vector<GameCore::ImprovementTypes, ::Types::LinearAlloc::Default<1, 0> > m_Improvements;
public:
    // XP2 declaration 0x2352150
    static const char * GetTypeName();
    // XP2 declaration 0x2352160
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2352170
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2352240
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23522a0
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
