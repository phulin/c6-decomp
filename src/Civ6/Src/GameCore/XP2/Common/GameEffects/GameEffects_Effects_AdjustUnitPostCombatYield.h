#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Effects {

class AdjustUnitPostCombatYield final : public GameEffects::IModifierEffect {
    GameEffects::ModifierObjectReference m_Owner;
    GameCore::YieldTypes m_eYield;
    int m_iPercentDefeatedStrength;
    bool m_bOnlyWhenDefeatedEarlierEraUnit;
    bool m_bReligiousCombat;
public:
    // XP2 declaration 0x2614e40
    AdjustUnitPostCombatYield() = default;
    AdjustUnitPostCombatYield(const GameEffects::Effects::AdjustUnitPostCombatYield &);
    AdjustUnitPostCombatYield(GameEffects::Effects::AdjustUnitPostCombatYield &&);
    GameEffects::Effects::AdjustUnitPostCombatYield & operator=(const GameEffects::Effects::AdjustUnitPostCombatYield &);
    GameEffects::Effects::AdjustUnitPostCombatYield & operator=(GameEffects::Effects::AdjustUnitPostCombatYield &&);
    // XP2 declaration 0x2438660
    // XP2 declaration 0x2438680
    virtual ~AdjustUnitPostCombatYield() = default;
    // XP2 declaration 0x23d83e0
    static const char * GetTypeName();
    // XP2 declaration 0x23d83f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d8400
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d85e0
    virtual void AttachModifier(int modifierId);
    // XP2 declaration 0x23d85f0
    virtual void DetachModifier(int modifierId);
    // XP2 declaration 0x23d8610
    virtual void BeforeUpdate(int modifierId);
    // XP2 declaration 0x23d8620
    virtual void AfterUpdate(int modifierId);
    // XP2 declaration 0x23d8560
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x23d8600
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x2438650
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x23d8630
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x23d8640
    virtual bool GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    // XP2 declaration 0x23d8650
    virtual bool GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::string & value) const;
};

} // namespace GameEffects::Effects
