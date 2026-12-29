#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class GrantRelic final : public GameEffects::Effects::PlayerEffect {
    int m_Amount;
    GameCore::RelicSource m_eRelicSource;
public:
    // XP2 declaration 0x236cf20
    static const char * GetTypeName();
    // XP2 declaration 0x236cf30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236cf60
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x236d0b0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x236d150
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x236d160
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
