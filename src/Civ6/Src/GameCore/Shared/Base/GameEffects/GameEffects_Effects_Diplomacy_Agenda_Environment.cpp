#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_Agenda_Environment.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include <algorithm>

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2361b00
const char * DiplomacyAgendaEnvironment::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_ENVIRONMENT"; }

// Linux XP2 RVA 0x2361b10
void DiplomacyAgendaEnvironment::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2361b20
int DiplomacyAgendaEnvironment::CalculateScore(GameCore::PlayerTypes otherPlayer) const {
    const GameCore::Configuration::Game::Instance * const pConfig =
        GameCore::Context::Globals::GetConfiguration();
    (void)pConfig;

    int iErasPassed = 0;
    const GameCore::EraTypes eStartEra = GetOwner()->GetDiplomacy().GetMetEra(otherPlayer);
    if (eStartEra != static_cast<GameCore::EraTypes>(-1)) {
        iErasPassed = static_cast<int>(GetOwner()->GetEras().GetEra()) - static_cast<int>(eStartEra);
        if (iErasPassed < 0) iErasPassed = 0;
    }

    const int iPenalty = GetOwner()->GetStats().GetMetOtherPlayerPlotFeatureRemovedCount(otherPlayer) * m_iPlotFeatureRemovedValue;
    int iScore = m_iScoreAllowancePerEra * (iErasPassed + 1) - iPenalty;
    iScore = iScore > 0 ? 0 : iScore;

    iScore += GetOwner()->GetStats().GetMetOtherPlayerParkConstructedCount(otherPlayer) * m_iNationalParkConstructedValue;
    iScore += GetOwner()->GetStats().GetMetOtherPlayerPlacedForestCount(otherPlayer) * m_iForestPlacedValue;

    iScore = (iScore > -m_iMaxDiploMagnitude ? iScore : -m_iMaxDiploMagnitude) < m_iMaxDiploMagnitude ? (iScore > -m_iMaxDiploMagnitude ? iScore : -m_iMaxDiploMagnitude) : m_iMaxDiploMagnitude;

    if (iScore > m_iHighScoreThreshold || iScore < m_iLowScoreThreshold) return iScore;
    return 0;
}

// Linux XP2 RVA 0x2361c40
bool DiplomacyAgendaEnvironment::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_iPlotFeatureRemovedValue = args.GetNumericValue("PlotFeatureRemovalValue", 1).AsInt();
    m_iForestPlacedValue = args.GetNumericValue("ForestPlacedValue", 1).AsInt();
    m_iNationalParkConstructedValue = args.GetNumericValue("NationalParkConstructionValue", 1).AsInt();
    m_iMaxDiploMagnitude = args.GetNumericValue("MaxDiploModifierMagnitude", 10).AsInt();
    m_iHighScoreThreshold = args.GetNumericValue("HighThreshold", 5).AsInt();
    m_iLowScoreThreshold = args.GetNumericValue("LowThreshold", -3).AsInt();
    m_iScoreAllowancePerEra = args.GetNumericValue("ScoreAllowancePerEra", 2).AsInt();
    return true;
}

// Linux XP2 RVA 0x2361eb0
bool DiplomacyAgendaEnvironment::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    SetModifierValue(CalculateScore(object->GetID()));
    return DiplomacySimpleEffect::Apply(object, modifierId);
}

// Linux XP2 RVA 0x2361ef0
bool DiplomacyAgendaEnvironment::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    DiplomacySimpleEffect::Remove(object, modifierId);
    return true;
}

} // namespace GameEffects::Effects

// Linux XP2 RVA 0x2361f00
bool GameEffects::Effects::DiplomacyAgendaEnvironment::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2361f10
void DiplomacyAgendaEnvironment::PushTextArguments(LocalizedString& str, int modifierId, ModifierObjectReference subject) const {
    DiplomacySimpleEffect::PushTextArguments(str, modifierId, subject);
}

} // namespace GameEffects::Effects

namespace {

GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEnvironment>> autoregDiplomacyAgendaEnvironment;

} // namespace
