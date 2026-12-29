#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameEffects::Effects {

class AdjustGovernmentSlots final : public GameEffects::Effects::PlayerEffect {
    GameCore::GovernmentTypes m_GovernmentType;
    ::Types::Vector<GameCore::GovernmentSlotTypes, ::Types::LinearAlloc::Default<1, 0> > m_GovernmentSlotTypes;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > m_Amounts;
public:
    // XP2 declaration 0x23d0a30
    static const char * GetTypeName();
    // XP2 declaration 0x23d0a40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d0a50
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d0bf0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d0cb0
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
