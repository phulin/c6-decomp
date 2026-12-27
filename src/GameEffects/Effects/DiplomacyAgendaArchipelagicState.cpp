#include "FixedPointT.inl"
#include "GameEffects/Effects/DiplomacyAgendaArchipelagicState.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/DiplomacyAgendaArchipelagicState.cpp.h"

// Linux XP2 RVA 0x23606f0
bool GameEffects::Effects::DiplomacyAgendaArchipelagicState::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2360100
const char * DiplomacyAgendaArchipelagicState::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_ARCHIPELAGIC_STATE"; }

// Linux XP2 RVA 0x2360110
void DiplomacyAgendaArchipelagicState::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23606e0
bool DiplomacyAgendaArchipelagicState::Remove(const GameEffects::PlayerReference &, int) {
    return true;
}

// Linux XP2 RVA 0x2433ca0
const char * DiplomacyAgendaArchipelagicState::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_ARCHIPELAGIC_STATE";
}

// Linux XP2 RVA 0x2360120
bool DiplomacyAgendaArchipelagicState::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_fAcceptableIslandPercentage = args.GetNumericValue("AcceptableIslandPercentage", 20).AsFloat() * 0.01f;
    m_iMaxTilesSmallIsland = args.GetNumericValue("MaxTilesSmallIsland", 7).AsInt();
    m_iMaxTilesMediumIsland = args.GetNumericValue("MaxTilesMediumIsland", 19).AsInt();
    m_iMaxTilesLargeIsland = args.GetNumericValue("MaxTilesLargeIsland", 37).AsInt();
    m_iMaxPositiveModifier = args.GetNumericValue("MaxPositiveModifier", 8).AsInt();
    m_iMaxNegativeModifier = args.GetNumericValue("MaxNegativeModifier", -8).AsInt();
    m_fAcceptableIslandPercentage = std::max(m_fAcceptableIslandPercentage, GameCore::FixedPoint(0.01f));
    return true;
}

// Linux XP2 RVA 0x23603a0
bool DiplomacyAgendaArchipelagicState::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    int diploAdjustment = 0;
    if (object->IsMajor()) {
        if (object->GetStats().GetNumCities() > 0) {
            GameCore::FixedPoint fScore = GetIslandPercentage(object);
            if (fScore < m_fAcceptableIslandPercentage) {
                diploAdjustment = (((m_fAcceptableIslandPercentage - fScore) /
                    m_fAcceptableIslandPercentage) * GameCore::FixedPoint(m_iMaxPositiveModifier)).AsInt();
            } else {
                int numActivePlayers = 1;
                int ranking = 1;
                for (GameCore::Player::Instance * pkPlayer :
                     GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
                    if (pkPlayer->GetID() != object->GetID() && pkPlayer->IsMajor()) {
                        ++numActivePlayers;
                        ranking += GetIslandPercentage(pkPlayer) > fScore;
                    }
                }
                if (fScore == GameCore::FixedPoint(0)) ranking = numActivePlayers;
                if (ranking <= numActivePlayers / 2) {
                    diploAdjustment = (numActivePlayers + 1 - ranking) * m_iMaxNegativeModifier / numActivePlayers;
                }
            }
        }
    }
    SetModifierValue(diploAdjustment);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x23605b0
GameCore::FixedPoint DiplomacyAgendaArchipelagicState::GetIslandPercentage(
    const GameEffects::PlayerReference & object) {
    const int iNumCities = object->GetStats().GetNumCities();
    if (!iNumCities) return 0;

    GameCore::FixedPoint iPoints(0);
    iPoints += GameCore::FixedPoint(
        3 * object->GetStats().GetNumCitiesOnLandmassOfSize(1, m_iMaxTilesSmallIsland));
    iPoints += GameCore::FixedPoint(
        2 * object->GetStats().GetNumCitiesOnLandmassOfSize(m_iMaxTilesSmallIsland + 1,
                                                              m_iMaxTilesMediumIsland));
    iPoints += GameCore::FixedPoint(
        object->GetStats().GetNumCitiesOnLandmassOfSize(m_iMaxTilesMediumIsland + 1,
                                                         m_iMaxTilesLargeIsland));
    return iPoints / GameCore::FixedPoint(3 * iNumCities);
}


// Linux XP2 RVA 0x2360700
void DiplomacyAgendaArchipelagicState::PushTextArguments(LocalizedString& str, int modifierId, ModifierObjectReference subject) const {
    DiplomacySimpleEffect::PushTextArguments(str, modifierId, subject);
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/DiplomacyAgendaArchipelagicState.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyAgendaArchipelagicState>> autoregDiplomacyAgendaArchipelagicState;
}
