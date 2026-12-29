#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class Instance; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_UnitEffect.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class UnitTransferCityAsGiftAndApplyModifier final : public GameEffects::Effects::UnitEffect {
    GameEffects::Instance * m_pGameEffects;
    GameEffects::ModifierId m_ModifierId;
public:
    // XP2 declaration 0x2372120
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2372100
    static const char * GetTypeName();
    // XP2 declaration 0x2372110
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2372220
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23723b0
    virtual bool Remove(GameEffects::UnitReference object);
    // XP2 declaration 0x23723c0
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
