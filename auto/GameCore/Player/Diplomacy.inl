#pragma once
#include "GameCore/Player/Diplomacy.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/AI/DiplomaticActions.hpp"
namespace GameCore::Player {
inline void Diplomacy::SetNoOccupationPenalties(bool value) {
    m_bNoOccupationPenalties = value;
}
}
namespace GameCore::Player {
inline void Diplomacy::SetAllianceTourismMultiplier(int rate) { m_AllianceTourismMultiplier = rate; }
}
namespace GameCore::Player {
inline void Diplomacy::ChangeNumCitiesLiberated(GameCore::PlayerTypes other, int delta) {
    auto& count = m_iCitiesLiberated.edit()[static_cast<long long>(other)];
    count = int(unsigned(count) + unsigned(delta));
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeNumCitiesRazed(GameCore::PlayerTypes other, int delta) {
    auto& count = m_iCitiesRazed.edit()[static_cast<long long>(other)];
    count = int(unsigned(count) + unsigned(delta));
}
}
namespace GameCore::Player {
inline GameCore::DiplomaticVisibilityTypes Diplomacy::GetVisibilityOn(GameCore::PlayerTypes player) const {
    return m_diplomaticVisibility.get()[static_cast<size_t>(player)];
}
}
namespace GameCore::Player {
inline int Diplomacy::NukesUsedAgainstMe(GameCore::PlayerTypes ePlayer) const {
    return m_iNukesUsedAgainstYou.get()[static_cast<size_t>(ePlayer)];
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeAlliedWarWarmongerDiscount(int iDelta) {
    m_iAlliedWarWarmongerDiscount = m_iAlliedWarWarmongerDiscount.get() + iDelta;
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeJointWarExperienceRange(int iDelta) {
    m_iJointWarExperienceRange = m_iJointWarExperienceRange.get() + iDelta;
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeJointWarPlunderMultiplier(int iDelta) {
    m_iJointWarPlunderMultiplier = m_iJointWarPlunderMultiplier.get() + iDelta;
}
}
namespace GameCore::Player {
inline void Diplomacy::SetMaxWarmongerPercent(int iValue) {
    m_iMaxWarmongerPercent = iValue;
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeEnemyWarWearinessMultiplier(int iDelta) {
    m_iEnemyWarWearinessMultiplier = m_iEnemyWarWearinessMultiplier.get() + iDelta;
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeDomesticWarWearinessMultiplier(int iDelta) {
    m_iDomesticWarWearinessMultiplier = m_iDomesticWarWearinessMultiplier.get() + iDelta;
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeOverallWarWearinessMultiplier(int iDelta) {
    m_iOverallWarWearinessMultiplier = m_iOverallWarWearinessMultiplier.get() + iDelta;
}
}
namespace GameCore::Player {
inline int Diplomacy::GetNumSurpriseWarsDeclared() const {
    return m_iNumSurpriseWarsDeclared.get();
}
}
namespace GameCore::Player {
inline int Diplomacy::GetTurnLastSurpriseWarInitiated() const {
    return m_iTurnLastSurpriseWarInitiated.get();
}
}
namespace GameCore::Player {
inline int Diplomacy::GetNumTilesCultureBombed(GameCore::PlayerTypes ePlayer) const {
    return m_iTilesCultureBombed.get()[static_cast<size_t>(ePlayer)];
}
}
namespace GameCore::Player {
inline int Diplomacy::GetWarmongerModifierWith(GameCore::PlayerTypes ePlayer) const {
    return GetGrievancesFromPlayer(ePlayer);
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeAlliancePointsForCommonEnemyModifier(int iChange) {
    m_iAlliancePointsForCommonEnemyModifier = m_iAlliancePointsForCommonEnemyModifier.get() + iChange;
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeAlliancePointsModifier(int iChange) {
    m_iAlliancePointsForModifier = m_iAlliancePointsForModifier.get() + iChange;
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeAlliancePointsForTradeModifier(int iChange) {
    m_iAlliancePointsForTradeModifier = m_iAlliancePointsForTradeModifier.get() + iChange;
}
}
namespace GameCore::Player {
inline void Diplomacy::SetAlliancesProvideSharedVis(bool bNewValue) {
    m_bAllAlliancesProvideSharedVis = bNewValue;
}
}
namespace GameCore::Player {
inline void Diplomacy::SetAllianceCultureMultiplier(int multiplier) {
    m_AllianceCultureMultiplier = multiplier;
}
}
namespace GameCore::Player {
inline void Diplomacy::SetAllianceEnvoysIncrease(int multiplier) {
    m_AllianceEnvoysMultiplier = multiplier;
}
}
namespace GameCore::Player {
inline void Diplomacy::SetAllianceReligiousPressureIncrease(int multiplier) {
    m_AllianceReligiousPressureMultiplier = multiplier;
}
}
namespace GameCore::Player {
inline void Diplomacy::SetAllianceResearchTurns(int turns) {
    m_AllianceResearchTurns = turns;
}
}
namespace GameCore::Player {
inline void Diplomacy::SetAllianceScienceMultiplier(int multiplier) {
    m_AllianceScienceMultiplier = multiplier;
}
}
namespace GameCore::Player {
inline void Diplomacy::SetAllianceFaithFromCitizens(int multiplier) {
    m_AllianceFaithPerCitizen = multiplier;
}
}
namespace GameCore::Player {
inline int Diplomacy::GetNumWarsDeclared() const {
    return m_iNumWarsDeclared.get();
}
}
namespace GameCore::Player {
inline int Diplomacy::GetTurnLastWarInitiated() const {
    return m_iTurnLastWarInitiated.get();
}
}
namespace GameCore::Player {
inline int Diplomacy::GetTurnLastWarReceived() const {
    return m_iTurnLastWarReceived.get();
}
}
namespace GameCore::Player {
inline int Diplomacy::GetNumCitiesLiberated(GameCore::PlayerTypes ePlayer) const {
    return m_iCitiesLiberated.get()[static_cast<size_t>(ePlayer)];
}
}
namespace GameCore::Player {
inline int Diplomacy::GetNumCitiesRazed(GameCore::PlayerTypes ePlayer) const {
    return m_iCitiesRazed.get()[static_cast<size_t>(ePlayer)];
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeGrievanceDecayModifier(int iDelta) {
    m_iGrievanceDecayModifier = m_iGrievanceDecayModifier.get() + iDelta;
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeGrievanceGenerationModifier(int iDelta) {
    m_iGrievanceGenerationModifier = m_iGrievanceGenerationModifier.get() + iDelta;
}
}
namespace GameCore::Player {
inline void Diplomacy::SetGrievanceDecayDisabled(bool bNewValue) {
    m_bGrievanceDecayDisabled = bNewValue;
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeFavorPerDelegation(int iNewValue) {
    m_iFavorPerDelegation = m_iFavorPerDelegation.get() + iNewValue;
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeFavorPerEmbassy(int iNewValue) {
    m_iFavorPerEmbassy = m_iFavorPerEmbassy.get() + iNewValue;
}
}
namespace GameCore::Player {
inline bool Diplomacy::IsNoOccupationPenalties() const {
    return m_bNoOccupationPenalties.get();
}
}
namespace GameCore::Player {
inline int Diplomacy::GetOverallWarWearinessMultiplier() const {
    return m_iOverallWarWearinessMultiplier.get();
}
}
namespace GameCore::Player {
inline int Diplomacy::GetEnemyWarWearinessMultiplier() const {
    return m_iEnemyWarWearinessMultiplier.get();
}
}
namespace GameCore::Player {
inline int Diplomacy::GetDomesticWarWearinessMultiplier() const {
    return m_iDomesticWarWearinessMultiplier.get();
}
}
namespace GameCore::Player {
inline int Diplomacy::GetAllianceResearchTurns() const {
    return m_AllianceResearchTurns.get();
}
}
namespace GameCore::Player {
inline bool Diplomacy::IsAlliancesProvideSharedVis() const {
    return m_bAllAlliancesProvideSharedVis.get();
}
}
namespace GameCore::Player {
inline int Diplomacy::GetAlliancePointsForTradeModifier() const {
    return m_iAlliancePointsForTradeModifier.get();
}
}
namespace GameCore::Player {
inline int Diplomacy::GetAlliancePointsForCommonEnemyModifier() const {
    return m_iAlliancePointsForCommonEnemyModifier.get();
}
}
namespace GameCore::Player {
inline int Diplomacy::GetAlliancePointsModifier() const {
    return m_iAlliancePointsForModifier.get();
}
}
namespace GameCore::Player {
inline void Diplomacy::ChangeNumTilesCultureBombed(GameCore::PlayerTypes ePlayer, int iDelta) {
    m_iTilesCultureBombed.edit()[static_cast<size_t>(ePlayer)] += iDelta;
}
}
namespace GameCore::Player {
inline void Diplomacy::SetWarmongerScalingMultiplier(GameCore::FixedPoint xNewValue) {
    m_xWarmongerScalingMultiplier = xNewValue;
}
}
inline bool GameCore::Player::Diplomacy::CanEnforceBorders() const { return m_bCanEnforceBorders.get(); }
namespace GameCore::Player {
inline void Diplomacy::ChangeBannedDiploActions(AI::DiplomaticActions eAction, int iChange) {
    m_aiBannedDiploActions.edit()[unsigned(eAction)] += iChange;
}
}
namespace GameCore::Player {
inline int Diplomacy::GetJointWarExperienceRange() const {
    return m_iJointWarExperienceRange.get();
}
}
namespace GameCore::Player {
inline int Diplomacy::GetJointWarPlunderMultiplier() const {
    return m_iJointWarPlunderMultiplier.get();
}
}
