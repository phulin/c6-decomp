#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameEffects::Effects {

class DiplomacyBaseEffect : public GameEffects::IModifierEffect {
protected:
    int m_ScoreVisibility;
    int m_ReasonVisibility;
    int m_ReductionValue;
    int m_ReductionTurns;
private:
    GameEffects::Instance * m_pGameEffects;
    uint m_modifierId;
    GameEffects::PlayerReference m_playerOwner;
    int m_InitialValue;
    int m_MaxValue;
    int m_IncrementValue;
    int m_IncrementTurns;
    bool m_AccumulationValueSet;
    int m_AccumulationValue;
    bool m_accumulates;
    bool m_updateWhileDead;
public:
    // XP2 declaration 0x2365e90
    DiplomacyBaseEffect();
    DiplomacyBaseEffect(const GameEffects::Effects::DiplomacyBaseEffect &);
    DiplomacyBaseEffect(GameEffects::Effects::DiplomacyBaseEffect &&);
    GameEffects::Effects::DiplomacyBaseEffect & operator=(const GameEffects::Effects::DiplomacyBaseEffect &);
    GameEffects::Effects::DiplomacyBaseEffect & operator=(GameEffects::Effects::DiplomacyBaseEffect &&);
    // XP2 declaration 0x2434050
    // XP2 declaration 0x2434060
    virtual ~DiplomacyBaseEffect() = default;
    // XP2 declaration 0x2365ee0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters) final;
    // XP2 declaration 0x2366290
    virtual void BeforeUpdate(int modifierId);
    // XP2 declaration 0x23662a0
    virtual void AfterUpdate(int modifierId);
    // XP2 declaration 0x23662b0
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x2366390
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2366320
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x2366540
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x2366580
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x2366700
    virtual bool GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    // XP2 declaration 0x23667e0
    virtual bool GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::string & value) const;
protected:
    // XP2 declaration 0x23667f0
    GameEffects::Instance & GetGameEffects();
    // XP2 declaration 0x235f5b0
    void SetModifierValue(int value);
    // XP2 declaration 0x2366500
    void AccumulateExtraValue(int extraValue, GameCore::PlayerTypes onPlayer);
    // XP2 declaration 0x2423570
    const GameEffects::PlayerReference GetOwner() const;
    // XP2 declaration 0x235f7d0
    int GetCurrentValue(GameCore::PlayerTypes other) const;
    // XP2 declaration 0x24239d0
    int GetMaxValue() const;
    uint GetModifierId() const;
    void SetAccumulates(bool);
    // XP2 declaration 0x24236f0
    void SetMaxValue(int max);
    // XP2 declaration 0x2423700
    void SetInitialValue(int val);
    // XP2 declaration 0x2423720
    void SetIncrementTurns(int turns);
    // XP2 declaration 0x2423710
    void SetIncrementValue(int val);
    // XP2 declaration 0x2366280
    virtual bool DiplomacyBaseEffect_Initialize(const GameEffects::EffectParameters & parameters);
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes) const = 0;
};

} // namespace GameEffects::Effects

#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameEffects::Effects {
inline DiplomacyBaseEffect::DiplomacyBaseEffect()
    : m_ScoreVisibility(0), m_ReasonVisibility(1), m_ReductionValue(0), m_ReductionTurns(0),
      m_pGameEffects(nullptr), m_modifierId(0), m_playerOwner(nullptr), m_InitialValue(0),
      m_MaxValue(0), m_IncrementValue(0), m_IncrementTurns(0), m_AccumulationValueSet(false),
      m_AccumulationValue(0), m_accumulates(false), m_updateWhileDead(true) {}
}
namespace GameEffects::Effects {
}
namespace GameEffects::Effects {
inline void DiplomacyBaseEffect::SetModifierValue(int value) {
    m_AccumulationValueSet = true;
    m_AccumulationValue = value;
}
}
namespace GameEffects::Effects {
inline const GameEffects::PlayerReference DiplomacyBaseEffect::GetOwner() const {
    return m_playerOwner;
}
}
namespace GameEffects::Effects {
inline int DiplomacyBaseEffect::GetCurrentValue(GameCore::PlayerTypes other) const {
    return m_playerOwner->GetDiplomacy().GetBlackboard().GetDiplomaticModifierFrom(
        other, GameCore::DiplomaticVisibilityTypes(-1), m_modifierId).AsInt();
}
}
namespace GameEffects::Effects {
inline int DiplomacyBaseEffect::GetMaxValue() const {
    return m_MaxValue;
}
}
namespace GameEffects::Effects {
inline void DiplomacyBaseEffect::SetMaxValue(int max) {
    m_MaxValue = max;
}
}
namespace GameEffects::Effects {
inline void DiplomacyBaseEffect::SetInitialValue(int val) {
    m_InitialValue = val;
}
}
namespace GameEffects::Effects {
inline void DiplomacyBaseEffect::SetIncrementTurns(int turns) {
    m_IncrementTurns = turns;
}
}
namespace GameEffects::Effects {
inline void DiplomacyBaseEffect::SetIncrementValue(int val) {
    m_IncrementValue = val;
}
}
