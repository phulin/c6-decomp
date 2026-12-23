#include "GameEffects/Effects/DiplomacyBaseEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Diplomacy/Statement/Warning.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/DiplomacyBlackboard.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/Effects/DiplomacyConvertCity.hpp"
#include "GameEffects/Effects/DiplomacyCulturalId.hpp"
#include "GameEffects/Effects/DiplomacyTension.hpp"
#include "GameEffects/Instance.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2365e90
DiplomacyBaseEffect::DiplomacyBaseEffect()
    : m_ScoreVisibility(0), m_ReasonVisibility(1), m_ReductionValue(0), m_ReductionTurns(0),
      m_pGameEffects(nullptr), m_modifierId(0), m_playerOwner(nullptr), m_InitialValue(0),
      m_MaxValue(0), m_IncrementValue(0), m_IncrementTurns(0), m_AccumulationValueSet(false),
      m_AccumulationValue(0), m_accumulates(false), m_updateWhileDead(true) {}

// Linux XP2 RVA 0x2434050
// Linux XP2 RVA 0x2434060
DiplomacyBaseEffect::~DiplomacyBaseEffect() = default;

// Linux XP2 RVA 0x2366280
bool DiplomacyBaseEffect::DiplomacyBaseEffect_Initialize(const GameEffects::EffectParameters &) { return true; }

// Linux XP2 RVA 0x2365ee0
bool DiplomacyBaseEffect::Initialize(const GameEffects::EffectParameters & parameters) {
    m_pGameEffects = &parameters.GameEffects;
    if (!parameters.Owner) return false;
    auto * player = parameters.Owner->QueryInterface<GameEffects::IPlayerInterface>();
    if (!player) return false;
    m_playerOwner = player->EditPlayer();

    const GameEffects::ArgumentProcessor args(parameters);
    m_ScoreVisibility = args.GetNumericValue("ScoreVisibility", 0).AsInt();
    m_ReasonVisibility = args.GetNumericValue("ReasonVisibility", 1).AsInt();
    m_InitialValue = args.GetNumericValue("InitialValue", 0).AsInt();
    m_MaxValue = args.GetNumericValue("MaxValue", m_InitialValue).AsInt();
    m_IncrementTurns = args.GetNumericValue("IncrementTurns", 0).AsInt();
    m_IncrementValue = args.GetNumericValue("IncrementValue", 1).AsInt();
    if (int((unsigned(m_MaxValue) - unsigned(m_InitialValue)) * unsigned(m_IncrementValue)) < 0)
        m_IncrementValue = int(0u - unsigned(m_IncrementValue));
    m_ReductionTurns = args.GetNumericValue("ReductionTurns", 0).AsInt();
    m_ReductionValue = args.GetNumericValue("ReductionValue", 1).AsInt();
    if (int(unsigned(m_MaxValue) * unsigned(m_ReductionValue)) > 0)
        m_ReductionValue = int(0u - unsigned(m_ReductionValue));
    m_accumulates = args.GetBooleanValue("Accumulates", false);
    m_updateWhileDead = args.GetBooleanValue("UpdateWhileDead", true);
    return DiplomacyBaseEffect_Initialize(parameters);
}

// Linux XP2 RVA 0x23662b0
bool DiplomacyBaseEffect::Apply(const GameEffects::ModifierObjectReference & object, int modifierId) {
    auto * player = object->QueryInterface<GameEffects::IPlayerInterface>();
    if (!player) return false;
    if (!player->GetPlayer()->IsAlive() && !m_updateWhileDead) return true;
    return Apply(player->EditPlayer(), modifierId);
}

// Linux XP2 RVA 0x2366320
bool DiplomacyBaseEffect::Remove(const GameEffects::ModifierObjectReference & object, int modifierId) {
    auto * player = object->QueryInterface<GameEffects::IPlayerInterface>();
    if (!player) return false;
    if (!player->GetPlayer()->IsAlive() && !m_updateWhileDead) return true;
    return Remove(player->EditPlayer(), modifierId);
}

