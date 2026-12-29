#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerEffect.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AddFavor final : public GameEffects::Effects::PlayerEffect {
    int m_iAmount;
    GameEffects::ModifierObjectReference m_Owner;
public:
    // XP2 declaration 0x23cc7e0
    static const char * GetTypeName();
    // XP2 declaration 0x23cc7f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23cc800
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23cc8d0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23cc970
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x23cc980
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
