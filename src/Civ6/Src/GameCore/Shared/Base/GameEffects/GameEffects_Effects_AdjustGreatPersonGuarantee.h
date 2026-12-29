#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustGreatPersonGuarantee final : public GameEffects::Effects::PlayerEffect {
    GameCore::GreatPersonClassTypes m_GreatPersonClass;
    GameCore::EraTypes m_Era;
public:
    // XP2 declaration 0x234cf70
    static const char * GetTypeName();
    // XP2 declaration 0x234cf80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234cf90
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x234d040
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x234d080
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x234d090
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
