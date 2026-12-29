#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_UnitEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameEffects::Effects {

class GrantPromotion final : public GameEffects::Effects::UnitEffect {
    ::Types::Vector<GameCore::UnitPromotionTypes, ::Types::LinearAlloc::Default<1, 0> > m_Promotions;
public:
    // XP2 declaration 0x236c770
    static const char * GetTypeName();
    // XP2 declaration 0x236c780
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236c7c0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x236c890
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x236c900
    virtual bool Remove(GameEffects::UnitReference object);
    // XP2 declaration 0x236c910
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
