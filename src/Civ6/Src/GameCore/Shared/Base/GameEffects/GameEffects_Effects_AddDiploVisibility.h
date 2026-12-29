#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AddDiploVisibility final : public GameEffects::Effects::PlayerEffect {
    int m_iAmount;
    GameCore::DiplomaticVisibilitySources m_eSource;
    GameCore::DiplomaticSourceTypes m_eSourceType;
public:
    // XP2 declaration 0x2343bc0
    static const char * GetTypeName();
    // XP2 declaration 0x2343bd0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2343be0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2343d10
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x2343d50
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x2343d60
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
