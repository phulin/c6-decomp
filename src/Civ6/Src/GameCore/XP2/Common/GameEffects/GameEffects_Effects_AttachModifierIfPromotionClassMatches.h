#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class Instance; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_UnitEffect.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AttachModifierIfPromotionClassMatches final : public GameEffects::Effects::UnitEffect {
    GameEffects::Instance * m_pGameEffects;
    GameCore::UnitPromotionClassTypes m_UnitPromotionClassType;
    GameEffects::ModifierId m_ModifierId;
public:
    // XP2 declaration 0x23d8c00
    static const char * GetTypeName();
    // XP2 declaration 0x23d8c10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d8c90
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d8dc0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23d8e90
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
