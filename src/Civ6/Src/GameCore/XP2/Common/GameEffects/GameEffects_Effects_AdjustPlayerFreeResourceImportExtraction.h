#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustPlayerFreeResourceImportExtraction final : public GameEffects::Effects::PlayerEffect {
    GameCore::ResourceTypes m_ResourceType;
    int m_Amount;
public:
    // XP2 declaration 0x23d3a30
    static const char * GetTypeName();
    // XP2 declaration 0x23d3a40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d3a50
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d3b10
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d3b30
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
