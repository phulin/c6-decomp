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

class AdjustUnitCombatUnitCapture final : public GameEffects::Effects::BaseEffect {
    GameEffects::Instance * m_pGameEffects;
    GameEffects::ModifierId m_ModifierId;
    GameEffects::ModifierObjectReference m_Owner;
    bool m_bCanCapture;
    GameCore::UnitTypes m_eCapturedUnitType;
public:
    // XP2 declaration 0x2593db0
    AdjustUnitCombatUnitCapture() = default;
    AdjustUnitCombatUnitCapture(const GameEffects::Effects::AdjustUnitCombatUnitCapture &);
    AdjustUnitCombatUnitCapture(GameEffects::Effects::AdjustUnitCombatUnitCapture &&);
    GameEffects::Effects::AdjustUnitCombatUnitCapture & operator=(const GameEffects::Effects::AdjustUnitCombatUnitCapture &);
    GameEffects::Effects::AdjustUnitCombatUnitCapture & operator=(GameEffects::Effects::AdjustUnitCombatUnitCapture &&);
    // XP2 declaration 0x24364b0
    // XP2 declaration 0x24364e0
    virtual ~AdjustUnitCombatUnitCapture() = default;
    // XP2 declaration 0x23a9010
    static const char * GetTypeName();
    // XP2 declaration 0x23a9020
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a9030
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a9140
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x23a91a0
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);
};

} // namespace GameEffects::Effects