// Linux XP2 RVA 0x2366390
bool DiplomacyBaseEffect::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    int value;
    int maxValue;
    if (!m_accumulates) {
        if (!m_AccumulationValueSet) {
            value = m_InitialValue;
            maxValue = m_MaxValue;
            goto value_selected;
        }
    }
    if (!m_AccumulationValueSet) {
        AccumulateExtraValue(
            int(unsigned(m_InitialValue) + unsigned(GetCurrentValue(object->GetID()))),
            object->GetID());
    }
    value = m_AccumulationValue;
    maxValue = value;
value_selected:
    if (value != GetCurrentValue(object->GetID())) {
        m_playerOwner->EditDiplomacy().EditBlackboard().Activate(
            object->GetID(), modifierId, GameCore::FixedPoint(value), GameCore::FixedPoint(maxValue),
            GameCore::FixedPoint(m_IncrementValue), m_IncrementTurns, m_ReductionTurns,
            GameCore::FixedPoint(m_ReductionValue), GetEffectNameTextKey(object->GetID()),
            GameCore::DiplomaticVisibilityTypes(m_ScoreVisibility));
    }
    if (m_accumulates) Remove(object, modifierId);
    m_AccumulationValue = 0;
    m_AccumulationValueSet = false;
    return true;
}

// Linux XP2 RVA 0x2366540
bool DiplomacyBaseEffect::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    m_playerOwner->EditDiplomacy().EditBlackboard().Deactivate(object->GetID(), modifierId);
    return true;
}

// Linux XP2 RVA 0x2366580
void DiplomacyBaseEffect::PushTextArguments(GameEffects::LocalizedString & str, int modifierId,
                                            GameEffects::ModifierObjectReference subject) const {
    if (!subject || !subject->QueryInterface<GameEffects::IPlayerInterface>()) {
        str << GetEffectNameTextKey(GameCore::PlayerTypes(-1)) << 0;
        return;
    }

    auto * player = subject->QueryInterface<GameEffects::IPlayerInterface>();
    const auto * other = player->GetPlayer();
    if (int(other->GetDiplomacy().GetVisibilityOn(m_playerOwner->GetID())) >= m_ReasonVisibility)
        str << GetEffectNameTextKey(GameCore::PlayerTypes(other->GetID()));
    else if (int(other->GetDiplomacy().GetVisibilityOn(m_playerOwner->GetID())) >= m_ScoreVisibility)
        str << "LOC_TOOLTIP_DIPLOMACY_UNKNOWN_REASON";
    else
        str << "LOC_TOOLTIP_DIPLOMACY_HIDE";
    str.NameArgument(str.GetArgumentCount(), "diplomaticReason");

    str << m_playerOwner->GetDiplomacy().GetBlackboard().GetDiplomaticModifierFrom(
        other->GetID(), GameCore::DiplomaticVisibilityTypes(m_ScoreVisibility),
        GameCore::IDType(modifierId)).AsInt();
    str.NameArgument(str.GetArgumentCount(), "diplomaticValue");
}

// Linux XP2 RVA 0x2366700
bool DiplomacyBaseEffect::GetMetaDataValue(const std::string & fieldName,
                                           GameEffects::ModifierObjectReference subject,
                                           int modifierId, GameCore::FixedPoint & value) const {
    if (!subject) return false;
    if (fieldName != "DiplomaticValue") return false;
    auto * player = subject->QueryInterface<GameEffects::IPlayerInterface>();
    if (!player) return false;
    value = m_playerOwner->GetDiplomacy().GetBlackboard().GetDiplomaticModifierFrom(
        player->GetPlayerId(), GameCore::DiplomaticVisibilityTypes(m_ScoreVisibility),
        GameCore::IDType(modifierId)).AsInt();
    return true;
}

// Linux XP2 RVA 0x23667e0
bool DiplomacyBaseEffect::GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::string & value) const { return false; }

} // namespace GameEffects::Effects
