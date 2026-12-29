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

class AdjustDiplomaticActionPreference final : public GameEffects::Effects::PlayerEffect {
    bool m_favored;
    ::Types::Vector<GameCore::AI::DiplomaticActions, ::Types::LinearAlloc::Default<1, 0> > m_actions;
    GameEffects::PlayerReference m_owner;
public:
    // XP2 declaration 0x2349e90
    static const char * GetTypeName();
    // XP2 declaration 0x2349ea0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2349eb0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2349fc0
    virtual bool Apply(GameEffects::PlayerReference player);
    // XP2 declaration 0x234a050
    virtual bool Remove(GameEffects::PlayerReference player);
};

} // namespace GameEffects::Effects
