#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_Agenda_KublaiPax.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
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
    return DiplomacySimpleEffect::Apply(object, modifierId);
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaKublaiPax>> autoregDiplomacyAgendaKublaiPax;
}
