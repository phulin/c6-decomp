#include "FixedPointT.inl"
#include "GameCore/ParentPtr.inl"
#include "GameCore/Player/Techs.hpp"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableDestructor.inl"
#include "GameCore/Player/Religion.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b622f0
const GameCore::Player::Instance & Religion::GetPlayer() const {
    return *m_pPlayer;
}

// Linux XP2 RVA 0x2b624b0
GameCore::Player::Instance & Religion::EditPlayer() {
    return *m_pPlayer;
}

} // namespace GameCore::Player
#include "GameCore/City/CManager.hpp"
#include "GameAttribute.hpp"
#include "GameCore/AI/Religious.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/CityReligiousPressure.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Religion.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/BeliefClass.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b5e670
Religion::~Religion() = default;

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x217a440
bool Religion::GainsFounderBeliefOfMajorityReligion() const {
    return m_bFounderBeliefOfMajorityReligion.get();
}

// Linux XP2 RVA 0x217a5a0
int Religion::GetNumBeliefsEarned() const {
    return m_iNumBeliefsEarned.get();
}

// Linux XP2 RVA 0x24210c0
void Religion::ChangeFaithPerPeacefulReligionFounder(int iValue) {
    m_iFaithPerPeacefulReligionFounder = m_iFaithPerPeacefulReligionFounder.get() + iValue;
}

// Linux XP2 RVA 0x2421290
void Religion::SetFounderBeliefOfMajorityReligion(bool bNewValue) {
    m_bFounderBeliefOfMajorityReligion = bNewValue;
}

// Linux XP2 RVA 0x2421610
void Religion::ChangeFaithFromDispersal(int iChange) {
    m_iFaithFromDispersal = m_iFaithFromDispersal.get() + iChange;
}

// Linux XP2 RVA 0x2422220
void Religion::ChangeReligionBuildingDiscount(int iDelta) {
    m_iReligionBuildingDiscount = m_iReligionBuildingDiscount.get() + iDelta;
}

// Linux XP2 RVA 0x2422270
void Religion::ChangeCombatLoss(int iChange) {
    m_iCombatLoss = m_iCombatLoss.get() + iChange;
}

// Linux XP2 RVA 0x24222a0
void Religion::ChangeSpreadDistance(int iChange) {
    m_iSpreadDistance = m_iSpreadDistance.get() + iChange;
}

// Linux XP2 RVA 0x2422760
void Religion::ChangeEnableWallAttackWholeGameSameReligion(int iDelta) {
    m_aiEnableWallAttackWholeGameSameReligion.edit() += iDelta;
}

// Linux XP2 RVA 0x2423ed0
void Religion::ChangeFaithHarvestModifier(int iChange) {
    m_iAddFaithHarvestModifier = m_iAddFaithHarvestModifier.get() + iChange;
}

// Linux XP2 RVA 0x2423f00
void Religion::ChangeFaithChopModifier(int iChange) {
    m_iAddFaithChopModifier = m_iAddFaithChopModifier.get() + iChange;
}

// Linux XP2 RVA 0x2423f50
void Religion::ChangeReligiousPressurePerGreatPersonActivated(int iDelta) {
    m_iReligiousPressurePerGreatPersonActivated.edit() += iDelta;
}

// Linux XP2 RVA 0x24243a0
void Religion::SetNaturalWonderRelic(int iChange) {
    m_iNaturalWonderRelic = m_iNaturalWonderRelic.get() + iChange;
}

// Linux XP2 RVA 0x24289b0
void Religion::SetStartInquisitionCharges(int iNewValue) {
    m_iStartInquisitionCharges = iNewValue;
}

// Linux XP2 RVA 0x242c9f0
void Religion::ChangeSpreadTradeRoutePressureDestinationModifier(int iDelta) {
    m_iSpreadTradeRoutePressureDestinationModifier = m_iSpreadTradeRoutePressureDestinationModifier.get() + iDelta;
}

// Linux XP2 RVA 0x242ca10
void Religion::ChangeSpreadTradeRoutePressureOriginModifier(int iDelta) {
    m_iSpreadTradeRoutePressureOriginModifier = m_iSpreadTradeRoutePressureOriginModifier.get() + iDelta;
}

// Linux XP2 RVA 0x242cfe0
void Religion::ChangeUnitsReligionStrengthByReligion(GameCore::ReligionTypes eReligion, int iDelta) {
    m_aUnitsReligionStrengthByReligion.edit()[static_cast<size_t>(eReligion)] += iDelta;
}

// Linux XP2 RVA 0x263d2e0
int Religion::GetFaithFromDispersal() const {
    return m_iFaithFromDispersal.get();
}

// Linux XP2 RVA 0x2889760
int Religion::GetReligionBuildingDiscount() const {
    return m_iReligionBuildingDiscount.get();
}

// Linux XP2 RVA 0x28c52b0
bool Religion::AdoptsAllyFoundedReligions() const {
    return m_bAdoptsAllyFoundedReligions.get() != 0;
}

// Linux XP2 RVA 0x28c5330
bool Religion::TreatAllyCapitalAsHolyCity() const {
    return m_bTreatAllyCapitalAsHolyCity.get() != 0;
}

// Linux XP2 RVA 0x28c5340
bool Religion::TreatHolySitesAsHolyCities() const {
    return m_bTreatHolySitesAsHolyCity.get() != 0;
}

