#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_Agenda_TrieuDefender.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/DiplomacyAgendaTrieuDefender.cpp.h"

// Linux XP2 RVA 0x23650e0
bool GameEffects::Effects::DiplomacyAgendaTrieuDefender::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2364e40
const char * DiplomacyAgendaTrieuDefender::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_TRIEU_DEFENDER"; }

// Linux XP2 RVA 0x2364e50
void DiplomacyAgendaTrieuDefender::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2364fd0
const char * DiplomacyAgendaTrieuDefender::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    const int value = int(other) == -1 ? 0 : GetCurrentValue(other);
    return value >= 0 ? "LOC_TOOLTIP_SAMPLE_DIPLOMACY_TRIEU_DEFENDER_POSITIVE"
                      : "LOC_TOOLTIP_SAMPLE_DIPLOMACY_TRIEU_DEFENDER_NEGATIVE";
}

// Linux XP2 RVA 0x23650d0
bool DiplomacyAgendaTrieuDefender::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    DiplomacySimpleEffect::Remove(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x2364e60
bool DiplomacyAgendaTrieuDefender::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_maxBonus = args.GetNumericValue("MaxBonus", 8).AsInt();
    m_maxPenalty = args.GetNumericValue("MaxPenalty", 12).AsInt();
    m_incrementPeace = args.GetNumericValue("IncrementPeace", 10).AsInt();
    m_incrementWar = args.GetNumericValue("IncrementWar", 5).AsInt();
    return true;
}

// Linux XP2 RVA 0x2365010
bool DiplomacyAgendaTrieuDefender::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    const auto other = object->GetID();
    const bool war = GetOwner()->GetDiplomacy().IsAtWarWith(other);
    if (war) {
        SetMaxValue(-m_maxPenalty);
        SetInitialValue(-1);
        SetIncrementValue(-1);
        SetIncrementTurns(m_incrementWar);
    } else {
        SetMaxValue(m_maxBonus);
        SetInitialValue(1);
        SetIncrementValue(1);
        SetIncrementTurns(m_incrementPeace);
    }
    return DiplomacySimpleEffect::Apply(object, modifierId);
}

// Linux XP2 RVA 0x23650f0
void DiplomacyAgendaTrieuDefender::PushTextArguments(LocalizedString& str, int modifierId, ModifierObjectReference subject) const {
    DiplomacySimpleEffect::PushTextArguments(str, modifierId, subject);
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaTrieuDefender>> autoregDiplomacyAgendaTrieuDefender;
}
