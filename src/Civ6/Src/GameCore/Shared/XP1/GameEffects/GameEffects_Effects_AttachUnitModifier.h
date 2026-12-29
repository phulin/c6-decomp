#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class Instance; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Effects_BaseEffect.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Effects {

class AttachUnitModifier final : public GameEffects::Effects::BaseEffect {
    GameEffects::Instance * m_pGameEffects;
    GameEffects::ModifierObjectReference m_Owner;
    GameEffects::ModifierId m_ModifierId;
public:
    // XP2 declaration 0x259b510
    AttachUnitModifier() = default;
    AttachUnitModifier(const GameEffects::Effects::AttachUnitModifier &);
    AttachUnitModifier(GameEffects::Effects::AttachUnitModifier &&);
    GameEffects::Effects::AttachUnitModifier & operator=(const GameEffects::Effects::AttachUnitModifier &);
    GameEffects::Effects::AttachUnitModifier & operator=(GameEffects::Effects::AttachUnitModifier &&);
    // XP2 declaration 0x2436a20
    // XP2 declaration 0x2436a50
    virtual ~AttachUnitModifier() = default;
    // XP2 declaration 0x23ab6f0
    static const char * GetTypeName();
    // XP2 declaration 0x23ab700
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23ab750
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23ab8a0
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x23aba50
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);
};

} // namespace GameEffects::Effects