// Linux XP2 RVA 0x29ecc30
GameCore::GreatPersonIndividualTypes Religion::GetGreatPersonFounder() const {
    return m_eGreatPersonFounder.get();
}

// Linux XP2 RVA 0x2b3d450
GameCore::FixedPoint Religion::GetFaithRateChange() const {
    return m_xFaithRateChange.get();
}

// Linux XP2 RVA 0x2b60fb0
bool Religion::CanAffordPlot(uint uiCityID, GameCore::PlotCoord & location) const {
    return false;
}

// Linux XP2 RVA 0x2b61000
void Religion::SetPantheon(GameCore::BeliefTypes ePantheon) {
    m_ePantheonType = ePantheon;
}

// Linux XP2 RVA 0x2b61200
void Religion::SetGreatPersonFounder(GameCore::GreatPersonIndividualTypes eGreatPersonIndividual) {
    m_eGreatPersonFounder = eGreatPersonIndividual;
}

// Linux XP2 RVA 0x2b61290
bool Religion::HasLaunchedInquisition() const {
    return m_bInquisition.get() != 0;
}

// Linux XP2 RVA 0x2b61600
bool Religion::GainsAllFollowerBeliefs() const {
    return m_bGainsAllFollowerBeliefs.get();
}

// Linux XP2 RVA 0x2b61610
void Religion::SetGainsAllFollowerBeliefs(bool bNewValue) {
    m_bGainsAllFollowerBeliefs = bNewValue;
}

// Linux XP2 RVA 0x2b62490
int Religion::GetReligiousPressurePerGreatPersonActivated() {
    return m_iReligiousPressurePerGreatPersonActivated.get();
}

// Linux XP2 RVA 0x2b625d0
int Religion::GetSpreadDistance() const {
    return m_iSpreadDistance.get();
}

// Linux XP2 RVA 0x2b62610
int Religion::GetCombatLoss() const {
    return m_iCombatLoss.get();
}

// Linux XP2 RVA 0x2bc5850
int Religion::GetNaturalWonderRelic() const {
    return m_iNaturalWonderRelic.get();
}

// Linux XP2 RVA 0x2be2180
bool Religion::GetEnableWallAttackWholeGameSameReligion() const {
    return m_aiEnableWallAttackWholeGameSameReligion.get() > 0;
}

// Linux XP2 RVA 0x2c0d7c0
int Religion::GetSpreadTradeRoutePressureOriginModifier() const {
    return m_iSpreadTradeRoutePressureOriginModifier.get();
}

// Linux XP2 RVA 0x2c0d7e0
int Religion::GetSpreadTradeRoutePressureDestinationModifier() const {
    return m_iSpreadTradeRoutePressureDestinationModifier.get();
}

// Linux XP2 RVA 0x2d9fb70
int Religion::GetFaithHarvestModifier() const {
    return m_iAddFaithHarvestModifier.get();
}

// Linux XP2 RVA 0x2da03f0
int Religion::GetStartInquisitionCharges() const {
    return m_iStartInquisitionCharges.get();
}

// Linux XP2 RVA 0x2b60be0
GameCore::Game::ReligionData * Religion::GetReligionCreated() const {
    return m_pGameReligion->GetReligionCreatedByPlayer(GetPlayer().GetID());
}

// Linux XP2 RVA 0x2b61220
GameCore::City::Instance * Religion::GetHolyCity() const {
    return City::CManager::EditCityAt(m_kHolyCityCoord.get());
}

// Linux XP2 RVA 0x2b612a0
void Religion::SetLaunchedInquisition(bool bNewValue) {
    m_bInquisition = static_cast<int>(bNewValue);
}

// Linux XP2 RVA 0x2b61630
void Religion::SetTreatHolySitesAsHolyCities(bool bValue) {
    m_bTreatHolySitesAsHolyCity = static_cast<int>(bValue);
}

// Linux XP2 RVA 0x2b61650
void Religion::SetAdoptsAllyFoundedReligions(bool bshouldAdopt) {
    m_bAdoptsAllyFoundedReligions = static_cast<int>(bshouldAdopt);
}

// Linux XP2 RVA 0x2b61670
void Religion::SetTreatAllyCapitalAsHolyCity(bool bValue) {
    m_bTreatAllyCapitalAsHolyCity = static_cast<int>(bValue);
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2b60ff0
GameCore::BeliefTypes GameCore::Player::Religion::GetPantheon() const { return m_ePantheonType.get(); }

namespace GameCore::Player {

// Linux XP2 RVA 0x2422790
void Religion::ChangeEnableWallAttackWholeGameSameReligionPromotionClass(int iDelta, GameCore::UnitPromotionClassTypes ePromotionClass) {
    m_aiEnableWallAttackWholeGameSameReligionPromotionClass.edit()[uint(ePromotionClass)] += iDelta;
}

// Linux XP2 RVA 0x2b61690
int Religion::GetSpreadModifier() const {
    int modifier = m_iSpreadMultiplier.get();
    if (m_eSpreadEnhancingTech != TechTypes(-1) && GetPlayer().GetTechs().HasTech(m_eSpreadEnhancingTech.get()))
        modifier += m_iTechEnabledSpreadMultiplier.get();
    return modifier;
}

// Linux XP2 RVA 0x2b5edc0
void Religion::Uninitialize() {
    m_syncArchive.SetID(0xffffffffu);
    m_pPlayer = nullptr;
    m_pGameReligion = nullptr;
    m_kGreatPersonActivatedHandle.Unsubscribe();
}

} // namespace GameCore::Player
