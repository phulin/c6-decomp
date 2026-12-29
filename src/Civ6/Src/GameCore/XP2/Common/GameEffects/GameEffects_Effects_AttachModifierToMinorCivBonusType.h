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

class AttachModifierToMinorCivBonusType final : public GameEffects::Effects::BaseEffect {
    GameEffects::Instance * m_pGameEffects;
    GameCore::MinorCivBonusTypes m_MinorCivBonusType;
    GameEffects::ModifierId m_ModifierId;
public:
    // XP2 declaration 0x2617400
    AttachModifierToMinorCivBonusType() = default;
    AttachModifierToMinorCivBonusType(const GameEffects::Effects::AttachModifierToMinorCivBonusType &);
    AttachModifierToMinorCivBonusType(GameEffects::Effects::AttachModifierToMinorCivBonusType &&);
    GameEffects::Effects::AttachModifierToMinorCivBonusType & operator=(const GameEffects::Effects::AttachModifierToMinorCivBonusType &);
    GameEffects::Effects::AttachModifierToMinorCivBonusType & operator=(GameEffects::Effects::AttachModifierToMinorCivBonusType &&);
    // XP2 declaration 0x2438790
    // XP2 declaration 0x24387c0
    virtual ~AttachModifierToMinorCivBonusType() = default;
    // XP2 declaration 0x23d8fd0
    static const char * GetTypeName();
    // XP2 declaration 0x23d8fe0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d9060
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d9190
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x23d92a0
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);
};

} // namespace GameEffects::Effects
