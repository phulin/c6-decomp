#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/GameCore_InternalTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_GameEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

namespace GameEffects::Effects {

class TriggerGameMechanic final : public GameEffects::Effects::GameEffect {
    GameCore::LocalizationString m_MechanicName;
public:
    // XP2 declaration 0x2371a60
    static const char * GetTypeName();
    // XP2 declaration 0x2371a70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2371aa0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2371b50
    virtual bool Apply(GameEffects::GameReference object);
    // XP2 declaration 0x2371bc0
    virtual bool Remove(GameEffects::GameReference object);
    // XP2 declaration 0x2371bd0
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
