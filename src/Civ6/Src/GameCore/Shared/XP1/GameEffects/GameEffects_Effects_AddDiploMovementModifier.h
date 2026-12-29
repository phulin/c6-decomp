#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AddDiploMovementModifier final : public GameEffects::Effects::PlayerEffect {
    GameCore::DiplomaticYieldSources m_eSource;
    int m_iTurnsActive;
    int m_iExtraMoves;
public:
    // XP2 declaration 0x23a0e50
    static const char * GetTypeName();
    // XP2 declaration 0x23a0e60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a0e70
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a10e0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23a1110
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x23a1120
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
