#include "FixedPointT.inl"
#include "GameEffects/Effects/DiplomacyAgendaKublaiPax.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "Localization/String.hpp"
#include "GameAttribute.hpp"
#include "au/GameEffects/Effects/DiplomacyAgendaKublaiPax.cpp.h"

// Linux XP2 RVA 0x2362d70
bool GameEffects::Effects::DiplomacyAgendaKublaiPax::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2362870
const char * DiplomacyAgendaKublaiPax::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_KUBLAI_PAX"; }

// Linux XP2 RVA 0x2362880
void DiplomacyAgendaKublaiPax::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2362a50
const char * DiplomacyAgendaKublaiPax::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    if (int(other) == -1) return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_KUBLAI_PAX_POSITIVE";
    const int value = GetCurrentValue(other);
    return value >= 0
        ? "LOC_TOOLTIP_SAMPLE_DIPLOMACY_KUBLAI_PAX_POSITIVE"
        : "LOC_TOOLTIP_SAMPLE_DIPLOMACY_KUBLAI_PAX_NEGATIVE";
}

// Linux XP2 RVA 0x2362a90
bool DiplomacyAgendaKublaiPax::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    int diploAdjustment = 0;
    if (object->IsMajor()) {
        GetOwner()->GetStats().GetMilitaryStrength(static_cast<GameCore::DomainTypes>(-1), false);
        const int otherPlayerStrength = object->GetStats().GetMilitaryStrength(
            static_cast<GameCore::DomainTypes>(-1), false);
        int numActivePlayers = 1;
        int ranking = 1;
        for (GameCore::Player::Instance * pkPlayer : GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
            if (pkPlayer->GetID() != object->GetID() && pkPlayer->IsMajor()) {
                ++numActivePlayers;
                ranking += pkPlayer->GetStats().GetMilitaryStrength(
                    static_cast<GameCore::DomainTypes>(-1), false) > otherPlayerStrength;
            }
        }
        if (ranking == 1) {
            diploAdjustment = m_topMilitaryBonus;
        } else if (ranking <= 0.33f * numActivePlayers) {
            diploAdjustment = m_topThirdMilitaryBonus;
        } else if (ranking >= 0.5f * numActivePlayers) {
            diploAdjustment = m_bottomHalfMilitaryPenalty;
        }

        const int currentGoldPerTurn = (GetOwner()->GetTreasury().GetGoldYield() -
            GetOwner()->GetTreasury().CalculateTotalMaintenance(false).Value()).AsInt();
        const int opponentGoldPerTurn = (object->GetTreasury().GetGoldYield() -
            object->GetTreasury().CalculateTotalMaintenance(false).Value()).AsInt();
        if (opponentGoldPerTurn > currentGoldPerTurn * 1.25f) {
            diploAdjustment = int(unsigned(diploAdjustment) + unsigned(m_gptBonus));
        } else if (opponentGoldPerTurn < currentGoldPerTurn * 0.75f) {
            diploAdjustment = int(unsigned(diploAdjustment) + unsigned(m_gptPenalty));
        }
    }
    SetModifierValue(diploAdjustment);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x2362d60
bool DiplomacyAgendaKublaiPax::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    DiplomacySimpleEffect::Remove(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x2362890
bool DiplomacyAgendaKublaiPax::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_topMilitaryBonus = args.GetNumericValue("MaxBonus", 10).AsInt();
    m_topThirdMilitaryBonus = args.GetNumericValue("MaxPenalty", 5).AsInt();
    m_bottomHalfMilitaryPenalty = args.GetNumericValue("MaxPenalty", -5).AsInt();
    m_gptBonus = args.GetNumericValue("IncrementPeace", 5).AsInt();
    m_gptPenalty = args.GetNumericValue("IncrementWar", -5).AsInt();
    return true;
}


// Linux XP2 RVA 0x2362d80
void DiplomacyAgendaKublaiPax::PushTextArguments(LocalizedString& str, int modifierId, ModifierObjectReference subject) const {
    DiplomacySimpleEffect::PushTextArguments(str, modifierId, subject);
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/DiplomacyAgendaKublaiPax.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaKublaiPax>> autoregDiplomacyAgendaKublaiPax;
}
