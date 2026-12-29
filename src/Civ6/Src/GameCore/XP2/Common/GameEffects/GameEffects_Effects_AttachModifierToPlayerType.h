#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class Instance; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Effects_BaseEffect.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Effects {

class AttachModifierToPlayerType final : public GameEffects::Effects::BaseEffect {
    GameEffects::Instance * m_pGameEffects;
    GameCore::PlayerTypes m_PlayerID;
    GameEffects::ModifierId m_ModifierId;
public:
    // XP2 declaration 0x2617980
    AttachModifierToPlayerType() = default;
    AttachModifierToPlayerType(const GameEffects::Effects::AttachModifierToPlayerType &);
    AttachModifierToPlayerType(GameEffects::Effects::AttachModifierToPlayerType &&);
    GameEffects::Effects::AttachModifierToPlayerType & operator=(const GameEffects::Effects::AttachModifierToPlayerType &);
    GameEffects::Effects::AttachModifierToPlayerType & operator=(GameEffects::Effects::AttachModifierToPlayerType &&);
    // XP2 declaration 0x24387e0
    // XP2 declaration 0x2438810
    virtual ~AttachModifierToPlayerType() = default;
    // XP2 declaration 0x23d9440
    static const char * GetTypeName();
    // XP2 declaration 0x23d9450
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d94d0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d9620
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x23d96d0
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);
};

} // namespace GameEffects::Effects
