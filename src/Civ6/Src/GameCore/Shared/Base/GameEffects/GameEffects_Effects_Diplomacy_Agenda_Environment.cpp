#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_Agenda_Environment.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.parts/Eras.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/DiplomacyAgendaEnvironment.cpp.h"

#include <algorithm>

// Linux XP2 RVA 0x2361f00
bool GameEffects::Effects::DiplomacyAgendaEnvironment::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2361b20
int DiplomacyAgendaEnvironment::CalculateScore(GameCore::PlayerTypes otherPlayer) const {
    const GameCore::Configuration::Game::Instance * const pConfig =
        GameCore::Context::Globals::GetConfiguration();
    (void)pConfig;

    const GameCore::EraTypes eMetEra = GetOwner()->GetDiplomacy().GetMetEra(otherPlayer);
    int iErasPassed = 1;
    if (static_cast<int>(eMetEra) != -1) {
        const GameCore::EraTypes eCurrentEra = GetOwner()->GetEras().GetEra();
        iErasPassed = std::max(0, static_cast<int>(eCurrentEra) - static_cast<int>(eMetEra)) + 1;
    }

    const int iRemovedCount =
        GetOwner()->GetStats().GetMetOtherPlayerPlotFeatureRemovedCount(otherPlayer);
    const unsigned iRemoved = static_cast<unsigned>(iRemovedCount) * m_iPlotFeatureRemovedValue;
    const unsigned iAllowance = static_cast<unsigned>(iErasPassed) * m_iScoreAllowancePerEra;
    unsigned iScore = iAllowance - iRemoved;
    iScore = static_cast<unsigned>(std::min(0, static_cast<int>(iScore)));
    iScore += static_cast<unsigned>(
        GetOwner()->GetStats().GetMetOtherPlayerParkConstructedCount(otherPlayer))
        * m_iNationalParkConstructedValue;
    iScore += static_cast<unsigned>(
        GetOwner()->GetStats().GetMetOtherPlayerPlacedForestCount(otherPlayer))
        * m_iForestPlacedValue;

    const int iScoreAsInt = static_cast<int>(iScore);
    const int iMaxMagnitude = m_iMaxDiploMagnitude;
    const int iMinMagnitude = -iMaxMagnitude;
    const int iAfterMinimum = iScoreAsInt >= iMinMagnitude ? iScoreAsInt : iMinMagnitude;
    int iClampedScore = iAfterMinimum > iMaxMagnitude ? iMaxMagnitude : iAfterMinimum;
    if (iClampedScore <= m_iHighScoreThreshold && iClampedScore >= m_iLowScoreThreshold) {
        iClampedScore = 0;
    }
    return iClampedScore;
}

// Linux XP2 RVA 0x2361b00
const char * DiplomacyAgendaEnvironment::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_ENVIRONMENT"; }

// Linux XP2 RVA 0x2361b10
void DiplomacyAgendaEnvironment::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2361ef0
bool DiplomacyAgendaEnvironment::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    DiplomacySimpleEffect::Remove(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x2433d90
const char * DiplomacyAgendaEnvironment::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_ENVIRONMENT";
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

// Linux XP2 RVA 0x2361f10
void DiplomacyAgendaEnvironment::PushTextArguments(LocalizedString& str, int modifierId, ModifierObjectReference subject) const {
    DiplomacySimpleEffect::PushTextArguments(str, modifierId, subject);
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaEnvironment>> autoregDiplomacyAgendaEnvironment;
}
