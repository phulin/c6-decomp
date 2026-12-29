#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdoptAllyFoundedReligions final : public GameEffects::Effects::PlayerEffect {
    bool m_bAdopt;
public:
    // XP2 declaration 0x235ced0
    static const char * GetTypeName();
    // XP2 declaration 0x235cee0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235cef0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x235cf50
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x235cf70
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
