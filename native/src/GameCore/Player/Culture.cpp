#include "FAutoVariableAccess.inl"
#include "FAutoVariableArithmetic.inl"
#include "FAutoArchiveClassContainer.inl"
#include "FAutoVariableConstructor.inl"
#include "AutoVariable/Functions.hpp"
#include "AutoVariableString.hpp"
#include "ASL/StdLib/Sort.inl"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/ParentPtr.inl"

namespace GameCore::Player {

// Linux XP2 RVA 0x2a6fdd0
Culture::Culture(GameCore::Player::Instance * pPlayer)
    : m_syncArchive(*this, AutoVariableString("PlayerCulture"), AutoVariable::GetSyncManager()),
      m_pPlayer(pPlayer),
      m_iModifiedBoost("m_iModifiedBoost", m_syncArchive),
      m_eCurrentGovernment("m_eCurrentGovernment", m_syncArchive),
      m_ePostAnarchyGovernment("m_ePostAnarchyGovernment", m_syncArchive),
      m_iTurnAdopted("m_iTurnAdopted", m_syncArchive),
      m_iAnarchyEndTurn("m_iAnarchyEndTurn", m_syncArchive),
      m_abGovernmentUnlocked("m_abGovernmentUnlocked", m_syncArchive),
      m_aiGovernmentUsageCount("m_aiGovernmentUsageCount", m_syncArchive),
      m_aLastGovernmentUsed("m_aLastGovernmentUsed", m_syncArchive),
      m_aActivePolicies("m_aActivePolicies", m_syncArchive),
      m_aPreviousGovernmentPolicies("m_aPreviousGovernmentPolicies", m_syncArchive),
      m_aModifiedSlots("m_aModifiedSlots", m_syncArchive),
      m_aModifiedRemovedSlots("m_aModifiedRemovedSlots", m_syncArchive),
      m_aReplacedSlots("m_aReplacedSlots", m_syncArchive),
      m_aGovernmentTypeModifiedSlots("m_aGovernmentTypeModifiedSlots", m_syncArchive),
      m_abPolicyUnlocked("m_abPolicyUnlocked", m_syncArchive),
      m_abPolicyPurchased("m_abPolicyPurchased", m_syncArchive),
      m_abPolicyHasBeenEnacted("m_abPolicyHasBeenEnacted", m_syncArchive),
      m_abPolicyIsInPlace("m_abPolicyIsInPlace", m_syncArchive),
      m_abPolicyBanned("m_abPolicyBanned", m_syncArchive),
      m_abHasCivic("m_abHasCivic", m_syncArchive),
      m_abBoostTriggered("m_abBoostTriggered", m_syncArchive),
      m_axCulturalProgress("m_axCulturalProgress", m_syncArchive),
      m_uiCivicArraySize("m_uiCivicArraySize", m_syncArchive),
      m_kCivicQueue("m_kCivicQueue", m_syncArchive),
      m_xCulturalOverflow("m_xCulturalOverflow", m_syncArchive),
      m_xCultureRateChange("m_xCultureRateChange", m_syncArchive),
      m_bCivicCompletedThisTurn("m_bCivicCompletedThisTurn", m_syncArchive),
      m_eCivicCompletedThisTurn("m_eCivicCompletedThisTurn", m_syncArchive),
      m_axTourismOn("m_axTourismOn", m_syncArchive),
      m_abDominantOver("m_abDominantOver", m_syncArchive),
      m_aiTurnsUntilDominant("m_aiTurnsUntilDominant", m_syncArchive),
      m_iTourismModifier("m_iTourismModifier", m_syncArchive),
      m_axCachedAllianceTourismBonus("m_axCachedAllianceTourismBonus", m_syncArchive),
      m_axCachedAllianceCultureBonus("m_axCachedAllianceCultureBonus", m_syncArchive),
      m_iReligiousTourismReduction("m_iReligiousTourismReduction", m_syncArchive),
      m_iOverallTourismReduction("m_iOverallTourismReduction", m_syncArchive),
      m_bAlwaysFullReligiousTourism("m_bAlwaysFullReligiousTourism", m_syncArchive),
      m_xLifetimeCulture("m_xLifetimeCulture", m_syncArchive),
      m_iStaycationers("m_iStaycationers", m_syncArchive),
      m_iLastTurnStaycationers("m_iLastTurnStaycationers", m_syncArchive),
      m_iLastTurnTouristsTo("m_iLastTurnTouristsTo", m_syncArchive),
      m_aTouristsFrom("m_aTouristsFrom", m_syncArchive),
      m_iExtraTradeRouteTourismModifier("m_iExtraTradeRouteTourismModifier", m_syncArchive),
      m_eAutoThemedBuilding("m_eAutoThemedBuilding", m_syncArchive),
      m_aTourismLocations("m_aTourismLocations", m_syncArchive),
      m_aCultureBombTriggers("m_aCultureBombTriggers", m_syncArchive),
      m_aTourismIntoFavor("m_aTourismIntoFavor", m_syncArchive),
      m_bCultureBombConvertsCity("m_bCultureBombConvertsCity", m_syncArchive),
      m_aUnlockFeatures("m_aUnlockFeatures", m_syncArchive),
      m_xTourismNationalParksModifier("m_xTourismNationalParksModifier", m_syncArchive),
      m_aGreatWorkObjectTourismModifiers("m_aGreatWorkObjectTourismModifiers", m_syncArchive),
      m_aPolicyFavorList("m_aPolicyFavorList", m_syncArchive),
      m_aBuildingFavorList("m_aBuildingFavorList", m_syncArchive),
      m_iTurnLastPolicyChange("m_iTurnLastPolicyChange", m_syncArchive),
      m_iNumRandomCivicBoostsOnNewEra("m_iNumRandomCivicBoostsOnNewEra", m_syncArchive),
      m_iFreeCivicBoostWonderEra("m_iFreeCivicBoostWonderEra", m_syncArchive),
      m_iOtherGovernmentIntoleranceMultiplier("m_iOtherGovernmentIntoleranceMultiplier", m_syncArchive),
      m_iOtherGovernmentIntoleranceModifier("m_iOtherGovernmentIntoleranceModifier", m_syncArchive),
      m_iNumCivicsRepeated("m_iNumCivicsRepeated", m_syncArchive),
      m_iAutoThemedBuildingsWithXSlots("m_iAutoThemedBuildingsWithXSlots", m_syncArchive),
      m_iAutoThemedWondersWithXSlots("m_iAutoThemedWondersWithXSlots", m_syncArchive),
      m_iAllGreatWorksTourismModifier("m_iAllGreatWorksTourismModifier", m_syncArchive),
      m_iAllGreatWorksYieldModifier("m_iAllGreatWorksYieldModifier", m_syncArchive) {}

// Linux XP2 RVA 0x2a80080
const GameCore::Player::Instance & Culture::GetPlayer() const {
    return *m_pPlayer;
}

// Linux XP2 RVA 0x2a80c00
GameCore::Player::Instance & Culture::EditPlayer() {
    return *m_pPlayer;
}

} // namespace GameCore::Player

#include "FixedPointT.inl"
#include "Types/Vector.inl"
#include "GameCore/Player/TourismLocation.hpp"
#include "FAutoVariableDestructor.inl"
#include "AutoVariableString.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/UnitReference.hpp"
#include "GameCore/Definition/ImprovementReference.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Game/Culture.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Game/NationalParks.hpp"
#include "GameAttribute.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariantVectorMap.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Definition/Boost.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/Improvement_Tourism.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/ObsoletePolicy.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/GreatWork.hpp"
#include "GameCore/Definition/Policy_XP1.hpp"
#include "GameCore/Definition/Policy_GovernmentExclusive_XP2.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/GameSpeed.hpp"
#include "GameCore/Definition/GovernmentTier.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Definition/StartingCivic.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/GovernmentSlot.hpp"
#include "GameCore/Player/GovernmentSlotReplacement.hpp"
#include "GameCore/Player/PreviousGovernmentPolicySort.hpp"
#include "GameCore/Player/GovernmentTypeSlotModifier.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/GreatPeoplePoints.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Signals.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Eras.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "GameCore/Utilities/WeightedVector.inl"
#include "fastdelegate/MakeDelegate.inl"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Rules/Era/Functions.hpp"
#include "GameCore/Rules/Era/Instance.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/City/GreatWorkBuilding.hpp"
#include "GameCore/City/GreatWorkSlot.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Utilities/Queue.hpp"
#include "GameCore/Utilities/Queue.inl"
#include "Localization/String.hpp"
#include "Localization/Functions.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Civic_XP2.hpp"
#include "GameCore/Definition/Government.hpp"
#include "GameCore/Definition/Government_SlotCount.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/VictoryManager.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/GreatWorkBuilding.hpp"
#include "GameCore/City/GreatWorkSlot.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/PlotCoord.hpp"
#include <algorithm>
#include <cstring>

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "EASTL/algorithm.h"
#include "EASTL/sort.h"

AutoVariableString& operator<<(AutoVariableString& value, const GameCore::PlayerTypes& player);
namespace GameCore::AI { extern AiEvent AI_EVENT_GAIN_CIVIC; }
namespace GameCore { extern YieldTypes YIELD_CULTURE; }

namespace GameCore::Player {

// Linux XP2 RVA 0x2a75ba0
bool Culture::DoesLockExist(GameCore::PolicyTypes) const {
    return true;
}

// Linux XP2 RVA 0x2a75bb0
bool Culture::DoesLockExist(GameCore::GovernmentTypes) const {
    return true;
}

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x2a71590
Culture::~Culture() = default;

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x2036530
const GameCore::Player::Culture::CivicQueue & Culture::GetCivicQueue() const {
    return m_kCivicQueue.get();
}

// Linux XP2 RVA 0x203f060
int Culture::GetStaycationers() const {
    return m_iStaycationers.get();
}

// Linux XP2 RVA 0x20de340
bool Culture::IsDominantOver(GameCore::PlayerTypes ePlayer) const {
    return m_abDominantOver.get()[static_cast<size_t>(ePlayer)];
}

// Linux XP2 RVA 0x2420870
void Culture::ChangeModifiedBoost(int iBoost) {
    m_iModifiedBoost.edit() += iBoost;
}

// Linux XP2 RVA 0x2420a90
void Culture::SetCultureBombConvertsCity(bool bNewValue) {
    m_bCultureBombConvertsCity = bNewValue;
}

// Linux XP2 RVA 0x24211f0
void Culture::ChangeFreeCivicBoostWonderEra(int iChange) {
    m_iFreeCivicBoostWonderEra.edit() += iChange;
}

// Linux XP2 RVA 0x2421570
void Culture::SetAutoThemedBuilding(GameCore::BuildingTypes eBuilding) {
    m_eAutoThemedBuilding = eBuilding;
}

// Linux XP2 RVA 0x2421810
void Culture::ChangeOtherGovernmentIntoleranceModifier(int iDelta) {
    m_iOtherGovernmentIntoleranceModifier = m_iOtherGovernmentIntoleranceModifier.get() + iDelta;
}

// Linux XP2 RVA 0x2421950
void Culture::ChangeReligiousTourismReduction(int iDelta) {
    m_iReligiousTourismReduction = m_iReligiousTourismReduction.get() + iDelta;
}

// Linux XP2 RVA 0x2421b70
void Culture::ChangeExtraTradeRouteTourismModifier(int iDelta) {
    m_iExtraTradeRouteTourismModifier = m_iExtraTradeRouteTourismModifier.get() + iDelta;
}

// Linux XP2 RVA 0x242ae70
void Culture::ChangeAllGreatWorksTourismReplacement(int iAmount) {
    m_iAllGreatWorksTourismModifier = iAmount;
}

// Linux XP2 RVA 0x242aea0
void Culture::ChangeAllGreatWorksYieldReplacement(int iAmount) {
    m_iAllGreatWorksYieldModifier = iAmount;
}

// Linux XP2 RVA 0x242b050
void Culture::ChangeAutoThemedWondersWithXSlots(int iAmount) {
    m_iAutoThemedWondersWithXSlots = iAmount;
}

// Linux XP2 RVA 0x242b070
void Culture::ChangeAutoThemedBuildingsWithXSlots(int iAmount) {
    m_iAutoThemedBuildingsWithXSlots = iAmount;
}

// Linux XP2 RVA 0x242c550
void Culture::ChangeOverallTourismReduction(int iDelta) {
    m_iOverallTourismReduction = m_iOverallTourismReduction.get() + iDelta;
}

// Linux XP2 RVA 0x27cb400
GameCore::FixedPoint Culture::GetLifetimeCulture() const {
    return m_xLifetimeCulture.get();
}

// Linux XP2 RVA 0x27cb420
bool Culture::IsInAnarchy() const {
    return m_iAnarchyEndTurn.get() >= 0;
}

// Linux XP2 RVA 0x27cb430
int Culture::GetExtraTradeRouteTourismModifier() const {
    return m_iExtraTradeRouteTourismModifier.get();
}

// Linux XP2 RVA 0x27cb540
int Culture::GetTurnsUntilDominant(GameCore::PlayerTypes ePlayer) const {
    return m_aiTurnsUntilDominant.get()[static_cast<size_t>(ePlayer)];
}

// Linux XP2 RVA 0x27cb5b0
bool Culture::CivicCompletedThisTurn() const {
    return m_bCivicCompletedThisTurn.get();
}

// Linux XP2 RVA 0x27cb5c0
GameCore::CivicTypes Culture::GetCivicCompletedThisTurn() const {
    return m_eCivicCompletedThisTurn.get();
}

// Linux XP2 RVA 0x27cb5d0
bool Culture::GovernmentChangeConsidered() const {
    return m_bGovernmentChangeConsidered;
}

// Linux XP2 RVA 0x27cb5e0
GameCore::BuildingTypes Culture::GetAutoThemedBuilding() const {
    return m_eAutoThemedBuilding.get();
}

// Linux XP2 RVA 0x2869c00
int Culture::GetAutoThemedWondersWithXSlots() const {
    return m_iAutoThemedWondersWithXSlots.get();
}

// Linux XP2 RVA 0x2869c10
int Culture::GetAutoThemedBuildingsWithXSlots() const {
    return m_iAutoThemedBuildingsWithXSlots.get();
}

// Linux XP2 RVA 0x2869d60
int Culture::GetAllGreatWorksYieldReplacement() const {
    return m_iAllGreatWorksYieldModifier.get();
}

// Linux XP2 RVA 0x2a71e00
void Culture::Uninitialize() {
    m_syncArchive.SetID(0xffffffffu);
}

// Linux XP2 RVA 0x2a79430
void Culture::ChangeTourismModifier(int iDelta) {
    m_iTourismModifier = m_iTourismModifier.get() + iDelta;
}

// Linux XP2 RVA 0x2a7c610
GameCore::FixedPoint Culture::GetOtherGovernmentIntoleranceMultiplier() const {
    return m_iOtherGovernmentIntoleranceMultiplier.get();
}

// Linux XP2 RVA 0x2a803d0
void Culture::SetLastTurnStaycationers(int iNewValue) {
    m_iLastTurnStaycationers = iNewValue;
}

// Linux XP2 RVA 0x2a80410
void Culture::SetLastTurnTouristsTo(int iNewValue) {
    m_iLastTurnTouristsTo = iNewValue;
}

// Linux XP2 RVA 0x2a804e0
GameCore::FixedPoint Culture::GetCultureRateChange() const {
    return m_xCultureRateChange.get();
}

// Linux XP2 RVA 0x2a81170
int Culture::GetModifiedBoost() const {
    return m_iModifiedBoost.get();
}

// Linux XP2 RVA 0x2a812e0
int Culture::GetTurnAdopted() const {
    return m_iTurnAdopted.get();
}

// Linux XP2 RVA 0x2a81400
void Culture::ChangeStaycationers(int iDelta) {
    m_iStaycationers = m_iStaycationers.get() + iDelta;
}

// Linux XP2 RVA 0x2a81420
int Culture::GetReligiousTourismReduction() const {
    return m_iReligiousTourismReduction.get();
}

// Linux XP2 RVA 0x2a81430
bool Culture::IsAlwaysFullReligiousTourism() const {
    return m_bAlwaysFullReligiousTourism.get() != 0;
}

// Linux XP2 RVA 0x2a814a0
int Culture::GetOverallTourismReduction() const {
    return m_iOverallTourismReduction.get();
}

// Linux XP2 RVA 0x2a814b0
void Culture::SetTurnsUntilDominant(GameCore::PlayerTypes ePlayer, int iNewValue) {
    m_aiTurnsUntilDominant.edit()[static_cast<size_t>(ePlayer)] = iNewValue;
}

// Linux XP2 RVA 0x2a814e0
void Culture::SetDominantOver(GameCore::PlayerTypes ePlayer, bool bNewValue) {
    m_abDominantOver.edit()[static_cast<size_t>(ePlayer)] = bNewValue;
}

// Linux XP2 RVA 0x2a81510
int Culture::GetLastTurnStaycationers() const {
    return m_iLastTurnStaycationers.get();
}

// Linux XP2 RVA 0x2a81520
int Culture::GetLastTurnTouristsTo() const {
    return m_iLastTurnTouristsTo.get();
}

// Linux XP2 RVA 0x2a81530
int Culture::GetFreeCivicBoostWonderEra() const {
    return m_iFreeCivicBoostWonderEra.get();
}

// Linux XP2 RVA 0x2be5b40
bool Culture::DoesCultureBombConvertsCity() const {
    return m_bCultureBombConvertsCity.get();
}

// Linux XP2 RVA 0x2421540
void Culture::SetAlwaysFullReligiousTourism(bool bNewValue) {
    m_bAlwaysFullReligiousTourism = static_cast<int>(bNewValue);
}

// Linux XP2 RVA 0x27cb520
int Culture::GetTouristsFrom(GameCore::PlayerTypes ePlayer) const {
    return m_aTouristsFrom.get()[static_cast<unsigned>(ePlayer)];
}

// Linux XP2 RVA 0x2a736c0
void Culture::DoEndTurn() {
    m_bCivicCompletedThisTurn = false;
}

// Linux XP2 RVA 0x2a71e10
void Culture::DoCulture() {
    if (GetPlayer().IsMajor()) SetLastTurnStaycationers(GetStaycationers());
    m_eCivicCompletedThisTurn = GameCore::CivicTypes(-1);
    m_bGovernmentChangeConsidered = false;

    if (IsInAnarchy()
        && GameCore::Context::Globals::GetGame()->GetCurrentGameTurn() >= m_iAnarchyEndTurn.get()) {
        EndAnarchy();
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0x77838837u),
            static_cast<int>(m_pPlayer->GetID()));
        m_bCivicCompletedThisTurn = true;
        SetCurrentGovernment(m_ePostAnarchyGovernment.get());
    }

    GameCore::FixedPoint cultureThisTurn = GetCultureYield();
    cultureThisTurn = cultureThisTurn + m_xCulturalOverflow.get();
    m_xCulturalOverflow = GameCore::FixedPoint(0);
    const auto progressingCivic = GetProgressingCivic();
    if (progressingCivic == GameCore::CivicTypes(-1)) {
        m_bCivicCompletedThisTurn = true;
        m_xCulturalOverflow = cultureThisTurn;
    } else {
        ChangeCulturalProgress(progressingCivic, cultureThisTurn);
    }

    if (GetPlayer().IsMajor()) {
        RecordTourism();
        ApplyTourism();
        DistributeTourists();
        CheckForDominance();
        SetLastTurnTouristsTo(GetTouristsTo());
    }

    if (!m_bCivicCompletedThisTurn.get()) {
        if (m_pPlayer->GetEras().HasDarkAge()
            && GameCore::Game::Eras::Get().GetCurrentEraStartTurn()
                == GameCore::Context::Globals::GetGame()->GetCurrentGameTurn()) {
            m_bCivicCompletedThisTurn = true;
        }
        if (!m_bCivicCompletedThisTurn.get() && m_pPlayer->GetEras().HasGoldenAge()
            && GameCore::Game::Eras::Get().GetCurrentEraStartTurn()
                == GameCore::Context::Globals::GetGame()->GetCurrentGameTurn()) {
            m_bCivicCompletedThisTurn = true;
        }
    }

    ObsoletePolicies();
    CheckGovernmentNotifications();
    GameCore::Reporting::Notification::Send(
        GetPlayer().GetID(), GameCore::Reporting::Notification::Type(0xe1d3d3acu));
    GameCore::Reporting::Event::Send(
        GameCore::Reporting::Event::Type(0x80f1366du),
        static_cast<int>(GetPlayer().GetID()));
}

// Linux XP2 RVA 0x2a73c40
int Culture::GetTurnsLeftOnCurrentCivic() const {
    const auto civic = GetProgressingCivic();
    return civic == CivicTypes::NO_CIVIC ? -1 : GetTurnsLeft(civic);
}

// Linux XP2 RVA 0x2a73d00
int Culture::GetCultureCost(GameCore::CivicTypes eCivic) const {
    const auto index = Types::GetIndex(eCivic);
    return Game::Culture::Get().GetCivicCost(index, false);
}

// Linux XP2 RVA 0x2a79410
int Culture::GetTourismModifier() const {
    const int modifier = m_iTourismModifier.get();
    return modifier < -100 ? -100 : modifier;
}

// Linux XP2 RVA 0x2a803f0
void Culture::EndAnarchy() {
    m_iAnarchyEndTurn = -1;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2a743e0
GameCore::GovernmentTypes GameCore::Player::Culture::GetCurrentGovernment() const { return m_eCurrentGovernment.get(); }

// Linux XP2 RVA 0x2a72100
bool GameCore::Player::Culture::SetCurrentGovernment(GameCore::GovernmentTypes eGovernment) {
    const auto& governments = GameCore::Definitions::GetGovernmentDefinitions();
    const auto* government = governments.At(static_cast<unsigned int>(eGovernment));
    if (!government) return false;

    const auto previousGovernment = m_eCurrentGovernment.get();
    if (m_eCurrentGovernment != GameCore::GovernmentTypes(-1)) {
        GameCore::Context::Globals::GetGame()->GetSignals().OnGovernmentRetracted.Dispatch(
            m_pPlayer.edit(), previousGovernment);
    }
    StorePreviousGovernmentPolicies();
    ClearPolicies(GameCore::GovernmentSlotTypes(-1));
    SetPolicyChangeMade(false);

    if (government->GetTier()) {
        const auto* tier = GameCore::Definitions::GetGovernmentTierDefinitions().Find(
            GameCore::Utilities::MakeHash(government->GetTier()));
        if (tier) {
            m_aLastGovernmentUsed.edit()[tier->GetCollectionIndex()] = eGovernment;
        }
    }

    int iAnarchyTurns = 0;
    if (m_eCurrentGovernment != eGovernment) {
        if (previousGovernment != GameCore::GovernmentTypes(-1)) {
            iAnarchyTurns = GetAnarchyTurns(eGovernment);
        }
        if (iAnarchyTurns > 0) {
            m_eCurrentGovernment = GameCore::GovernmentTypes(-1);
            m_ePostAnarchyGovernment = eGovernment;
            PlaceInAnarchy(iAnarchyTurns);
            GameCore::Context::Globals::GetGame()->GetSignals().OnAnarchyBegins.Dispatch(
                m_pPlayer.get(), eGovernment, previousGovernment, iAnarchyTurns);
            GameCore::Reporting::Event::Send(
                GameCore::Reporting::Event::Type(0x862d3681u),
                static_cast<int>(m_pPlayer->GetID()));
        } else {
            m_eCurrentGovernment = eGovernment;
            m_aiGovernmentUsageCount.edit()[static_cast<unsigned int>(eGovernment)] = 1;
        }
    }

    m_iTurnAdopted = 0;
    if (const auto* game = GameCore::Context::Globals::GetGame()) {
        m_iTurnAdopted = game->GetCurrentGameTurn();
    }

    if (iAnarchyTurns == 0) {
        BuildSlots(eGovernment);
        GameCore::Context::Globals::GetGame()->GetSignals().OnGovernmentEnacted.Dispatch(
            m_pPlayer.edit(), m_eCurrentGovernment.get());
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0x90fb33e4u),
            static_cast<int>(GetPlayer().GetID()), static_cast<int>(m_eCurrentGovernment.get()));
    }
    CheckGovernmentNotifications();
    return true;
}

// Linux XP2 RVA 0x27cb5a0
int GameCore::Player::Culture::GetAnarchyEndTurn() const { return m_iAnarchyEndTurn.get(); }

// Linux XP2 RVA 0x2a75f10
int GameCore::Player::Culture::GetEnactPolicyCost(GameCore::PolicyTypes) const { return 0; }

// Linux XP2 RVA 0x2869d70
int GameCore::Player::Culture::GetAllGreatWorksTourismReplacement() const { return m_iAllGreatWorksTourismModifier.get(); }

namespace GameCore::Player {

// Linux XP2 RVA 0x2a73530
bool Culture::IsPolicyActive(PolicyTypes ePolicy) const {
    const int index = static_cast<int>(ePolicy);
    return static_cast<uint>(index) < m_abPolicyIsInPlace.get().size() && m_abPolicyIsInPlace.get()[index];
}

// Linux XP2 RVA 0x2a76080
bool Culture::IsPolicyBanned(PolicyTypes ePolicy) const {
    const int index = static_cast<int>(ePolicy);
    return static_cast<uint>(index) < m_abPolicyBanned.get().size() && m_abPolicyBanned.get()[index];
}

// Linux XP2 RVA 0x2a76320
bool Culture::HasPolicyBeenEnacted(PolicyTypes ePolicy) const {
    const int index = static_cast<int>(ePolicy);
    return static_cast<uint>(index) < m_abPolicyHasBeenEnacted.get().size() && m_abPolicyHasBeenEnacted.get()[index];
}

// Linux XP2 RVA 0x2036610
int Culture::GetTurnsLeft(CivicTypes eCivic) const {
    return GetTurnsLeft(eCivic, GetCultureYield());
}

// Linux XP2 RVA 0x21d5ae0
bool Culture::GetGovernmentUsageCount(GovernmentTypes eGovernment) const {
    return m_aiGovernmentUsageCount.get()[static_cast<int>(eGovernment)] != 0;
}

// Linux XP2 RVA 0x24217c0
void Culture::ChangeOtherGovernmentIntoleranceMultiplier(int iDelta) {
    const FixedPoint delta(iDelta);
    m_iOtherGovernmentIntoleranceMultiplier += delta;
}

// Linux XP2 RVA 0x2428da0
void Culture::ChangeTourismNationalParksModifier(int iModifier) {
    const FixedPoint delta(iModifier);
    m_xTourismNationalParksModifier += delta;
}

// Linux XP2 RVA 0x2a736e0
GameAttribute Culture::CalculateCultureYield(bool bIncludeSteps) const {
    GameAttribute cultureYield(bIncludeSteps, GameCore::FixedPoint(0), GameCore::FixedPoint(0));
    if (IsInAnarchy()) {
        cultureYield.Base().AddStep("LOC_PLAYER_YIELD_CULTURE_FROM_ANARCHY");
        return cultureYield;
    }

    const GameCore::Player::Cities& kPlayerCities = GetPlayer().GetCities();
    if (kPlayerCities.GetCount() != 0) {
        TrackedValue fromCities(bIncludeSteps, GameCore::FixedPoint(0));
        decltype(kPlayerCities.Begin()) cityIt;
        cityIt = kPlayerCities.Begin();
        for (; cityIt != kPlayerCities.End(); cityIt++) {
            const GameCore::City::Instance& kCity = *cityIt;
            fromCities.AddStep(kCity.GetYield(GameCore::YIELD_CULTURE),
                "LOC_PLAYER_YIELD_CULTURE_FROM_CITY", kCity.GetName());
        }
        cultureYield.Base().AddStep(std::move(fromCities),
            "LOC_PLAYER_YIELD_CULTURE_FROM_CITIES");
    }

    cultureYield.Base().AddStep(GetPlayer().GetReligion().GetYieldFromBeliefs(GameCore::YIELD_CULTURE),
        "LOC_PLAYER_YIELD_CULTURE_FROM_BELIEFS");
    cultureYield.Base().AddStep(GetPlayer().GetInfluence().GetYieldFromGivenTokens(GameCore::YIELD_CULTURE),
        "LOC_PLAYER_YIELD_CULTURE_FROM_TOKENS");
    cultureYield.Base().AddStep(GetPlayer().GetInfluence().GetYieldFromTributaries(GameCore::YIELD_CULTURE),
        "LOC_PLAYER_YIELD_CULTURE_FROM_TRIBUTARIES");
    cultureYield.Base().AddStep(GameCore::FixedPoint(
        GetPlayer().GetDiplomacy().CalculateYieldPerDelegation(GameCore::YIELD_CULTURE)),
        "LOC_PLAYER_YIELD_DELEGATIONS");
    cultureYield.Base().AddStep(GameCore::FixedPoint(
        GetPlayer().GetDiplomacy().CalculateYieldPerEmbassy(GameCore::YIELD_CULTURE)),
        "LOC_PLAYER_YIELD_EMBASSIES");
    cultureYield.Base().AddStep(GetCultureRateChange(),
        "LOC_PLAYER_YIELD_CULTURE_FROM_OTHER");

    cultureYield.Modifier().AddStep(
        GetPlayer().GetInfluence().GetYieldModifierFromTributaries(GameCore::YIELD_CULTURE),
        "LOC_PLAYER_YIELD_CULTURE_MODIFIER_FROM_TRIBUTARIES");
    cultureYield.Modifier().AddStep(
        GetPlayer().GetGreatPeoplePoints().GetYieldModifierFromEarnedGreatPeople(GameCore::YIELD_CULTURE),
        "LOC_PLAYER_YIELD_CULTURE_MODIFIER_FROM_EARNED_GREAT_PEOPLE");
    if (cultureYield.Value() != GameCore::FixedPoint(0)) {
        cultureYield.Modifier().AddStep(
            GameCore::FixedPoint(100) * GetPlayer().GetDiplomacy().GetCultureFromAlliances()
                / cultureYield.Value(),
            "LOC_PLAYER_YIELD_CULTURE_FROM_ALLIANCES");
    }
    return cultureYield;
}

// Linux XP2 RVA 0x2a723d0
FixedPoint Culture::GetCultureYield() const {
    return CalculateCultureYield(false).Value();
}

// Linux XP2 RVA 0x2a72420
CivicTypes Culture::GetProgressingCivic() const {
    const auto& queue = m_kCivicQueue.get();
    return queue.IsEmpty() ? CivicTypes(-1) : *queue.Front();
}

// Linux XP2 RVA 0x2a73680
void Culture::SetPolicyActive(PolicyTypes ePolicy, bool active) {
    const int index = static_cast<int>(ePolicy);
    if (static_cast<uint>(index) < m_abPolicyIsInPlace.get().size()) m_abPolicyIsInPlace.edit()[index] = active;
}

// Linux XP2 RVA 0x2a73c00
bool Culture::IsProgressingCivic(CivicTypes eCivic) const {
    const auto& queue = m_kCivicQueue.get();
    return !queue.IsEmpty() && *queue.Front() == eCivic;
}

// Linux XP2 RVA 0x2a73c60
int Culture::GetTurnsLeft(CivicTypes eCivic, FixedPoint xScrollsPerTurn) const {
    if (eCivic == CivicTypes(-1)) return -1;
    const int cost = GetCultureCost(eCivic);
    FixedPoint progress = GetCulturalProgress(eCivic);
    progress = progress + m_xCulturalOverflow.get();
    return Utilities::ComputeTurnsLeft(cost, progress, xScrollsPerTurn);
}

// Linux XP2 RVA 0x2a743f0
bool Culture::CanChangeGovernment(GovernmentTypes eGovernment) const {
    return Definitions::GetGovernmentDefinitions().At(static_cast<uint>(eGovernment)) &&
           GetCurrentGovernment() != eGovernment && IsGovernmentUnlocked(eGovernment);
}

// Linux XP2 RVA 0x2a74440
bool Culture::IsGovernmentUnlocked(GovernmentTypes eGovernment) const {
    if (HasGovernment(eGovernment)) return true;
    const auto* government = Definitions::GetGovernmentDefinitions().At(static_cast<uint>(eGovernment));
    const auto* civic = government->GetPrereqCivicReference();
    return !civic || HasCivic(CivicTypes(civic->GetCollectionIndex()));
}

// Linux XP2 RVA 0x2a74490
bool Culture::CanChangeGovernmentAtAll() const {
    int any = 0;
    for (const auto* government : Definitions::GetGovernmentDefinitions()) {
        any += CanChangeGovernment(GovernmentTypes(government->GetCollectionIndex()));
    }
    return any != 0;
}

// Linux XP2 RVA 0x2a74880
void Culture::SetPolicyChangeMade(bool bNewValue) {
    auto * game = Context::Globals::GetGame();
    if (bNewValue) m_iTurnLastPolicyChange = game->GetCurrentGameTurn();
    else m_iTurnLastPolicyChange = -1;
}

// Linux XP2 RVA 0x2a748d0
int Culture::GetAnarchyTurns(GovernmentTypes eGovernment) const {
    const uint useCount = GetGovernmentUsageCount(eGovernment);
    if (!useCount) return 0;
    return static_cast<int>(Context::Globals::GetParameters()->GOVERNMENT_BASE_ANARCHY_TURNS() + useCount);
}

// Linux XP2 RVA 0x2a74900
void Culture::PlaceInAnarchy(int iDuration) {
    m_iAnarchyEndTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    m_iAnarchyEndTurn += iDuration;
}

// Linux XP2 RVA 0x2a74de0
int Culture::GetNumPolicySlotsOpen() const {
    if (!GetNumPolicySlots()) return 0;
    int count = 0;
    for (const auto& slot : m_aActivePolicies.get()) count += slot.m_ePolicyType == PolicyTypes(-1);
    return count;
}

// Linux XP2 RVA 0x2a750f0
void Culture::SetGovernmentChangeConsidered(bool bNewValue) {
    if (m_bGovernmentChangeConsidered == bNewValue) return;
    m_bGovernmentChangeConsidered = bNewValue;
    if (bNewValue) Processor::UpdateEndTurnBlockingState(EditPlayer());
}

// Linux XP2 RVA 0x2a75120
int Culture::GetNumPolicySlots() const {
    return GetCurrentGovernment() == GovernmentTypes(-1) ? 0 : static_cast<int>(m_aActivePolicies.get().size());
}

// Linux XP2 RVA 0x2a75150
int Culture::GetNumPolicySlotsSpecificType(GovernmentSlotTypes eGovernmentSlot) const {
    if (GetCurrentGovernment() == GovernmentTypes(-1)) return 0;
    int count = 0;
    for (const auto& slot : m_aActivePolicies.get()) count += slot.m_eSlotType == eGovernmentSlot;
    return count;
}

// Linux XP2 RVA 0x2a751b0
void Culture::SetModifiedPolicySlot(GovernmentSlotTypes eGovSlot, bool bAddSlot) {
    GovernmentSlot slot;
    slot.m_eSlotType = eGovSlot;
    slot.m_ePolicyType = PolicyTypes(-1);
    if (bAddSlot) m_aModifiedSlots.edit().push_back(slot);
    else m_aModifiedRemovedSlots.edit().push_back(slot);
    StorePreviousGovernmentPolicies();
    ClearPolicies(GovernmentSlotTypes(-1));
    BuildSlots(m_eCurrentGovernment.get());
    SetPolicyChangeMade(false);
    SetCivicCompletedThisTurn(true);
}

// Linux XP2 RVA 0x2a75290
void Culture::RemoveModifiedPolicySlot(GovernmentSlotTypes eGovSlot, bool bAddSlot) {
    if (eGovSlot == GovernmentSlotTypes(-1)) return;
    if (bAddSlot) {
        for (auto it = m_aModifiedSlots.edit().begin(); it != m_aModifiedSlots.edit().end(); ++it) {
            if (it->m_eSlotType == eGovSlot) {
                m_aModifiedSlots.edit().erase(it);
                break;
            }
        }
    } else {
        for (auto it = m_aModifiedRemovedSlots.edit().begin(); it != m_aModifiedRemovedSlots.edit().end(); ++it) {
            if (it->m_eSlotType == eGovSlot) {
                m_aModifiedRemovedSlots.edit().erase(it);
                break;
            }
        }
    }
    ClearPolicies(eGovSlot);
    SetCurrentGovernment(m_eCurrentGovernment.get());
}

// Linux XP2 RVA 0x2a75370
void Culture::SetReplacedPolicySlot(GovernmentSlotTypes eReplacedSlot, GovernmentSlotTypes eAddedSlot, bool bReplacesAll) {
    GovernmentSlotReplacement replacement;
    replacement.m_eReplacedSlotType = eReplacedSlot;
    replacement.m_eAddedSlotType = eAddedSlot;
    replacement.m_bReplacesAll = bReplacesAll;
    m_aReplacedSlots.edit().push_back(replacement);
    ClearPolicies(GovernmentSlotTypes(-1));
    if (m_eCurrentGovernment != GovernmentTypes(-1)) SetCurrentGovernment(m_eCurrentGovernment.get());
}

// Linux XP2 RVA 0x2a753e0
void Culture::RemoveReplacedPolicySlot(GovernmentSlotTypes eReplacedSlot, GovernmentSlotTypes eAddedSlot) {
    if (eReplacedSlot == GovernmentSlotTypes(-1) || eAddedSlot == GovernmentSlotTypes(-1)) return;
    ClearPolicies(GovernmentSlotTypes(-1));
    for (auto it = m_aReplacedSlots.edit().begin(); it != m_aReplacedSlots.edit().end();) {
        if (it->m_eReplacedSlotType == eReplacedSlot && it->m_eAddedSlotType == eAddedSlot) it = m_aReplacedSlots.edit().erase(it);
        else ++it;
    }
    if (m_eCurrentGovernment != GovernmentTypes(-1)) SetCurrentGovernment(m_eCurrentGovernment.get());
}

// Linux XP2 RVA 0x2a756f0
int Culture::GetNumPoliciesUnlockedOfType(GovernmentSlotTypes eGovernmentSlot) const {
    int count = 0;
    const auto& policies = Definitions::GetPolicyDefinitions();
    auto it = policies.begin();
    const auto end = policies.end();
    for (; it != end; ++it) {
        if (!IsPolicyUnlocked(PolicyTypes((*it)->GetCollectionIndex()))) continue;
        if ((*it)->GetSlotReference() &&
            GovernmentSlotTypes((*it)->GetSlotReference()->GetCollectionIndex()) == eGovernmentSlot) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2a75b20
bool Culture::HasPolicy(PolicyTypes ePolicy) const {
    const int index = static_cast<int>(ePolicy);
    return index >= 0 && index < static_cast<int>(Definitions::GetPolicyDefinitions().size()) && m_abPolicyUnlocked.get()[index];
}

// Linux XP2 RVA 0x2a75b60
bool Culture::HasGovernment(GovernmentTypes eGovernment) const {
    const int index = static_cast<int>(eGovernment);
    return index >= 0 && index < static_cast<int>(Definitions::GetGovernmentDefinitions().size()) && m_abGovernmentUnlocked.get()[index];
}

// Linux XP2 RVA 0x2a75bc0
void Culture::UnlockPolicy(PolicyTypes ePolicy) {
    const int index = static_cast<int>(ePolicy);
    if (!HasPolicy(ePolicy) && Definitions::GetPolicyDefinitions().At(static_cast<uint>(index))) m_abPolicyUnlocked.edit()[index] = true;
}

// Linux XP2 RVA 0x2a75c10
void Culture::LockPolicy(PolicyTypes ePolicy) {
    const int index = static_cast<int>(ePolicy);
    if (HasPolicy(ePolicy) && Definitions::GetPolicyDefinitions().At(static_cast<uint>(index))) m_abPolicyUnlocked.edit()[index] = false;
}

// Linux XP2 RVA 0x2a75c60
void Culture::UnlockGovernment(GovernmentTypes eGovernment) {
    const int index = static_cast<int>(eGovernment);
    if (!IsGovernmentUnlocked(eGovernment) && Definitions::GetGovernmentDefinitions().At(static_cast<uint>(index))) {
        m_abGovernmentUnlocked.edit()[index] = true;
    }
}

// Linux XP2 RVA 0x2a75dd0
int Culture::GetNumPoliciesUnlocked() const {
    int count = 0;
    for (const auto* policy : Definitions::GetPolicyDefinitions()) {
        count += IsPolicyUnlocked(PolicyTypes(policy->GetCollectionIndex()));
    }
    return count;
}

// Linux XP2 RVA 0x2a75e30
int Culture::GetNumPoliciesEnacted() const {
    int count = 0;
    const auto& enacted = m_abPolicyHasBeenEnacted.get();
    for (auto it = enacted.begin(); it != enacted.end(); ++it) count += *it;
    return count;
}

// Linux XP2 RVA 0x2a75e80
int Culture::GetNumPoliciesEnactedSpecificType(GovernmentSlotTypes eGovernmentSlot) const {
    int count = 0;
    for (const auto& slot : m_aActivePolicies.get()) {
        if (slot.m_ePolicyType == PolicyTypes(-1)) continue;
        const auto* policy = Definitions::GetPolicyDefinitions().Find(static_cast<uint>(slot.m_ePolicyType));
        if (policy && GovernmentSlotTypes(policy->GetSlotReference()->GetCollectionIndex()) == eGovernmentSlot) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2a75f20
PolicyTypes Culture::GetSlotPolicy(int iSlotIndex) const {
    const auto& slots = m_aActivePolicies.get();
    return iSlotIndex < static_cast<int>(slots.size()) ? slots[static_cast<size_t>(iSlotIndex)].m_ePolicyType : PolicyTypes(-1);
}

// Linux XP2 RVA 0x2a75f60
GovernmentSlotTypes Culture::GetSlotType(int iSlotIndex) const {
    const auto& slots = m_aActivePolicies.get();
    return iSlotIndex < static_cast<int>(slots.size()) ? slots[static_cast<size_t>(iSlotIndex)].m_eSlotType : GovernmentSlotTypes(-1);
}

// Linux XP2 RVA 0x2a761f0
void Culture::SetPolicyEnacted(PolicyTypes ePolicy) {
    const int index = static_cast<int>(ePolicy);
    if (static_cast<uint>(index) < m_abPolicyHasBeenEnacted.get().size()) m_abPolicyHasBeenEnacted.edit()[index] = true;
}

// Linux XP2 RVA 0x2a774c0
bool Culture::ChangeCurrentCulturalProgress(FixedPoint xChange) {
    return ChangeCulturalProgress(GetProgressingCivic(), xChange);
}

// Linux XP2 RVA 0x2a77500
int Culture::GetPercentCompleteAllCivics() const {
    const auto& culture = Game::Culture::Get();
    const auto total = culture.GetNumCivics();
    if (!total) return 100;
    uint owned = 0;
    for (auto civic : culture) owned += HasCivic(civic);
    if (owned > total) return 100;
    return static_cast<int>(owned * 100) / static_cast<int>(total);
}

// Linux XP2 RVA 0x2a77590
int Culture::GetNumCivicsCompleted(bool bIncludeRepeatedCivics) const {
    uint count = 0;
    const auto& civics = Definitions::GetCivicDefinitions();
    for (auto it = civics.begin(); it != civics.end(); ++it) {
        const auto* civic = *it;
        count += HasCivic(CivicTypes(civic->GetCollectionIndex()));
    }
    if (bIncludeRepeatedCivics) count += m_iNumCivicsRepeated.get();
    return static_cast<int>(count);
}

// Linux XP2 RVA 0x2a776e0
void Culture::ReverseBoost(CivicTypes eCivic) {
    const auto index = Types::GetIndex(eCivic);
    m_abBoostTriggered.edit()[static_cast<int>(index)] = false;
    SetCulturalProgress(CivicTypes(index), FixedPoint(0));
}

// Linux XP2 RVA 0x2a78350
bool Culture::HasFeaturesModifiedUnlock(FeatureTypes eFeature) const {
    for (const auto& entry : m_aUnlockFeatures.get()) {
        if (entry.m_eFeature == eFeature && GetPlayer().GetCulture().HasCivic(entry.m_eCivic)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2a783c0
CivicTypes Culture::FindFeatureModifiedUnlock(FeatureTypes eFeature) const {
    for (const auto& entry : m_aUnlockFeatures.get()) {
        if (entry.m_eFeature == eFeature) return entry.m_eCivic;
    }
    return CivicTypes(-1);
}

// Linux XP2 RVA 0x2a78410
void Culture::SetFeatureModifiedUnlock(FeatureTypes eFeature, CivicTypes eCivic) {
    FeatureUnlock entry;
    entry.m_eFeature = eFeature;
    entry.m_eCivic = eCivic;
    m_aUnlockFeatures.edit().push_back(entry);
}

// Linux XP2 RVA 0x2a78460
bool Culture::CivicUnlocksGovernment(CivicTypes eCivic) const {
    const auto& governments = Definitions::GetGovernmentDefinitions();
    auto it = governments.begin();
    const auto end = governments.end();
    for (; it != end; ++it) {
        if ((*it)->GetPrereqCivicReference() &&
            CivicTypes((*it)->GetPrereqCivicReference()->GetCollectionIndex()) == eCivic) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2a784d0
bool Culture::PolicyChangeMade() const {
    return Context::Globals::GetGame()->GetCurrentGameTurn() == m_iTurnLastPolicyChange.get();
}

// Linux XP2 RVA 0x2a784f0
bool Culture::GovernmentChangeMade() const {
    return Context::Globals::GetGame()->GetCurrentGameTurn() == GetTurnAdopted();
}

// Linux XP2 RVA 0x2a790d0
void Culture::ChangeTourismOn(PlayerTypes ePlayer, FixedPoint xValue) {
    const int index = static_cast<int>(ePlayer);
    if (static_cast<uint>(index) < 22) m_axTourismOn.edit()[index] = m_axTourismOn.get()[index] + xValue;
}

// Linux XP2 RVA 0x2a79450
FixedPoint Culture::GetTourismOn(PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    if (static_cast<uint>(index) >= 64) return FixedPoint(0);
    if (index >= 22) return FixedPoint(0);
    return m_axTourismOn.get()[index];
}

// Linux XP2 RVA 0x2a79490
void Culture::OnPlayerEraChanged(Instance * player, EraTypes eraType) {
    if (player->GetID() == GetPlayer().GetID()) {
        const int count = m_iNumRandomCivicBoostsOnNewEra.get();
        if (count > 0) GrantRandomBoostsByEra(count, eraType, eraType);
    }
}

// Linux XP2 RVA 0x2a79a80
FixedPoint Culture::GetTourismNationalParksModifier() const {
    FixedPoint result(1);
    const auto* modifier = &m_xTourismNationalParksModifier.get();
    if (*modifier > FixedPoint(0)) result = result * (FixedPoint(100) + *modifier) / FixedPoint(100);
    return result;
}

// Linux XP2 RVA 0x2a7c070
bool Culture::HasSlotForGreatWork(GreatWorkListIndex iIndex, CityID * pCityId, BuildingTypes * pBuilding) const {
    const auto& cities = GetPlayer().GetCities();
    for (auto it = cities.Begin(); it != cities.End(); ++it) {
        if (it->GetBuildings().CanAddGreatWork(iIndex, pBuilding)) {
            if (pCityId) *pCityId = it->GetComponentID();
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2a7c4f0
bool Culture::ReceiveGreatWork(GreatWorkListIndex iIndex) {
    auto& cities = EditPlayer().EditCities();
    for (auto it = cities.Begin(); it != cities.End(); ++it) {
        auto& buildings = it->EditBuildings();
        if (buildings.CanAddGreatWork(iIndex, nullptr)) {
            buildings.AddGreatWork(iIndex);
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2a7c5c0
void Culture::GetGreatWorksInCity(uint cityID, Culture::GreatWorkList & kList) const {
    const auto* city = GetPlayer().GetCities().Find(cityID);
    if (city) city->GetBuildings().GetGreatWorks(kList, GreatWorkObjectTypes(-1));
}

// Linux XP2 RVA 0x2a7c630
int Culture::GetOtherGovernmentIntoleranceModifier(GovernmentTypes GovA, GovernmentTypes GovB) const {
    if (GovA == GovB) return 0;
    const auto& definitions = Definitions::GetGovernmentDefinitions();
    const auto slots = definitions.At(static_cast<uint>(GovA))->GetGovernmentSlotsReference().GetCount();
    return slots == definitions.At(static_cast<uint>(GovB))->GetGovernmentSlotsReference().GetCount()
        ? m_iOtherGovernmentIntoleranceModifier.get() : 0;
}

// Linux XP2 RVA 0x2a7c6a0
void Culture::AddTourismIntoFavor(int iTourism, int iFavor) {
    TourismIntoFavor entry;
    entry.m_iTourism = iTourism;
    entry.m_iFavor = iFavor;
    m_aTourismIntoFavor.edit().push_back(entry);
}

// Linux XP2 RVA 0x2a7c6f0
void Culture::RemoveTourismIntoFavor(int iTourism, int iFavor) {
    auto entries = m_aTourismIntoFavor.get();
    m_aTourismIntoFavor.edit().clear();
    for (const auto& entry : entries) {
        if (entry.m_iTourism != iTourism || entry.m_iFavor != iFavor) m_aTourismIntoFavor.edit().push_back(entry);
    }
}

// Linux XP2 RVA 0x2a7c9a0
int Culture::CalcFavorPerTurnFromCurrentPolicies() const {
    int total = 0;
    const auto& slots = m_aActivePolicies.get();
    for (int i = 0; i < static_cast<int>(slots.size()); ++i) {
        total += GetFavorPerTurnFromPolicy(slots[i].m_ePolicyType);
    }
    return total;
}

// Linux XP2 RVA 0x2b35540
void Culture::ChangeCultureRateChange(FixedPoint xDelta) {
    SetCultureRateChange(GetCultureRateChange() + xDelta);
}

// Linux XP2 RVA 0x2a73d20
FixedPoint Culture::GetCulturalProgress(CivicTypes eCivic) const {
    const auto& values = m_axCulturalProgress.get();
    if (eCivic == CivicTypes(-1) || static_cast<uint>(eCivic) >= values.size() || !Game::Culture::Get().HasCivic(eCivic)) return FixedPoint(0);
    return values[static_cast<int>(Types::GetIndex(eCivic))];
}

// Linux XP2 RVA 0x2a73e70
bool Culture::HasCivic(CivicTypes eCivic) const {
    const auto& values = m_abHasCivic.get();
    if (eCivic == CivicTypes(-1) || static_cast<uint>(eCivic) >= values.size() || !Game::Culture::Get().HasCivic(eCivic)) return false;
    return values[static_cast<int>(Types::GetIndex(eCivic))];
}

// Linux XP2 RVA 0x2a76710
bool Culture::HasBoostBeenTriggered(CivicTypes eCivic) const {
    const auto& values = m_abBoostTriggered.get();
    if (eCivic == CivicTypes(-1) || static_cast<uint>(eCivic) >= values.size() || !Game::Culture::Get().HasCivic(eCivic)) return false;
    return values[static_cast<int>(Types::GetIndex(eCivic))];
}

// Linux XP2 RVA 0x2a78750
void Culture::AddCultureBombTrigger(BuildingTypes eBuilding, bool bCapturesOwnedTiles) {
    CultureBombTrigger row;
    row.m_eBuilding = eBuilding;
    row.m_bCapturesOwnedTerritory = bCapturesOwnedTiles;
    m_aCultureBombTriggers.edit().push_back(row);
}

// Linux XP2 RVA 0x2a78840
void Culture::RemoveCultureBombTrigger(BuildingTypes eBuilding, bool bCapturesOwnedTiles) {
    for (auto it = m_aCultureBombTriggers.edit().begin(); it != m_aCultureBombTriggers.edit().end(); ++it) {
        if (it->m_eBuilding == eBuilding && it->m_bCapturesOwnedTerritory == bCapturesOwnedTiles) {
            m_aCultureBombTriggers.edit().erase(it);
            return;
        }
    }
}

// Linux XP2 RVA 0x2a78a20
bool Culture::IsCultureBombTrigger(BuildingTypes eBuilding, bool * bCapturesOwnedTiles) const {
    bool bOutput = false;
    for (const auto& row : m_aCultureBombTriggers.get()) {
        if (row.m_eBuilding != eBuilding) continue;
        if (!bCapturesOwnedTiles) return true;
        bOutput = true;
        if (row.m_bCapturesOwnedTerritory) {
            *bCapturesOwnedTiles = true;
            return true;
        }
    }
    if (bOutput) *bCapturesOwnedTiles = false;
    return bOutput;
}

// Linux XP2 RVA 0x2a787a0
void Culture::AddCultureBombTrigger(DistrictTypes eDistrict, bool bCapturesOwnedTiles) {
    CultureBombTrigger row;
    row.m_eDistrict = eDistrict;
    row.m_bCapturesOwnedTerritory = bCapturesOwnedTiles;
    m_aCultureBombTriggers.edit().push_back(row);
}

// Linux XP2 RVA 0x2a788e0
void Culture::RemoveCultureBombTrigger(DistrictTypes eDistrict, bool bCapturesOwnedTiles) {
    for (auto it = m_aCultureBombTriggers.edit().begin(); it != m_aCultureBombTriggers.edit().end(); ++it) {
        if (it->m_eDistrict == eDistrict && it->m_bCapturesOwnedTerritory == bCapturesOwnedTiles) {
            m_aCultureBombTriggers.edit().erase(it);
            return;
        }
    }
}

// Linux XP2 RVA 0x2a78aa0
bool Culture::IsCultureBombTrigger(DistrictTypes eDistrict, bool * bCapturesOwnedTiles) const {
    bool bOutput = false;
    for (const auto& row : m_aCultureBombTriggers.get()) {
        if (m_pPlayer->GetDistricts().GetBuildDistrict(row.m_eDistrict) != eDistrict) continue;
        if (!bCapturesOwnedTiles) return true;
        bOutput = true;
        if (row.m_bCapturesOwnedTerritory) {
            *bCapturesOwnedTiles = true;
            return true;
        }
    }
    if (bOutput) *bCapturesOwnedTiles = false;
    return bOutput;
}

// Linux XP2 RVA 0x2a787f0
void Culture::AddCultureBombTrigger(ImprovementTypes eImprovement, bool bCapturesOwnedTiles) {
    CultureBombTrigger row;
    row.m_eImprovement = eImprovement;
    row.m_bCapturesOwnedTerritory = bCapturesOwnedTiles;
    m_aCultureBombTriggers.edit().push_back(row);
}

// Linux XP2 RVA 0x2a78980
void Culture::RemoveCultureBombTrigger(ImprovementTypes eImprovement, bool bCapturesOwnedTiles) {
    for (auto it = m_aCultureBombTriggers.edit().begin(); it != m_aCultureBombTriggers.edit().end(); ++it) {
        if (it->m_eImprovement == eImprovement && it->m_bCapturesOwnedTerritory == bCapturesOwnedTiles) {
            m_aCultureBombTriggers.edit().erase(it);
            return;
        }
    }
}

// Linux XP2 RVA 0x2a78b50
bool Culture::IsCultureBombTrigger(ImprovementTypes eImprovement, bool * bCapturesOwnedTiles) const {
    bool bOutput = false;
    for (const auto& row : m_aCultureBombTriggers.get()) {
        if (row.m_eImprovement != eImprovement) continue;
        if (!bCapturesOwnedTiles) return true;
        bOutput = true;
        if (row.m_bCapturesOwnedTerritory) {
            *bCapturesOwnedTiles = true;
            return true;
        }
    }
    if (bOutput) *bCapturesOwnedTiles = false;
    return bOutput;
}

// Linux XP2 RVA 0x2a7ca10
void Culture::SetFavorPerTurnFromBuilding(BuildingTypes eBuilding, int iFavor) {
    if (eBuilding == BuildingTypes(-1)) return;
    for (auto& row : m_aBuildingFavorList.edit()) {
        if (row.m_eBuilding == eBuilding) {
            row.m_iFavorPerTurn = iFavor;
            return;
        }
    }
    BuildingFavor row;
    row.m_eBuilding = eBuilding;
    row.m_iFavorPerTurn = iFavor;
    m_aBuildingFavorList.edit().push_back(row);
}

// Linux XP2 RVA 0x2a7cab0
int Culture::GetFavorPerTurnFromBuilding(BuildingTypes eBuilding) const {
    if (eBuilding == BuildingTypes(-1)) return 0;
    for (const auto& row : m_aBuildingFavorList.get()) {
        if (row.m_eBuilding == eBuilding) return row.m_iFavorPerTurn;
    }
    return 0;
}

// Linux XP2 RVA 0x2a7c890
void Culture::SetFavorPerTurnFromPolicy(PolicyTypes ePolicy, int iFavor) {
    if (ePolicy == PolicyTypes(-1)) return;
    for (auto& row : m_aPolicyFavorList.edit()) {
        if (row.m_ePolicy == ePolicy) {
            row.m_iFavorPerTurn = iFavor;
            return;
        }
    }
    PolicyFavor row;
    row.m_ePolicy = ePolicy;
    row.m_iFavorPerTurn = iFavor;
    m_aPolicyFavorList.edit().push_back(row);
}

// Linux XP2 RVA 0x2a7c930
int Culture::GetFavorPerTurnFromPolicy(PolicyTypes ePolicy) const {
    if (ePolicy == PolicyTypes(-1)) return 0;
    for (const auto& row : m_aPolicyFavorList.get()) {
        if (row.m_ePolicy == ePolicy) return row.m_iFavorPerTurn;
    }
    return 0;
}

// Linux XP2 RVA 0x2a7cc60
void Culture::SetGreatWorkObjectTourismModifier(GreatWorkObjectTypes eGreatWorkObjectType, int iMod) {
    if (eGreatWorkObjectType == GreatWorkObjectTypes(-1)) return;
    for (auto& row : m_aGreatWorkObjectTourismModifiers.edit()) {
        if (row.m_eGreatWorkObjectType == eGreatWorkObjectType) {
            row.m_iTourismMod = iMod;
            return;
        }
    }
}

// Linux XP2 RVA 0x2a7ccc0
void Culture::ChangeGreatWorkObjectTourismModifier(GreatWorkObjectTypes eGreatWorkObjectType, int iModDelta) {
    if (eGreatWorkObjectType == GreatWorkObjectTypes(-1)) return;
    for (auto& row : m_aGreatWorkObjectTourismModifiers.edit()) {
        if (row.m_eGreatWorkObjectType == eGreatWorkObjectType) {
            row.m_iTourismMod = static_cast<int>(static_cast<uint>(row.m_iTourismMod) + iModDelta);
            return;
        }
    }
}

// Linux XP2 RVA 0x2a7cd90
void Culture::SetGreatWorkObjectNoTourism(GreatWorkObjectTypes eGreatWorkObjectType, bool bNoTourism) {
    if (eGreatWorkObjectType == GreatWorkObjectTypes(-1)) return;
    for (auto& row : m_aGreatWorkObjectTourismModifiers.edit()) {
        if (row.m_eGreatWorkObjectType == eGreatWorkObjectType) {
            row.m_bNoTourism = bNoTourism;
            return;
        }
    }
}

// Linux XP2 RVA 0x2a7cd20
int Culture::GetGreatWorkObjectTourismModifier(GreatWorkObjectTypes eGreatWorkObjectType) const {
    if (eGreatWorkObjectType == GreatWorkObjectTypes(-1)) return 0;
    for (const auto& row : m_aGreatWorkObjectTourismModifiers.get()) {
        if (row.m_eGreatWorkObjectType == eGreatWorkObjectType) return row.m_iTourismMod;
    }
    return 0;
}

// Linux XP2 RVA 0x2a7cdf0
bool Culture::GetGreatWorkObjectNoTourism(GreatWorkObjectTypes eGreatWorkObjectType) const {
    if (eGreatWorkObjectType == GreatWorkObjectTypes(-1)) return false;
    for (const auto& row : m_aGreatWorkObjectTourismModifiers.get()) {
        if (row.m_eGreatWorkObjectType == eGreatWorkObjectType) return row.m_bNoTourism;
    }
    return false;
}

namespace Detail {

int TouristsAt(const eastl::vector<TourismLocation>& locations, int iPlotIndex) {
    for (const auto& location : locations) {
        if (location.m_iPlotIndex == iPlotIndex)
            return location.m_aTouristCounts.size() ? location.m_aTouristCounts[0].m_iTouristCount : 0;
    }
    return 0;
}

} // namespace Detail

// Linux XP2 RVA 0x2a79df0
int Culture::GetTouristsAt(int iPlotIndex) const {
    const auto& locations = m_aTourismLocations.get();
    const auto found = eastl::find_if(locations.begin(), locations.end(), [&iPlotIndex](TourismLocation entry) {
        return entry.m_iPlotIndex == iPlotIndex;
    });
    return found != locations.end() && found->m_aTouristCounts.size()
        ? found->m_aTouristCounts[0].m_iTouristCount : 0;
}

// Linux XP2 RVA 0x2a79c70
void Culture::AddTourismAtPlot(int plot, int tourism) {
    const unsigned percent = 100u + GetPlayer().GetCulture().GetTourismModifier();
    const int amount = static_cast<int>(percent * tourism) / 100;
    auto first = m_aTourismLocations.edit().begin();
    auto last = m_aTourismLocations.edit().end();
    auto found = eastl::find_if(first, last, [&plot](TourismLocation entry) {
        return entry.m_iPlotIndex == plot;
    });
    if (found == m_aTourismLocations.edit().end()) {
        TourismLocation entry;
        entry.m_iPlotIndex = plot;
        entry.m_iLifetimeTourism = amount;
        entry.m_aTouristCounts.clear();
        m_aTourismLocations.edit().push_back(entry);
    } else {
        found->m_iLifetimeTourism = static_cast<int>(static_cast<unsigned>(found->m_iLifetimeTourism) + amount);
    }
}

// Linux XP2 RVA 0x2a78050
bool Culture::HasCivicsFor(BuildingTypes type) const {
    const auto& civics = Definitions::GetCivicDefinitions();
    const auto* row = Definitions::GetBuildingDefinitions().At(static_cast<unsigned>(type));
    bool allowed = row != nullptr;
    if (allowed && row->GetPrereqCivic()) {
        const auto hash = Utilities::MakeHash(row->GetPrereqCivic());
        auto found = std::find_if(civics.begin(), civics.end(), [&hash](const Definition::Civic* const& civic) {
            return civic->GetTypeHash() == hash;
        });
        allowed = found == civics.end() || HasCivic(CivicTypes((*found)->GetCollectionIndex()));
    }
    return allowed;
}

// Linux XP2 RVA 0x2a78250
bool Culture::HasCivicsFor(DistrictTypes type) const {
    const auto& civics = Definitions::GetCivicDefinitions();
    const auto* row = Definitions::GetDistrictDefinitions().At(static_cast<unsigned>(type));
    bool allowed = row != nullptr;
    if (allowed && row->GetPrereqCivic()) {
        const auto hash = Utilities::MakeHash(row->GetPrereqCivic());
        auto found = std::find_if(civics.begin(), civics.end(), [&hash](const Definition::Civic* const& civic) {
            return civic->GetTypeHash() == hash;
        });
        allowed = found == civics.end() || HasCivic(CivicTypes((*found)->GetCollectionIndex()));
    }
    return allowed;
}

// Linux XP2 RVA 0x2a73140
void Culture::ObsoletePolicies() {
    auto* pGame = GameCore::Context::Globals::GetGame();
    const bool hasDarkAge = m_pPlayer->GetEras().HasDarkAge();
    const bool hasGoldenAge = m_pPlayer->GetEras().HasGoldenAge();
    const auto& policyDefinitions = GameCore::Definitions::GetPolicyDefinitions();
    const auto& policyXP1Definitions = GameCore::Definitions::GetPolicy_XP1Definitions();
    const auto& eraDefinitions = GameCore::Definitions::GetEraDefinitions();
    for (int slotIndex = 0; slotIndex < static_cast<int>(m_aActivePolicies.get().size()); ++slotIndex) {
        const auto ePolicy = m_aActivePolicies.get()[static_cast<size_t>(slotIndex)].m_ePolicyType;
        if (ePolicy == GameCore::PolicyTypes(-1)) continue;
        if (!IsPolicyActive(ePolicy)) continue;
        if (IsPolicyObsolete(ePolicy)) {
            SetPolicyActive(ePolicy, false);
            m_aActivePolicies.edit()[static_cast<size_t>(slotIndex)].m_ePolicyType =
                GameCore::PolicyTypes(-1);
            pGame->GetSignals().OnPolicyObsoleted.Dispatch(
                m_pPlayer.edit(), ePolicy);
            GameCore::Reporting::Event::Send(
                GameCore::Reporting::Event::Type(0xd127ff37u),
                static_cast<int>(GetPlayer().GetID()), static_cast<int>(ePolicy));
        }
        const auto* policy = policyDefinitions.At(static_cast<unsigned int>(ePolicy));
        const auto* policyXP1 = policyXP1Definitions.Find(policy->GetPolicyTypeHash());
        if (!policyXP1) continue;
        if ((policyXP1->IsRequiresDarkAge() && !hasDarkAge
                && !static_cast<bool>(m_pPlayer->GetDynamicProperties().GetVariant(0x45c5bd3eu)))
            || (policyXP1->IsRequiresGoldenAge() && !hasGoldenAge)) {
            SetPolicyActive(ePolicy, false);
            m_aActivePolicies.edit()[static_cast<size_t>(slotIndex)].m_ePolicyType =
                GameCore::PolicyTypes(-1);
            pGame->GetSignals().OnPolicyObsoleted.Dispatch(
                m_pPlayer.edit(), ePolicy);
            GameCore::Reporting::Event::Send(
                GameCore::Reporting::Event::Type(0xd127ff37u),
                static_cast<int>(GetPlayer().GetID()), static_cast<int>(ePolicy));
        }
        if (policyXP1->GetMaximumGameEraReference()) {
            const auto* currentEra = eraDefinitions.Find(
                static_cast<unsigned int>(GameCore::Game::Eras::Get().GetCurrentEra()));
            if (currentEra && policyXP1->GetMaximumGameEraReference()->GetChronologyIndex()
                    < currentEra->GetChronologyIndex()) {
                SetPolicyActive(ePolicy, false);
                m_aActivePolicies.edit()[static_cast<size_t>(slotIndex)].m_ePolicyType =
                    GameCore::PolicyTypes(-1);
                pGame->GetSignals().OnPolicyObsoleted.Dispatch(
                    m_pPlayer.edit(), ePolicy);
                GameCore::Reporting::Event::Send(
                    GameCore::Reporting::Event::Type(0xd127ff37u),
                    static_cast<int>(GetPlayer().GetID()), static_cast<int>(ePolicy));
            }
        }
    }
}

// Linux XP2 RVA 0x2a73ed0
void Culture::SetProgressingCivic(GameCore::CivicTypes eCivic, InsertMode eWhere) {
    const auto eCivicIndex = GameCore::Types::GetIndex(eCivic);
    const auto* civic = GameCore::Definitions::GetCivicDefinitions().At(
        static_cast<unsigned int>(eCivicIndex));
    if (!civic || !GameCore::Game::Culture::Get().HasCivic(eCivicIndex)) return;

    const bool bCanSetProgressing = !HasCivic(eCivicIndex) || civic->IsRepeatable();
    bool bFrontChanged = false;
    bool bQueueChanged = false;
    if (eWhere == APPEND) {
        if (!bCanSetProgressing || m_kCivicQueue.get().Contains(eCivic)) return;
        m_kCivicQueue.edit().PushBack(eCivic);
        bQueueChanged = true;
        bFrontChanged = m_kCivicQueue.get().GetSize() == 1;
    } else if (eWhere == PREPEND) {
        const auto& queue = m_kCivicQueue.get();
        const int iSize = queue.GetSize();
        if (iSize == 0) {
            m_kCivicQueue.edit().PushFront(eCivic);
        } else if (*queue.GetAt(0) == eCivic) {
            if (iSize == 1) return;
            m_kCivicQueue.edit().Clear();
            m_kCivicQueue.edit().PushBack(eCivic);
        } else {
            if (!bCanSetProgressing) return;
            m_kCivicQueue.edit().RemoveByValue(eCivic);
            m_kCivicQueue.edit().PushFront(eCivic);
        }
        bFrontChanged = true;
        bQueueChanged = true;
    } else if (eWhere == EXCLUSIVE) {
        const auto& queue = m_kCivicQueue.get();
        if (queue.IsEmpty()) {
            if (!bCanSetProgressing) return;
            m_kCivicQueue.edit().PushBack(eCivic);
        } else if (*queue.GetAt(0) == eCivic) {
            if (queue.GetSize() == 1) return;
            m_kCivicQueue.edit().Clear();
            m_kCivicQueue.edit().PushBack(eCivic);
        } else {
            if (!bCanSetProgressing) return;
            m_kCivicQueue.edit().Clear();
            m_kCivicQueue.edit().PushBack(eCivic);
        }
        bFrontChanged = true;
        bQueueChanged = true;
    } else {
        return;
    }

    if (bFrontChanged) {
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0xc5613042u),
            static_cast<int>(GetPlayer().GetID()), static_cast<int>(eCivic));
    }
    if (bQueueChanged) {
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0xac2769a3u), static_cast<int>(GetPlayer().GetID()));
    }
}

// Linux XP2 RVA 0x2a74130
void Culture::SetProgressingCivic(const CivicQueue& kCivics, InsertMode eWhere) {
    bool bFrontChanged = false;
    if (eWhere == APPEND) {
        const auto& current = m_kCivicQueue.get();
        if (!(kCivics != current)) return;
        if (current.GetSize()) static_cast<void>(current.GetAt(0));
        CivicQueue civicsList;
        civicsList.PushBack(kCivics);
        civicsList.Remove(current);
        m_kCivicQueue.edit().PushBack(civicsList);
        if (m_kCivicQueue.get().GetSize())
            static_cast<void>(m_kCivicQueue.get().GetAt(0));
        bFrontChanged = true;
    } else if (eWhere == PREPEND) {
        const auto& current = m_kCivicQueue.get();
        if (!(kCivics != current)) return;
        const GameCore::CivicTypes ePrevFront = current.GetSize()
            ? *current.GetAt(0) : GameCore::CivicTypes(-1);
        m_kCivicQueue.edit().Remove(kCivics);
        m_kCivicQueue.edit().PushFront(kCivics);
        const GameCore::CivicTypes eNewFront = m_kCivicQueue.get().GetSize()
            ? *m_kCivicQueue.get().GetAt(0) : GameCore::CivicTypes(-1);
        bFrontChanged = ePrevFront != eNewFront;
    } else if (eWhere == EXCLUSIVE) {
        const auto& current = m_kCivicQueue.get();
        if (!(kCivics != current)) return;
        const uint currentSize = current.GetSize();
        const uint civicSize = kCivics.GetSize();
        if (!currentSize) {
            bFrontChanged = civicSize != 0;
        } else if (!civicSize) {
            bFrontChanged = false;
        } else {
            bFrontChanged = *kCivics.GetAt(0) != *current.GetAt(0);
        }
        m_kCivicQueue.edit().Clear();
        m_kCivicQueue.edit().PushBack(kCivics);
    } else {
        return;
    }

    if (bFrontChanged) {
        const auto& queue = m_kCivicQueue.get();
        const GameCore::CivicTypes eNewFront = queue.GetSize()
            ? *queue.GetAt(0) : GameCore::CivicTypes(-1);
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0xc5613042u),
            static_cast<int>(GetPlayer().GetID()), static_cast<int>(eNewFront));
    }
    GameCore::Reporting::Event::Send(
        GameCore::Reporting::Event::Type(0xac2769a3u), static_cast<int>(GetPlayer().GetID()));
}

// Linux XP2 RVA 0x2a754b0
bool Culture::CanFillAllPolicySlots() const {
    struct PolicySlotFillInfo {
        GameCore::GovernmentSlotTypes eSlotType;
        bool bAllowsAnyPolicy;
        int iNumSlots;
        int iNumUnlocked;
    };

    eastl::fixed_vector<PolicySlotFillInfo, 6, true, eastl::allocator> fillInfos;
    const auto& governmentSlots = GameCore::Definitions::GetGovernmentSlotDefinitions();
    for (const auto* slotInfo : governmentSlots) {
        if (!slotInfo) continue;
        PolicySlotFillInfo fillInfo;
        fillInfo.eSlotType = static_cast<GameCore::GovernmentSlotTypes>(
            slotInfo->GetCollectionIndex());
        fillInfo.bAllowsAnyPolicy = slotInfo->IsAllowsAnyPolicy();
        fillInfo.iNumSlots = GetNumPolicySlotsSpecificType(fillInfo.eSlotType);
        fillInfo.iNumUnlocked = GetNumPoliciesUnlockedOfType(fillInfo.eSlotType);
        fillInfos.push_back(fillInfo);
    }

    auto fillInfo = fillInfos.begin();
    const auto fillInfoEnd = fillInfos.end();
    for (; fillInfo != fillInfoEnd; ++fillInfo) {
        auto& currentInfo = *fillInfo;
        if (currentInfo.bAllowsAnyPolicy || currentInfo.iNumSlots <= 0) continue;
        int iNumToAssign = currentInfo.iNumUnlocked;
        if (currentInfo.iNumSlots < iNumToAssign)
            iNumToAssign = currentInfo.iNumSlots;
        currentInfo.iNumUnlocked -= iNumToAssign;
        currentInfo.iNumSlots -= iNumToAssign;
    }
    for (auto& fillInfo : fillInfos) {
        if (!fillInfo.bAllowsAnyPolicy || fillInfo.iNumSlots <= 0) continue;
        for (auto& availableInfo : fillInfos) {
            const int iNumToAssign = std::min(fillInfo.iNumSlots, availableInfo.iNumUnlocked);
            availableInfo.iNumUnlocked -= iNumToAssign;
            fillInfo.iNumSlots -= iNumToAssign;
            if (fillInfo.iNumSlots == 0) break;
        }
    }
    for (const auto& fillInfo : fillInfos)
        if (fillInfo.iNumSlots > 0) return false;
    return true;
}

// Linux XP2 RVA 0x2a79f20
int Culture::GetTourismAt(int iPlotIndex, Localization::String * pkDetailsString) const {
    bool bOutputtingString = pkDetailsString != nullptr;
    Localization::String szTitleString("");
    Localization::String szTourismInfoString("");
    int iReturnValue;
    const GameCore::PlotCoord kLocation =
        GameCore::Context::Globals::GetMap()->GetPlot(iPlotIndex)->GetLocation();
    const GameCore::Map::Plot::Instance * pkPlot =
        GameCore::Context::Globals::GetMap()->GetPlot(iPlotIndex);
    if (pkPlot->GetOwner() == GameCore::PlayerTypes(-1)) return 0;

    GameCore::Player::Instance & kPlayer =
        GameCore::Context::Globals::GetPlayer(pkPlot->GetOwner());
    const int iModifier = GetTourismModifier();
    const GameCore::DistrictTypes eDistrict = pkPlot->GetCityAttributes().GetDistrictType();
    const GameCore::ImprovementTypes eImprovement = pkPlot->GetImprovementType();
    const GameCore::FeatureTypes eFeature = pkPlot->GetFeatureType();

    if (eDistrict != GameCore::DistrictTypes(-1)) {
        iReturnValue = 0;
        const GameCore::City::Instance * pkCityInstance = GameCore::City::CManager::GetCity(
            pkPlot->GetCityAttributes().GetOwningCity());
        if (pkCityInstance) {
            const GameCore::District::Instance * pkDistrict =
                pkCityInstance->GetDistricts().GetDistrictAt(kLocation);
            if (pkDistrict) {
                ::Types::Vector<GameCore::BuildingTypes, ::Types::LinearAlloc::Default<1, 0> > aBldgs;
                pkCityInstance->GetBuildings().GetBuildingsAtLocation(iPlotIndex, aBldgs);
                if (GameCore::Definitions::GetDistrictDefinitions().At(
                        static_cast<unsigned int>(eDistrict))->IsInternalOnly()
                    && aBldgs.size() > 0) {
                    const GameCore::BuildingTypes eBuilding = aBldgs[0];
                    {
                        const auto lookup = Localization::Lookup("LOC_TOURISM_LENS_TITLE");
                        szTitleString = lookup;
                    }
                    szTitleString << GameCore::Definitions::GetBuildingDefinitions().At(
                        static_cast<unsigned int>(eBuilding))->GetName();
                    {
                        const auto lookup = Localization::Lookup("LOC_TOURISM_LENS_WONDER_TOOLTIP");
                        szTourismInfoString = lookup;
                    }
                } else {
                    {
                        const auto lookup = Localization::Lookup("LOC_TOURISM_LENS_TITLE");
                        szTitleString = lookup;
                    }
                    szTitleString << pkDistrict->GetName();
                    {
                        const auto lookup = Localization::Lookup("LOC_TOURISM_LENS_DISTRICT_TOOLTIP");
                        szTourismInfoString = lookup;
                    }
                }

                const auto * pkDistrictDefinition = GameCore::Definitions::GetDistrictDefinitions().At(
                    static_cast<unsigned int>(eDistrict));
                if (pkDistrictDefinition->IsAllowsHolyCity()) {
                    GameCore::City::Instance * pkHolyCity = kPlayer.GetReligion().GetHolyCity();
                    if (pkHolyCity && pkHolyCity->GetID() == pkCityInstance->GetID()) {
                        GameCore::Game::ReligionData * pkReligion =
                            kPlayer.GetReligion().GetReligionCreated();
                        if (pkReligion) {
                            const int iHolyCityTourism =
                                GameCore::Context::Globals::GetParameters()->TOURISM_FROM_HOLY_CITY();
                            Localization::String szTemp(szTourismInfoString);
                            {
                                const auto lookup = Localization::Lookup(
                                    "LOC_TOURISM_LENS_HOLY_CITY_LINE_TOOLTIP");
                                szTourismInfoString = lookup;
                            }
                            szTourismInfoString << szTemp;
                            szTourismInfoString << pkReligion->GetName().c_str();
                            const int iTourism = iHolyCityTourism * (100 + iModifier) / 100;
                            szTourismInfoString << iTourism;
                            iReturnValue += iTourism;
                        }
                    }
                }

                int iDistrictTourism = pkDistrict->GetTourismChange();
                if (iDistrictTourism > 0) {
                    Localization::String szTemp(szTourismInfoString);
                    {
                        const auto lookup = Localization::Lookup(
                            "LOC_TOURISM_LENS_GREAT_PEOPLE_LINE_TOOLTIP");
                        szTourismInfoString = lookup;
                    }
                    szTourismInfoString << szTemp;
                    iDistrictTourism = iDistrictTourism * (100 + iModifier) / 100;
                    szTourismInfoString << iDistrictTourism;
                    iReturnValue += iDistrictTourism;
                }

                int iDistrictYieldTourism =
                    pkDistrict->GetAllCalculatedTourismAdjacencyYieldModifier();
                if (iDistrictYieldTourism > 0) {
                    Localization::String szTemp(szTourismInfoString);
                    {
                        const auto lookup = Localization::Lookup(
                            "LOC_TOURISM_LENS_DISTRICT_YIELDS_TOOLTIP");
                        szTourismInfoString = lookup;
                    }
                    szTourismInfoString << szTemp;
                    iDistrictYieldTourism = iDistrictYieldTourism * (100 + iModifier) / 100;
                    szTourismInfoString << iDistrictYieldTourism;
                    iReturnValue += iDistrictYieldTourism;
                }

                if (GameCore::Definitions::GetDistrictDefinitions().At(
                        static_cast<unsigned int>(eDistrict))->IsInternalOnly()
                    && aBldgs.size() > 0) {
                    int iWonderTourism =
                        pkCityInstance->GetBuildings().GetTourismFromOneWonder(aBldgs[0]);
                    if (iWonderTourism > 0) {
                        Localization::String szTemp(szTourismInfoString);
                        {
                            const auto lookup = Localization::Lookup("LOC_TOURISM_LENS_WONDER_LINE_TOOLTIP");
                            szTourismInfoString = lookup;
                        }
                        szTourismInfoString << szTemp;
                        iWonderTourism = iWonderTourism * (100 + iModifier) / 100;
                        szTourismInfoString << iWonderTourism;
                        iReturnValue += iWonderTourism;
                    }
                }

                for (GameCore::BuildingTypes eBuilding : aBldgs) {
                    int iTourism =
                        pkCityInstance->GetBuildings().GetBuildingTourismFromGreatWorks(true, eBuilding)
                        + pkCityInstance->GetBuildings().GetBuildingTourismFromGreatWorks(false, eBuilding);
                    if (iTourism <= 0) continue;
                    Localization::String szTemp(szTourismInfoString);
                    {
                        const auto lookup = Localization::Lookup("LOC_TOURISM_LENS_GREAT_WORK_LINE_TOOLTIP");
                        szTourismInfoString = lookup;
                    }
                    szTourismInfoString << szTemp;
                    szTourismInfoString << GameCore::Definitions::GetBuildingDefinitions().At(
                        static_cast<unsigned int>(eBuilding))->GetName();
                    iTourism = iTourism * (100 + iModifier) / 100;
                    szTourismInfoString << iTourism;
                    iReturnValue += iTourism;
                }
            }
        }
    } else if (eImprovement != GameCore::ImprovementTypes(-1)) {
        iReturnValue = 0;
        const auto & kImprovementInfo = GameCore::Definitions::GetImprovementDefinitions();
        const auto & kTourismInfo = GameCore::Definitions::GetImprovement_TourismDefinitions();
        const auto * pkImprovementTourism = kTourismInfo.Find(
            kImprovementInfo.At(static_cast<unsigned int>(eImprovement))->GetTypeHash());
        if (pkImprovementTourism
            && (!pkImprovementTourism->GetPrereqCivicReference()
                || kPlayer.GetCulture().HasCivic(GameCore::CivicTypes(
                    pkImprovementTourism->GetPrereqCivicReference()->GetCollectionIndex())))) {
            if (!pkImprovementTourism->GetPrereqTechReference()
                || kPlayer.GetTechs().HasTech(GameCore::TechTypes(
                    pkImprovementTourism->GetPrereqTechReference()->GetCollectionIndex()))) {
                const GameCore::TourismSourceTypes eTourismType =
                    GameCore::Definition::Utility::NameToTourismSourceType(
                        pkImprovementTourism->GetTourismSourceHash());
                const GameCore::City::Instance * pkCityInstance = GameCore::City::CManager::GetCity(
                    pkPlot->GetCityAttributes().GetOwningCity());
                if (pkCityInstance) {
                    iReturnValue = pkCityInstance->GetCulture().GetTourismFromImprovementOnPlot(
                        eTourismType, pkPlot,
                        pkCityInstance->GetCulture().GetImprovementTourismModifier(eImprovement));
                    iReturnValue = iReturnValue * (100 + iModifier) / 100;
                    if (bOutputtingString) {
                        {
                            const auto lookup = Localization::Lookup("LOC_TOURISM_LENS_TITLE");
                            szTitleString = lookup;
                        }
                        szTitleString << kImprovementInfo.At(
                            static_cast<unsigned int>(eImprovement))->GetName();
                        if (eTourismType == GameCore::TourismSourceTypes::TOURISMSOURCE_CULTURE) {
                            {
                                const auto lookup = Localization::Lookup(
                                    "LOC_TOURISM_LENS_IMPROVEMENT_CULTURE_TOOLTIP");
                                szTourismInfoString = lookup;
                            }
                            szTourismInfoString << iReturnValue;
                        } else if (eTourismType == GameCore::TourismSourceTypes::TOURISMSOURCE_APPEAL) {
                            const auto * pkImprovement = kImprovementInfo.Find(
                                static_cast<unsigned int>(eImprovement));
                            if (pkImprovement) {
                                {
                                    const auto lookup = Localization::Lookup(
                                        "LOC_TOURISM_LENS_IMPROVEMENT_APPEAL_TOOLTIP");
                                    szTourismInfoString = lookup;
                                }
                                szTourismInfoString << pkImprovement->GetName();
                                szTourismInfoString << iReturnValue;
                            }
                        } else {
                            {
                                const auto lookup = Localization::Lookup(
                                    "LOC_TOURISM_LENS_IMPROVEMENT_OTHER_TOOLTIP");
                                szTourismInfoString = lookup;
                            }
                            szTourismInfoString << iReturnValue;
                        }
                    }
                }
            }
        }
    } else if (eFeature != GameCore::FeatureTypes(-1)) {
        iReturnValue = 0;
        const auto & kFeatureInfo = GameCore::Definitions::GetFeatureDefinitions();
        const GameCore::City::Instance * pkCityInstance = GameCore::City::CManager::GetCity(
            pkPlot->GetCityAttributes().GetOwningCity());
        if (pkCityInstance) {
            iReturnValue = pkCityInstance->GetCulture().GetTourismPerFeature();
            if (bOutputtingString) {
                {
                    const auto lookup = Localization::Lookup("LOC_TOURISM_LENS_TITLE");
                    szTitleString = lookup;
                }
                szTitleString << kFeatureInfo.At(static_cast<unsigned int>(eFeature))->GetName();
                {
                    const auto lookup = Localization::Lookup("LOC_TOURISM_LENS_FEATURE_APPEAL_TOOLTIP");
                    szTourismInfoString = lookup;
                }
                szTourismInfoString << iReturnValue;
            }
        }
    } else {
        iReturnValue = 0;
    }

    const GameCore::Game::ParkData * pkPark =
        GameCore::Game::NationalParks::Get().GetAtLocation(kLocation);
    if (pkPark && pkPark->m_aPlotIndices.size() > 0
        && pkPark->m_aPlotIndices[0] == iPlotIndex) {
        int iTourism = GameCore::Game::NationalParks::Get().GetTourismFromParkAt(iPlotIndex);
        iTourism = iTourism * (100 + iModifier) / 100;
        iReturnValue += iTourism;
        if (bOutputtingString) {
            {
                const auto lookup = Localization::Lookup("LOC_TOURISM_LENS_TITLE");
                szTitleString = lookup;
            }
            szTitleString << pkPark->GetName().c_str();
            {
                const auto lookup = Localization::Lookup("LOC_TOURISM_LENS_PARK_TOOLTIP");
                szTourismInfoString = lookup;
            }
            szTourismInfoString << iTourism;
        }
    }

    const GameCore::City::Instance * pkCityInstance = GameCore::City::CManager::GetCity(
        pkPlot->GetCityAttributes().GetOwningCity());
    if (pkCityInstance) {
        const int iPower = pkCityInstance->GetPower().GetFreePowerAtPlot(kLocation).AsInt();
        if (iPower > 0) {
            const int iGreenTourismModifier =
                pkCityInstance->GetCulture().GetTourismFromGreenEnergyModifier();
            if (iGreenTourismModifier > 0) {
                int iTourism = (iPower * 100 + iGreenTourismModifier) / 100;
                iTourism = iTourism * (100 + iModifier) / 100;
                iReturnValue += iTourism;
                if (bOutputtingString) {
                    {
                        const auto lookup = Localization::Lookup("LOC_TOURISM_LENS_GREEN_ENERGY_TOOLTIP");
                        szTourismInfoString = lookup;
                    }
                    szTourismInfoString << iTourism;
                }
            }
        }
    }

    if (bOutputtingString && iReturnValue > 0) {
        const GameCore::City::Instance * pkCity = GameCore::City::CManager::GetCity(
            pkPlot->GetCityAttributes().GetOwningCity());
        if (pkCity) {
            if (pkCity->GetCulture().GetMinEraEnhancedTourism() != GameCore::EraTypes(-1)) {
                const auto * const pkMinEraInfo = GameCore::Definitions::GetEraDefinitions().At(
                    static_cast<unsigned int>(pkCity->GetCulture().GetMinEraEnhancedTourism()));
                if (pkMinEraInfo) {
                    Localization::String szTemp(szTourismInfoString);
                    {
                        const auto lookup = Localization::Lookup("LOC_TOURISM_LENS_ERA_TOOLTIP");
                        szTourismInfoString = lookup;
                    }
                    szTourismInfoString << szTemp;
                    szTourismInfoString << pkCity->GetCulture().GetEnhancedTourismModifier();
                    szTourismInfoString << pkMinEraInfo->GetName();

                    ::String::Basic szCivList(
                        Localization::Lookup("LOC_TOURISM_LENS_NO_CIVS_ELIGIBLE").toUTF8());
                    bool bFirst = true;
                    const auto & aliveMajors = GameCore::Player::Manager::GetInstance().GetAliveMajors();
                    for (GameCore::Player::Instance * const & majorCiv : aliveMajors) {
                        if (majorCiv->GetID() == kPlayer.GetID()) continue;
                        const auto * const pkMajorCivEraInfo = GameCore::Definitions::GetEraDefinitions().At(
                            static_cast<unsigned int>(majorCiv->GetEras().GetEra()));
                        if (!pkMajorCivEraInfo
                            || pkMajorCivEraInfo->GetChronologyIndex()
                                < pkMinEraInfo->GetChronologyIndex()) {
                            continue;
                        }
                        if (bFirst) {
                            szCivList = "";
                            bFirst = false;
                        } else {
                            szCivList += ", ";
                        }
                        const char * pszDescription =
                            majorCiv->GetConfiguration().GetCivilizationShortDescription();
                        Localization::String szDescription = Localization::Lookup(pszDescription);
                        const char * szUtf8 = szDescription.toUTF8();
                        szCivList += szUtf8;
                    }
                    szTourismInfoString << szCivList.c_str();
                }
            }
        }
    }

    if (bOutputtingString) {
        const auto & locations = m_aTourismLocations.get();
        const auto it = eastl::find_if(locations.begin(), locations.end(),
            [&iPlotIndex](GameCore::Player::TourismLocation location) {
                return location.m_iPlotIndex == iPlotIndex;
            });
        if (it != locations.end()) {
            if (it->m_iLifetimeTourism > 0) {
                Localization::String szTemp(szTourismInfoString);
                {
                    const auto lookup = Localization::Lookup("LOC_TOURISM_LENS_INFO_TOOLTIP");
                    szTourismInfoString = lookup;
                }
                szTourismInfoString << szTemp;
                szTourismInfoString << it->m_iLifetimeTourism;
            }
            if (it->m_aTouristCounts.size() > 0) {
                szTitleString << it->m_aTouristCounts[0].m_iTouristCount;
            } else {
                szTitleString << 0;
            }
        } else {
            Localization::String szTemp(szTourismInfoString);
            {
                const auto lookup = Localization::Lookup("LOC_TOURISM_LENS_INFO_TOOLTIP");
                szTourismInfoString = lookup;
            }
            szTourismInfoString << szTemp;
            szTourismInfoString << 0;
            szTitleString << 0;
        }

        Localization::String szFinal = Localization::Lookup("LOC_TOURISM_LENS_TOOLTIP");
        szFinal << szTitleString;
        szFinal << szTourismInfoString;
        *pkDetailsString = szFinal;
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2a7bee0
bool Culture::HasGreatWork(GameCore::GreatWorkListIndex iIndex,
        GameCore::Player::CityID* pCityId, GameCore::BuildingTypes* pBuilding, int* pSlot) const {
    const auto& cities = GetPlayer().GetCities();
    auto city = cities.Begin();
    for (; city != cities.End(); ++city) {
        if (!city->GetBuildings().IsInCity(iIndex)) continue;
        if (pCityId) *pCityId = city->GetComponentID();
        if (pBuilding) {
            const auto& greatWorkBuildings = city->GetBuildings().GetGreatWorkBuildings();
            auto building = greatWorkBuildings.begin();
            const auto buildingEnd = greatWorkBuildings.end();
            for (; building != buildingEnd; ++building) {
                const auto& slots = building->m_kSlots;
                for (size_t slotIndex = 0; slotIndex < slots.size(); ++slotIndex) {
                    if (slots[slotIndex].m_eGreatWorkIndex != iIndex) continue;
                    *pBuilding = building->m_eBuilding;
                    if (pSlot) *pSlot = static_cast<int>(slotIndex);
                    return true;
                }
            }
        }
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2a7c160
bool Culture::HasSlotsForGreatWorks(const GreatWorkList& itemsToAdd,
        const GreatWorkList& itemsToRemove, GameCore::GreatWorkListIndex additionalItem) const {
    GameCore::City::GreatWorkSlotArray greatWorkSlots;
    const auto& cities = GetPlayer().GetCities();
    auto cityIterator = cities.begin();
    const auto cityEnd = cities.end();
    if (cityIterator != cityEnd) do {
        const auto& city = *cityIterator;
        for (const auto& building : city.GetBuildings().GetGreatWorkBuildings()) {
            for (const auto& slot : building.m_kSlots) {
                if (slot.m_eGreatWorkIndex == GameCore::GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM
                    || std::find(itemsToRemove.begin(), itemsToRemove.end(), slot.m_eGreatWorkIndex)
                        != itemsToRemove.end()) {
                    greatWorkSlots.push_back(slot);
                }
            }
        }
        ++cityIterator;
    } while (cityIterator != cityEnd);

    auto& gameCulture = GameCore::Game::Culture::Edit();
    const auto& greatWorkDefinitions = GameCore::Definitions::GetGreatWorkDefinitions();
    for (const auto item : itemsToAdd) {
        const auto& greatWork = gameCulture.GetGreatWorks()[static_cast<unsigned int>(item)];
        if (greatWork.m_eType == GameCore::GreatWorkTypes(-1)) continue;
        const auto objectType = static_cast<GameCore::GreatWorkObjectTypes>(greatWorkDefinitions.At(
            static_cast<unsigned int>(greatWork.m_eType))->GetGreatWorkObjectReference()->GetCollectionIndex());
        const auto availableSlot = std::find_if(greatWorkSlots.begin(), greatWorkSlots.end(),
            [&gameCulture, objectType](const GameCore::City::GreatWorkSlot& slot) {
                return gameCulture.IsValidObjectForSlot(slot.m_eSlotType, objectType);
            });
        if (availableSlot == greatWorkSlots.end()) return false;
        greatWorkSlots.erase(availableSlot);
    }

    bool bHasAdditionalSlot = true;
    if (additionalItem != GameCore::GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM) {
        const auto& greatWork = gameCulture.GetGreatWorks()[static_cast<unsigned int>(additionalItem)];
        if (greatWork.m_eType != GameCore::GreatWorkTypes(-1)) {
            const auto objectType = static_cast<GameCore::GreatWorkObjectTypes>(greatWorkDefinitions.At(
                static_cast<unsigned int>(greatWork.m_eType))->GetGreatWorkObjectReference()->GetCollectionIndex());
            const auto availableSlot = std::find_if(greatWorkSlots.begin(), greatWorkSlots.end(),
                [&gameCulture, objectType](const GameCore::City::GreatWorkSlot& slot) {
                    return gameCulture.IsValidObjectForSlot(slot.m_eSlotType, objectType);
                });
            bHasAdditionalSlot = availableSlot != greatWorkSlots.end();
        }
    }
    return bHasAdditionalSlot;
}

// Linux XP2 RVA 0x2a78520
int Culture::GetCostToUnlockPolicies() const {
    if (CivicCompletedThisTurn() || GetNumPolicySlotsOpen() > 0) return 0;
    int iReturnValue = 100;
    const GameCore::GameSpeedTypes gameSpeed =
        GameCore::Context::Globals::GetConfiguration()->GetGameSpeedType();
    const auto& definitions = GameCore::Definitions::GetGameSpeedDefinitions();
    const GameCore::Definition::GameSpeed*const definition = definitions.Find(
        static_cast<unsigned int>(gameSpeed));
    if (definition) {
        const int iTechPercent = GetPlayer().GetTechs().GetPercentCompleteAllTechs();
        const int iCivicPercent = GetPlayer().GetCulture().GetPercentCompleteAllCivics();
        int iPercentResearched;
        if (iTechPercent > iCivicPercent)
            iPercentResearched = GetPlayer().GetTechs().GetPercentCompleteAllTechs();
        else
            iPercentResearched = GetPlayer().GetCulture().GetPercentCompleteAllCivics();
        const int iScalingFactor = GameCore::Context::Globals::GetParameters()->GAME_COST_ESCALATION();
        const int iMaxCost = definition->GetCivicUnlockMaxCost();
        iReturnValue = GameCore::Rules::Economic::Get().ComputeCostEscalation(
            GameCore::CostProgressionModels::COST_PROGRESSION_GAME_PROGRESS,
            iMaxCost, iScalingFactor, iPercentResearched, m_pPlayer.get());
        const int iMinCost = GameCore::Rules::Economic::Get().ComputeCostEscalation(
            GameCore::CostProgressionModels::COST_PROGRESSION_GAME_PROGRESS,
            definition->GetCivicUnlockMinCost(),
            GameCore::Context::Globals::GetParameters()->GAME_COST_ESCALATION(),
            iPercentResearched, m_pPlayer.get());
        int iPerTurnDrop = GameCore::Rules::Economic::Get().ComputeCostEscalation(
            GameCore::CostProgressionModels::COST_PROGRESSION_GAME_PROGRESS,
            definition->GetCivicUnlockPerTurnDrop(),
            GameCore::Context::Globals::GetParameters()->GAME_COST_ESCALATION(),
            iPercentResearched, m_pPlayer.get());
        const int iTurnsSinceLastChange = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn()
            - 1 - m_iTurnAdopted.get();
        iReturnValue -= iTurnsSinceLastChange * iPerTurnDrop;
        if (iMinCost > iReturnValue) iReturnValue = iMinCost;
    }
    if (GameCore::Context::Globals::GetParameters()->GOVERNMENT_UNLOCK_WITH_FAITH()) {
        const int iGoldEquivalent =
            GameCore::Context::Globals::GetParameters()->GOLD_EQUIVALENT_OTHER_YIELDS();
        if (iGoldEquivalent > 0) iReturnValue /= iGoldEquivalent;
    }
    const int iPurchaseDivisor = GameCore::Context::Globals::GetParameters()->PURCHASE_DIVISOR();
    iReturnValue -= iReturnValue % iPurchaseDivisor;
    return iReturnValue;
}

// Linux XP2 RVA 0x2a76c10
void Culture::SetAllCivicsByPreviousEra(GameCore::EraTypes eEraType) {
    GameCore::Game::Instance* pGame = GameCore::Context::Globals::GetGame();
    auto& civicCulturevated = pGame->GetSignals().OnCivicCulturevated;
    const GameCore::Definition::Era* eraRef = GameCore::Definitions::GetEraDefinitions().At(
        static_cast<unsigned int>(eEraType));
    const auto& kEras = GameCore::Definitions::GetEraDefinitions();
    static_cast<void>(kEras);
    if (eraRef->GetChronologyIndex() < 2) return;
    const auto& gameCulture = GameCore::Game::Culture::Get();
    auto civic = gameCulture.begin();
    const auto civicEnd = gameCulture.end();
    if (civic == civicEnd) return;
    GameCore::CivicTypes lastCivicAdded = GameCore::CivicTypes(-1);
    for (; civic != civicEnd; ++civic) {
        GameCore::CivicTypes eCivic = *civic;
        const auto* pkCivicInfo = GameCore::Definitions::GetCivicDefinitions().Find(
            static_cast<unsigned int>(eCivic));
        if (!pkCivicInfo || !pkCivicInfo->GetEraReference()) continue;
        if (eraRef->GetChronologyIndex()
            <= pkCivicInfo->GetEraReference()->GetChronologyIndex()) continue;
        m_abHasCivic.edit()[static_cast<size_t>(eCivic)] = true;
        civicCulturevated.Dispatch(m_pPlayer.edit(), eCivic);
        lastCivicAdded = eCivic;
    }
    if (lastCivicAdded != GameCore::CivicTypes(-1)) {
        EditPlayer().GetSignals().OnCivicCompleted.Dispatch(lastCivicAdded);
    }
}

// Linux XP2 RVA 0x2a764b0
void Culture::SetCivic(GameCore::CivicTypes eCivic, bool bValue) {
    const auto eCivicIndex = GameCore::Types::GetIndex(eCivic);
    auto& civicFlags = m_abHasCivic.get();
    if (static_cast<unsigned int>(eCivicIndex) >= civicFlags.size()) return;

    const bool bWasOwned = civicFlags[static_cast<unsigned int>(eCivicIndex)];
    m_abHasCivic.edit()[static_cast<unsigned int>(eCivicIndex)] = bValue;
    if (!GameCore::Game::Culture::Get().HasCivic(eCivicIndex) || !bValue) return;

    if (bWasOwned) {
        const auto* civic = GameCore::Definitions::GetCivicDefinitions().At(
            static_cast<unsigned int>(eCivicIndex));
        if (civic && civic->IsRepeatable()) ++m_iNumCivicsRepeated;
    }

    EditPlayer().GetSignals().OnCivicCompleted.Dispatch(eCivicIndex);
    EditPlayer().GetSignals().OnAiUnitEvent.Dispatch(GameCore::AI::AI_EVENT_GAIN_CIVIC, nullptr);
    EditPlayer().EditUnits().RecomputeAllCosts();
    EditPlayer().EditDistricts().RecomputeAllCosts();

    const auto& aliveMajors = GameCore::Context::Globals::GetPlayerManager().GetAliveMajors();
    for (GameCore::Player::Instance*const& otherPlayer : aliveMajors) {
        if (otherPlayer->GetID() == m_pPlayer->GetID()
            || otherPlayer->GetTeam() != m_pPlayer->GetTeam()) continue;
        if (!otherPlayer->GetCulture().HasBoostBeenTriggered(eCivicIndex)) {
            otherPlayer->EditCulture().TriggerBoost(eCivicIndex,
                static_cast<GameCore::BoostSource>(6));
        }
    }

    GameCore::Game::Instance* pGame = GameCore::Context::Globals::GetGame();
    auto& civicCulturevated = pGame->GetSignals().OnCivicCulturevated;
    civicCulturevated.Dispatch(m_pPlayer.edit(), eCivicIndex);
}

// Linux XP2 RVA 0x2a77600
bool Culture::CanTriggerBoost(GameCore::CivicTypes eCivic) const {
    const auto civicIndex = GameCore::Types::GetIndex(eCivic);
    if (!GameCore::Game::Culture::Get().HasCivic(civicIndex)) return false;
    const auto& civicDefinitions = GameCore::Definitions::GetCivicDefinitions();
    const auto& boostDefinitions = GameCore::Definitions::GetBoostDefinitions();
    for (const auto& boost : boostDefinitions) {
        if (!boost->GetCivicReference()) continue;
        const auto* boostCivicType = boost->GetCivicType();
        const auto* civic = civicDefinitions.At(static_cast<unsigned int>(civicIndex));
        if (std::strcmp(boostCivicType, civic->GetCivicType()) == 0) {
            return GameCore::Boost::Manager::CanTriggerThisBoost(boost, m_pPlayer.get());
        }
    }
    return false;
}

// Linux XP2 RVA 0x2a76770
void Culture::TriggerBoost(GameCore::CivicTypes eCivic, GameCore::BoostSource eSource) {
    const auto eCivicIndex = GameCore::Types::GetIndex(eCivic);
    if (static_cast<unsigned int>(eCivicIndex) >= m_uiCivicArraySize.get()) return;
    const GameCore::Game::Culture& kGameCulture = GameCore::Game::Culture::Get();
    if (!kGameCulture.HasCivic(eCivicIndex)) return;
    if (HasBoostBeenTriggered(eCivicIndex) || HasCivic(eCivicIndex)) return;

    m_abBoostTriggered.edit()[static_cast<unsigned int>(eCivicIndex)] = true;
    const auto& kCivicDefinitions = GameCore::Definitions::GetCivicDefinitions();
    const auto& kBoostDefinitions = GameCore::Definitions::GetBoostDefinitions();
    GameCore::FixedPoint preBoostProgress = GetCulturalProgress(eCivicIndex);
    auto it = kBoostDefinitions.begin();
    for (; it != kBoostDefinitions.end(); ++it) {
        if (!(*it)->GetCivicReference()) continue;
        if (std::strcmp((*it)->GetCivicType(),
                kCivicDefinitions.At(static_cast<unsigned int>(eCivicIndex))->GetCivicType()) != 0) {
            continue;
        }

        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0x3feaad02u, static_cast<unsigned int>(eCivicIndex)),
            static_cast<int>(GetPlayer().GetID()), preBoostProgress.AsInt(), static_cast<int>(eSource));

        Data::TypedVariantVectorMap kVarMap;
        kVarMap.SetVariant(0xe4d94f18u, static_cast<int>(eCivicIndex));
        kVarMap.SetVariant(0xa5e95793u, preBoostProgress.AsInt());
        kVarMap.SetVariant(0xe9879216u, static_cast<int>(eSource));
        Localization::String szSummary;
        Localization::String szMessage;
        {
            const Localization::String messageLookup =
                Localization::Lookup("LOC_NOTIFICATION_CIVIC_BOOST_MESSAGE");
            szMessage = messageLookup;
        }
        {
            const Localization::String summaryLookup =
                Localization::Lookup("LOC_NOTIFICATION_CIVIC_BOOST_SUMMARY");
            szSummary = summaryLookup;
        }
        const char* civicName = kCivicDefinitions.At(
            static_cast<unsigned int>(eCivicIndex))->GetName();
        szSummary << civicName << (*it)->GetBoost();
        GameCore::Reporting::Notification::Send(
            GetPlayer().GetID(), GameCore::Reporting::Notification::Type(0xf94c970du),
            szMessage, szSummary, kVarMap);

        if (auto* game = GameCore::Context::Globals::EditGame()) {
            game->GetSignals().OnCivicBoostTriggered.Dispatch(m_pPlayer.edit(), eCivicIndex);
        }

        GameCore::FixedPoint xCost(GetCultureCost(eCivicIndex));
        GameCore::FixedPoint xBoost(GameCore::Boost::Manager::GetBoostValue(*it));
        GameCore::FixedPoint xRatio = xBoost / xCost;
        GameCore::FixedPoint xBoostPercent = xRatio * GameCore::FixedPoint(100)
            + GameCore::FixedPoint(GetModifiedBoost());
        const int iMaximumBoost = xCost.ScaleByPercentage(xBoostPercent, nullptr).AsInt();
        GameCore::FixedPoint xCultureLeft = xCost - preBoostProgress;
        GameCore::FixedPoint xBoostAmount = xCultureLeft <= GameCore::FixedPoint(iMaximumBoost)
            ? xCultureLeft : GameCore::FixedPoint(iMaximumBoost);
        ChangeCulturalProgress(eCivicIndex, xBoostAmount);
        return;
    }
}

// Linux XP2 RVA 0x2a77740
void Culture::GrantRandomBoostsByEra(int iNumFreeBoosts, GameCore::EraTypes eStartEra,
        GameCore::EraTypes eEndEra) {
    GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1> civics;
    const auto& eraDefinitions = GameCore::Definitions::GetEraDefinitions();
    const auto* startEra = eraDefinitions.Find(static_cast<unsigned int>(eStartEra));
    const auto* endEra = eraDefinitions.Find(static_cast<unsigned int>(eEndEra));
    const auto& gameCivics = GameCore::Game::Culture::Get();
    if (startEra && endEra) {
        for (const auto* era : eraDefinitions) {
            if (era->GetChronologyIndex() < startEra->GetChronologyIndex()) continue;
            if (era->GetChronologyIndex() > endEra->GetChronologyIndex()) continue;
            const auto& civicReferences = era->GetCivicCollectionReference();
            for (auto civic = civicReferences.begin(); civic != civicReferences.end(); ++civic) {
                if (!*civic || !GameCore::Boost::Manager::HasBoost(*civic)) continue;
                const auto eCivic = static_cast<GameCore::CivicTypes>(
                    (*civic)->GetCollectionIndex());
                if (gameCivics.HasCivic(eCivic) && !HasCivic(eCivic)
                    && !HasBoostBeenTriggered(eCivic)) {
                    civics.push_back(eCivic, 1);
                }
            }
        }
    }

    auto random = fastdelegate::MakeDelegate(GameCore::Context::Globals::GetGame(),
        &GameCore::Game::Instance::GetRandNum);
    AutoVariableString rollName("Choosing random civic boost to grant based on era, Player: ");
    rollName << GetPlayer().GetID();
    for (int i = 0; i < iNumFreeBoosts && civics.size() > 0; ++i) {
        TriggerBoost(civics.RemoveAtRandom(&random, rollName.c_str()),
            static_cast<GameCore::BoostSource>(2));
    }
}

// Linux XP2 RVA 0x2a779e0
void Culture::GrantRandomBoostGoodyHut(int iNumFreeBoosts, GameCore::BoostSource eSource) {
    GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1> civics;
    const auto& eraDefinitions = GameCore::Definitions::GetEraDefinitions();
    const auto& gameCivics = GameCore::Game::Culture::Get();
    const GameCore::Definition::Era* earliestEra = nullptr;
    for (const auto eCivic : gameCivics) {
        const auto* civic = GameCore::Definitions::GetCivicDefinitions().Find(
            static_cast<unsigned int>(eCivic));
        if (!civic || HasCivic(eCivic) || HasBoostBeenTriggered(eCivic)) continue;
        if (earliestEra && civic->GetEraReference()->GetChronologyIndex()
            >= earliestEra->GetChronologyIndex()) continue;
        if (!civic->GetBoostCollectionRef().GetCount()) continue;
        earliestEra = civic->GetEraReference();
    }

    if (earliestEra) {
        for (const auto* era : eraDefinitions) {
            if (era->GetChronologyIndex() != earliestEra->GetChronologyIndex()) continue;
            const auto& civicReferences = era->GetCivicCollectionReference();
            for (auto civic = civicReferences.begin(); civic != civicReferences.end(); ++civic) {
                if (!*civic || !GameCore::Boost::Manager::HasBoost(*civic)) continue;
                const auto eCivic = static_cast<GameCore::CivicTypes>(
                    (*civic)->GetCollectionIndex());
                if (gameCivics.HasCivic(eCivic) && !HasCivic(eCivic)
                    && !HasBoostBeenTriggered(eCivic)) {
                    civics.push_back(eCivic, 1);
                }
            }
        }
    }

    auto random = fastdelegate::MakeDelegate(GameCore::Context::Globals::GetGame(),
        &GameCore::Game::Instance::GetRandNum);
    for (int i = 0; i < iNumFreeBoosts && civics.size() > 0; ++i) {
        const auto eCivic = civics.RemoveAtRandom(
            &random, "Choosing random civic boost to grant based on era");
        if (!HasBoostBeenTriggered(eCivic)) TriggerBoost(eCivic, eSource);
    }
}

// Linux XP2 RVA 0x2a77cc0
void Culture::GrantRandomCivics(int iNumCivics) {
    GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1> civics;
    const auto& gameCivics = GameCore::Game::Culture::Get();
    for (const auto eCivic : gameCivics) {
        const auto* civic = GameCore::Definitions::GetCivicDefinitions().Find(
            static_cast<unsigned int>(eCivic));
        if (civic && !HasCivic(eCivic) && CanProgress(eCivic)) {
            civics.push_back(eCivic, 1);
        }
    }

    auto random = fastdelegate::MakeDelegate(GameCore::Context::Globals::GetGame(),
        &GameCore::Game::Instance::GetRandNum);
    for (int i = 0; i < iNumCivics && civics.size() > 0; ++i) {
        const auto eCivic = civics.RemoveAtRandom(
            &random, "Choosing random civic to grant based on era");
        if (!HasCivic(eCivic)) {
            SetCulturalProgress(eCivic, GameCore::FixedPoint(GetCultureCost(eCivic)));
        }
    }
    ObsoletePolicies();
}

// Linux XP2 RVA 0x2a77f50
bool Culture::HasCivicsFor(GameCore::UnitTypes type) const {
    const GameCore::Definition::CivicCollection& kCivics = GameCore::Definitions::GetCivicDefinitions();
    const GameCore::Definition::UnitReference& unitInfo = GameCore::Definitions::GetUnitDefinitions().At(
        static_cast<unsigned int>(type));
    bool allowed = unitInfo != nullptr;
    if (allowed && unitInfo->GetPrereqCivic()) {
        const uint prereqHash = GameCore::Utilities::MakeHash(unitInfo->GetPrereqCivic());
        const auto it = std::find_if(kCivics.begin(), kCivics.end(),
            [&prereqHash](const GameCore::Definition::Civic* const& civic) {
                return civic->GetTypeHash() == prereqHash;
            });
        allowed = it == kCivics.end()
            || HasCivic(static_cast<GameCore::CivicTypes>((*it)->GetCollectionIndex()));
    }
    return allowed;
}

// Linux XP2 RVA 0x2a78150
bool Culture::HasCivicsFor(GameCore::ImprovementTypes type) const {
    const GameCore::Definition::CivicCollection& kCivics = GameCore::Definitions::GetCivicDefinitions();
    const GameCore::Definition::ImprovementReference& improvementInfo =
        GameCore::Definitions::GetImprovementDefinitions().At(
        static_cast<unsigned int>(type));
    bool allowed = improvementInfo != nullptr;
    if (allowed && improvementInfo->GetPrereqCivic()) {
        const uint prereqHash = GameCore::Utilities::MakeHash(improvementInfo->GetPrereqCivic());
        const auto it = std::find_if(kCivics.begin(), kCivics.end(),
            [&prereqHash](const GameCore::Definition::Civic* const& civic) {
                return civic->GetTypeHash() == prereqHash;
            });
        allowed = it == kCivics.end()
            || HasCivic(static_cast<GameCore::CivicTypes>((*it)->GetCollectionIndex()));
    }
    return allowed;
}

// Linux XP2 RVA 0x2a75230
void Culture::SetCivicCompletedThisTurn(bool bNewValue) {
    m_bCivicCompletedThisTurn = bNewValue;
    GameCore::Reporting::Event::Send(
        GameCore::Reporting::Event::Type(0xa981150u), static_cast<int>(m_pPlayer->GetID()));
}

// Linux XP2 RVA 0x2a73ba0
void Culture::SetCultureRateChange(GameCore::FixedPoint xNewValue) {
    if (m_xCultureRateChange.get() != xNewValue) {
        m_xCultureRateChange = xNewValue;
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0x8aba2360u), static_cast<int>(GetPlayer().GetID()));
    }
}

// Linux XP2 RVA 0x2a76360
void Culture::SetPolicyBanned(GameCore::PolicyTypes ePolicy, bool bBanned) {
    if (m_abPolicyBanned.get().size() <= static_cast<unsigned int>(ePolicy)) return;
    m_abPolicyBanned.edit()[static_cast<size_t>(ePolicy)] = bBanned;
    if (!bBanned || !IsPolicyActive(ePolicy)) return;
    for (int i = 0; i < static_cast<int>(m_aActivePolicies.get().size()); ++i) {
        if (m_aActivePolicies.get()[static_cast<size_t>(i)].m_ePolicyType == ePolicy) {
            ClearPolicySlot(i);
            SetPolicyChangeMade(false);
            return;
        }
    }
}

// Linux XP2 RVA 0x2a77e50
void Culture::SetNumFreeCivicBoostOnNewEra(int numBoosts, bool applyImmediately) {
    m_iNumRandomCivicBoostsOnNewEra = m_iNumRandomCivicBoostsOnNewEra.get() + numBoosts;
    if (applyImmediately) {
        if (m_pPlayer->GetEra() != GameCore::EraTypes(-1)) {
            if (numBoosts > 0) {
                GrantRandomBoostsByEra(numBoosts, m_pPlayer->GetEra(), m_pPlayer->GetEra());
            }
        }
    }
}

// Linux XP2 RVA 0x2a73080
int Culture::GetTouristsTo() const {
    int total = 0;
    for (const auto& player : GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
        if (player->GetID() != GetPlayer().GetID()
            && GetPlayer().GetDiplomacy().HasMet(player->GetID())) {
            total += GetTouristsFrom(player->GetID());
        }
    }
    return total;
}

// Linux XP2 RVA 0x2a77240
int Culture::GetTotalTouristsFromMyCiv() const {
    int total = 0;
    for (const auto& player : GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
        if (player->GetID() != GetPlayer().GetID()
            && GetPlayer().GetDiplomacy().HasMet(player->GetID())) {
            total += player->GetCulture().ComputeTouristsFrom(&GetPlayer());
        }
    }
    return total;
}

// Linux XP2 RVA 0x2a79b40
bool Culture::IsEverAutoThemable(GameCore::BuildingTypes eBuilding) const {
    if (eBuilding == GameCore::BuildingTypes(-1)) return false;
    const auto* building = GameCore::Definitions::GetBuildingDefinitions().Find(
        static_cast<unsigned int>(eBuilding));
    const int requiredSlots = building->IsIsWonder()
        ? GetAutoThemedWondersWithXSlots() : GetAutoThemedBuildingsWithXSlots();
    auto it = GetPlayer().GetCities().Begin();
    while (it != GetPlayer().GetCities().End()) {
        if (it->GetBuildings().GetNumGreatWorkSlots(
                static_cast<GameCore::BuildingTypes>(building->GetCollectionIndex())) >= requiredSlots) {
            return true;
        }
        ++it;
    }
    return false;
}

// Linux XP2 RVA 0x2a7c7b0
int Culture::GetTourismIntoFavorCalculated() const {
    const auto& tourismIntoFavor = m_aTourismIntoFavor.get();
    if (tourismIntoFavor.size() == 0) return 0;
    GameCore::FixedPoint tourism = GetPlayer().GetStats().GetTourism();
    for (const auto& conversion : tourismIntoFavor) {
        tourism = tourism * GameCore::FixedPoint(conversion.m_iFavor)
            / GameCore::FixedPoint(conversion.m_iTourism);
    }
    return tourism.Floor();
}

// Linux XP2 RVA 0x2a7cb20
int Culture::CalcFavorPerTurnFromCurrentBuildings() const {
    int favor = 0;
    for (const auto* building : GameCore::Definitions::GetBuildingDefinitions()) {
        const auto buildingType = static_cast<GameCore::BuildingTypes>(building->GetCollectionIndex());
        const int buildingFavor = GetFavorPerTurnFromBuilding(buildingType);
        if (buildingFavor <= 0) continue;
        const auto& cities = GetPlayer().GetCities().GetList();
        auto city = cities.begin();
        const auto cityEnd = cities.end();
        while (city != cityEnd) {
            const auto& cityInstance = *city;
            if (cityInstance.GetBuildings().HasBuilding(buildingType)
                && !cityInstance.GetBuildings().IsPillaged(buildingType)) {
                favor += buildingFavor;
            }
            ++city;
        }
    }
    return favor;
}

// Linux XP2 RVA 0x2a77ee0
bool Culture::MoreCivics() const {
    const auto& gameCulture = GameCore::Game::Culture::Get();
    const auto hasMoreCivics = [this](GameCore::CivicTypes eCivic) {
        const auto& civics = GameCore::Definitions::GetCivicDefinitions();
        const auto* civic = civics.Find(static_cast<unsigned int>(eCivic));
        return civic && (civic->IsRepeatable() || !HasCivic(eCivic));
    };
    return std::any_of(gameCulture.begin(), gameCulture.end(), hasMoreCivics);
}

// Linux XP2 RVA 0x2a773d0
bool Culture::IsCivicRevealed(GameCore::CivicTypes eCivic) const {
    const auto& civics = GameCore::Definitions::GetCivicDefinitions();
    const auto* civic = civics.Find(static_cast<unsigned int>(eCivic));
    if (!civic) return false;
    const auto& civicsXP2 = GameCore::Definitions::GetCivic_XP2Definitions();
    const auto* civicXP2 = civicsXP2.Find(civic->GetCivicTypeHash());
    if (!civicXP2 || !civicXP2->IsHiddenUntilPrereqComplete()
        || HasCivic(eCivic) || HasBoostBeenTriggered(eCivic)) {
        return true;
    }
    const auto& gameCulture = GameCore::Game::Culture::Get();
    if (!gameCulture.HasCivic(eCivic)) return false;
    const auto& prerequisites = gameCulture.GetCivicPrerequisites(eCivic);
    if (prerequisites.empty()) return true;
    for (const auto prerequisite : prerequisites) {
        if (HasCivic(prerequisite)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2a77300
bool Culture::CanProgress(GameCore::CivicTypes eCivic) const {
    if (eCivic == GameCore::CivicTypes(-1)) return false;
    const auto* civic = GameCore::Definitions::GetCivicDefinitions().At(
        static_cast<unsigned int>(eCivic));
    if (!civic) return false;
    const auto& gameCulture = GameCore::Game::Culture::Get();
    if (!gameCulture.HasCivic(eCivic) || !IsCivicRevealed(eCivic)) return false;
    if (HasCivic(eCivic) && !civic->IsRepeatable()) return false;
    const auto& prerequisites = gameCulture.GetCivicPrerequisites(eCivic);
    auto prerequisite = prerequisites.begin();
    const auto end = prerequisites.end();
    bool canProgress = true;
    for (; prerequisite != end; ++prerequisite) {
        if (!HasCivic(*prerequisite)) {
            canProgress = false;
            break;
        }
    }
    return canProgress;
}

// Linux XP2 RVA 0x2a734c0
void Culture::CheckGovernmentNotifications() {
    GameCore::Reporting::Notification::Send(
        GetPlayer().GetID(), GameCore::Reporting::Notification::Type(0xb6bfb191u));
    GameCore::Reporting::Notification::Send(
        GetPlayer().GetID(), GameCore::Reporting::Notification::Type(0x6331a2b6u));
}

// Linux XP2 RVA 0x2a73570
bool Culture::IsPolicyObsolete(GameCore::PolicyTypes ePolicy) const {
    const auto& obsoletePolicies = GameCore::Definitions::GetObsoletePolicyDefinitions();
    (void)GameCore::Definitions::GetPolicyDefinitions().At(static_cast<unsigned int>(ePolicy));
    auto obsoletePolicy = obsoletePolicies.begin();
    const auto obsoletePolicyEnd = obsoletePolicies.end();
    for (; obsoletePolicy != obsoletePolicyEnd; ++obsoletePolicy) {
        if ((*obsoletePolicy)->GetPolicyReference()->GetCollectionIndex()
            != static_cast<unsigned int>(ePolicy)) {
            continue;
        }
        if ((*obsoletePolicy)->GetObsoletePolicy()) {
            const auto* obsoletePolicyReference = (*obsoletePolicy)->GetObsoletePolicyReference();
            if (*obsoletePolicy != nullptr
                && IsPolicyUnlocked(static_cast<GameCore::PolicyTypes>(
                    obsoletePolicyReference->GetCollectionIndex()))) {
                return true;
            }
        }
        if ((*obsoletePolicy)->GetRequiresAvailableGreatPersonClass()) {
            const auto classIndex = (*obsoletePolicy)->GetRequiresAvailableGreatPersonClassReference()->GetCollectionIndex();
            GameCore::Context::Globals::EditGame();
            if (GameCore::Game::GreatPeople::Get().CanEverEarnClass(
                    GetPlayer().GetID(), static_cast<GameCore::GreatPersonClassTypes>(classIndex), false, nullptr) == false) {
                return true;
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2a71d60
void Culture::Initialize(GameCore::Player::Instance * pPlayer) {
    m_pPlayer = pPlayer;
    if (pPlayer->IsParticipant()) {
        GameCore::Player::ComponentID id(GetPlayer().GetID(), 0,
            GameCore::Player::ComponentID::PLAYER_CULTURE);
        m_syncArchive.SetID(id.GetBits());
    } else {
        m_syncArchive.SetID(0xffffffffu);
    }
    Reset();
}

// Linux XP2 RVA 0x2a73d90
int Culture::EstimateTurnsTo(GameCore::CivicTypes eCivic) const {
    const auto& kCivicDefs = GameCore::Definitions::GetCivicDefinitions();
    const auto& kGameCulture = GameCore::Game::Culture::Get();
    int totalTurns = 0;
    if (eCivic != GameCore::CivicTypes(-1) && !HasCivic(eCivic)
        && kCivicDefs.At(static_cast<unsigned int>(eCivic)) && kGameCulture.HasCivic(eCivic)) {
        for (const auto ePrereqCivic : kGameCulture.GetCivicPrerequisites(eCivic)) {
            totalTurns += EstimateTurnsTo(ePrereqCivic);
        }
        int turnsLeft = GetTurnsLeft(eCivic);
        if (turnsLeft < 0) turnsLeft = GetCultureCost(eCivic) * 10;
        totalTurns += turnsLeft;
    }
    return totalTurns;
}

// Linux XP2 RVA 0x2a74500
GameCore::Player::GovernmentSlot Culture::GetAppropriatePreviousGovernmentPolicy(
        GameCore::GovernmentSlotTypes eDesiredGovSlotType) {
    GameCore::Player::GovernmentSlot kSlot;
    kSlot.m_eSlotType = eDesiredGovSlotType;
    kSlot.m_ePolicyType = GameCore::PolicyTypes(-1);
    for (int iSlot = 0; iSlot < static_cast<int>(m_aPreviousGovernmentPolicies.get().size()); ++iSlot) {
        GameCore::Player::GovernmentSlot& govSlot = m_aPreviousGovernmentPolicies.edit()[iSlot];
        if (govSlot.m_eSlotType != eDesiredGovSlotType || govSlot.m_ePolicyType == GameCore::PolicyTypes(-1)) continue;
        const auto* policy = GameCore::Definitions::GetPolicyDefinitions().At(
            static_cast<unsigned int>(govSlot.m_ePolicyType));
        if (!policy) continue;
        const auto ePolicy = govSlot.m_ePolicyType;
        kSlot.m_ePolicyType = ePolicy;
        m_abPolicyIsInPlace.edit()[static_cast<int>(ePolicy)] = true;
        govSlot.m_eSlotType = GameCore::GovernmentSlotTypes(-1);
        govSlot.m_ePolicyType = GameCore::PolicyTypes(-1);
        break;
    }
    return kSlot;
}

// Linux XP2 RVA 0x2a745e0
void Culture::StorePreviousGovernmentPolicies() {
    if (m_aActivePolicies.edit().size() != 0) {
        m_aPreviousGovernmentPolicies.edit().clear();
    }
    const auto& activePolicies = m_aActivePolicies.get();
    auto activePolicy = activePolicies.begin();
    const auto activePolicyEnd = activePolicies.end();
    for (; activePolicy != activePolicyEnd; ++activePolicy) {
        m_aPreviousGovernmentPolicies.edit().push_back(*activePolicy);
    }
    ASL::StdLib::Sort::sort(m_aPreviousGovernmentPolicies.edit().begin(),
        m_aPreviousGovernmentPolicies.edit().end(),
        GameCore::Player::PreviousGovernmentPolicySort());
}

// Linux XP2 RVA 0x2a746a0
void Culture::ClearPolicies(GameCore::GovernmentSlotTypes eSlotType) {
    auto* pGame = GameCore::Context::Globals::GetGame();
    const auto& activePolicies = m_aActivePolicies.get();
    if (eSlotType != GameCore::GovernmentSlotTypes(-1)) {
        for (uint iSlot = 0; iSlot < activePolicies.size(); ++iSlot) {
            if (activePolicies[iSlot].m_eSlotType != eSlotType) continue;
            const auto ePolicy = activePolicies[iSlot].m_ePolicyType;
            SetPolicyActive(ePolicy, false);
            pGame->GetSignals().OnPolicyRetracted.Dispatch(m_pPlayer.edit(), ePolicy);
            GameCore::Reporting::Event::Send(
                GameCore::Reporting::Event::Type(0x44855c91u), static_cast<int>(GetPlayer().GetID()),
                static_cast<int>(ePolicy));
            m_aActivePolicies.edit()[iSlot].m_ePolicyType = GameCore::PolicyTypes(-1);
        }
    } else {
        for (const auto& slot : activePolicies) {
            const auto ePolicy = slot.m_ePolicyType;
            if (ePolicy == GameCore::PolicyTypes(-1)) continue;
            SetPolicyActive(ePolicy, false);
            pGame->GetSignals().OnPolicyRetracted.Dispatch(m_pPlayer.edit(), ePolicy);
            GameCore::Reporting::Event::Send(
                GameCore::Reporting::Event::Type(0x44855c91u), static_cast<int>(GetPlayer().GetID()),
                static_cast<int>(ePolicy));
        }
        m_aActivePolicies.edit().clear();
    }
}

// Linux XP2 RVA 0x2a74960
void Culture::BuildSlots(GameCore::GovernmentTypes eGovernment) {
    // Linux XP2 RVA 0x2a74d40
    const auto addActiveSlot = [this](GameCore::GovernmentSlotTypes eSlotType) {
        if (eSlotType == GameCore::GovernmentSlotTypes::NO_SLOT) return;
        GameCore::Player::GovernmentSlot slot;
        slot.m_eSlotType = eSlotType;
        slot.m_ePolicyType = GameCore::PolicyTypes(-1);
        m_aActivePolicies.edit().push_back(slot);
    };
    // Linux XP2 RVA 0x2a74d70
    const auto removeActiveSlot = [this](GameCore::GovernmentSlotTypes eSlotType) {
        if (eSlotType == GameCore::GovernmentSlotTypes::NO_SLOT) return;
        auto slot = m_aActivePolicies.edit().begin();
        for (; slot != m_aActivePolicies.edit().end(); ++slot) {
            if (slot->m_eSlotType != eSlotType) continue;
            m_aActivePolicies.edit().erase(slot);
            break;
        }
    };

    if (eGovernment != GameCore::GovernmentTypes(-1)) {
        const auto* pGovernment = GameCore::Definitions::GetGovernmentDefinitions().At(
            static_cast<unsigned int>(eGovernment));
        const auto& governmentSlots = pGovernment->GetGovernmentSlotsReference();
        for (const auto*const& pSlotCount : governmentSlots) {
            const int iNum = pSlotCount->GetNumSlots();
            for (int iI = 0; iI < iNum; ++iI) {
                addActiveSlot(static_cast<GameCore::GovernmentSlotTypes>(
                    pSlotCount->GetSlotReference()->GetCollectionIndex()));
            }
        }
    }

    int iSize = static_cast<int>(m_aModifiedSlots.get().size());
    for (int iI = 0; iI < iSize; ++iI) {
        addActiveSlot(m_aModifiedSlots.get()[static_cast<size_t>(iI)].m_eSlotType);
    }
    iSize = static_cast<int>(m_aModifiedRemovedSlots.get().size());
    for (int iI = 0; iI < iSize; ++iI) {
        removeActiveSlot(m_aModifiedRemovedSlots.get()[static_cast<size_t>(iI)].m_eSlotType);
    }
    const auto& modifiers = m_aGovernmentTypeModifiedSlots.get();
    const GovernmentTypeSlotModifier* itr = modifiers.begin();
    for (; itr != modifiers.end(); ++itr) {
        if (itr->m_eGovernmentType != GetCurrentGovernment()) continue;
        for (int i = 0; i < (itr->m_iDelta < 0 ? -itr->m_iDelta : itr->m_iDelta); ++i) {
            if (itr->m_iDelta > 0) addActiveSlot(itr->m_eSlotType);
            else removeActiveSlot(itr->m_eSlotType);
        }
    }

    iSize = static_cast<int>(m_aReplacedSlots.get().size());
    for (int iI = 0; iI < iSize; ++iI) {
        const GameCore::GovernmentSlotTypes eReplacedSlot =
            m_aReplacedSlots.get()[static_cast<size_t>(iI)].m_eReplacedSlotType;
        ::Types::Vector<GameCore::Player::GovernmentSlot*,
            ::Types::LinearAlloc::Default<1, 0> > pToRemove;
        static_cast<void>(pToRemove);
        const unsigned int uiNumActivePolicies =
            static_cast<unsigned int>(m_aActivePolicies.get().size());
        for (unsigned int uiActivePolicyIndex = uiNumActivePolicies;
             uiActivePolicyIndex > 0; --uiActivePolicyIndex) {
            const unsigned int iSlot = uiActivePolicyIndex - 1;
            if (m_aActivePolicies.edit()[iSlot].m_eSlotType != eReplacedSlot) continue;
            m_aActivePolicies.edit().erase(m_aActivePolicies.edit().get_iterator(iSlot));
            addActiveSlot(m_aReplacedSlots.get()[static_cast<size_t>(iI)].m_eAddedSlotType);
            if (!m_aReplacedSlots.get()[static_cast<size_t>(iI)].m_bReplacesAll) break;
        }
    }

    auto slot = m_aActivePolicies.edit().begin();
    for (; slot != m_aActivePolicies.edit().end(); ++slot) {
        if (GetNumPolicySlotsOpen() < 2) break;
        const auto previous = GetAppropriatePreviousGovernmentPolicy(slot->m_eSlotType);
        if (previous.m_ePolicyType != GameCore::PolicyTypes(-1)
            && CanPolicyBeSlotted(previous.m_ePolicyType, eGovernment)) {
            slot->m_ePolicyType = previous.m_ePolicyType;
        }
    }
    m_pPlayer->GetSignals().OnCivicCompleted.Dispatch(GameCore::CivicTypes(-1));
}

// Linux XP2 RVA 0x2a757f0
void Culture::SetGovernmentTypeSlotModifier(GameCore::GovernmentTypes eGovernmentType,
        GameCore::GovernmentSlotTypes eSlotType, bool bAddSlot) {
    bool bNewEntry = true;
    auto modifier = m_aGovernmentTypeModifiedSlots.edit().begin();
    for (; modifier != m_aGovernmentTypeModifiedSlots.edit().end(); ++modifier) {
        if (modifier->m_eGovernmentType != eGovernmentType || modifier->m_eSlotType != eSlotType) continue;
        modifier->m_iDelta += static_cast<int>(bAddSlot) * 2 - 1;
        bNewEntry = false;
        break;
    }
    if (bNewEntry) {
        GovernmentTypeSlotModifier kEntry;
        kEntry.m_eGovernmentType = eGovernmentType;
        kEntry.m_eSlotType = eSlotType;
        kEntry.m_iDelta = static_cast<int>(bAddSlot) * 2 - 1;
        m_aGovernmentTypeModifiedSlots.edit().push_back(kEntry);
    }
    if (GetCurrentGovernment() == eGovernmentType) {
        StorePreviousGovernmentPolicies();
        ClearPolicies(GameCore::GovernmentSlotTypes(-1));
        BuildSlots(m_eCurrentGovernment.get());
        SetPolicyChangeMade(false);
        SetCivicCompletedThisTurn(true);
    }
}

// Linux XP2 RVA 0x2a758f0
void Culture::RemoveGovernmentTypeSlotModifier(GameCore::GovernmentTypes eGovernmentType,
        GameCore::GovernmentSlotTypes eSlotType, bool bAddSlot) {
    auto modifier = m_aGovernmentTypeModifiedSlots.edit().begin();
    for (; modifier != m_aGovernmentTypeModifiedSlots.edit().end(); ++modifier) {
        if (modifier->m_eGovernmentType != eGovernmentType || modifier->m_eSlotType != eSlotType) continue;
        modifier->m_iDelta += static_cast<int>(!bAddSlot) * 2 - 1;
        break;
    }
    if (GetCurrentGovernment() == eGovernmentType) {
        StorePreviousGovernmentPolicies();
        ClearPolicies(GameCore::GovernmentSlotTypes(-1));
        BuildSlots(m_eCurrentGovernment.get());
        SetPolicyChangeMade(false);
        SetCivicCompletedThisTurn(true);
    }
}

// Linux XP2 RVA 0x2a75fa0
bool Culture::CanSlotPolicy(GameCore::PolicyTypes ePolicy, int iSlotIndex) const {
    const auto policyIndex = GameCore::Types::GetIndex(ePolicy);
    const auto* policy = GameCore::Definitions::GetPolicyDefinitions().At(
        static_cast<unsigned int>(policyIndex));
    const auto ePolicyIndex = static_cast<GameCore::PolicyTypes>(policyIndex);
    if (!policy || IsPolicyBanned(ePolicyIndex) || IsPolicyActive(ePolicyIndex)
        || !CanPolicyBeSlotted(ePolicyIndex, GetCurrentGovernment())) {
        return false;
    }
    const auto& governmentSlotDefinitions = GameCore::Definitions::GetGovernmentSlotDefinitions();
    const auto* governmentSlot = governmentSlotDefinitions.At(static_cast<unsigned int>(
        m_aActivePolicies.get()[static_cast<size_t>(iSlotIndex)].m_eSlotType));
    if (!governmentSlot) return false;
    return static_cast<unsigned int>(
        m_aActivePolicies.get()[static_cast<size_t>(iSlotIndex)].m_eSlotType)
            == policy->GetSlotReference()->GetCollectionIndex()
        || governmentSlot->IsAllowsAnyPolicy();
}

// Linux XP2 RVA 0x2a75cb0
int Culture::GetPolicyToUnlock(GameCore::BuildingTypes eBuilding) const {
    const auto* building = GameCore::Definitions::GetBuildingDefinitions().At(
        static_cast<unsigned int>(eBuilding));
    if (!building) return -1;
    if (!building->IsUnlocksGovernmentPolicy().IsValid()) return -1;
    if (!building->IsUnlocksGovernmentPolicy().Get()) return -1;
    int iGovernment = -1;
    if (building->GetGovernmentTierRequirement()) {
        const auto* governmentTier = GameCore::Definitions::GetGovernmentTierDefinitions().Find(
            GameCore::Utilities::MakeHash(building->GetGovernmentTierRequirement()));
        if (governmentTier) {
            iGovernment = static_cast<int>(
                m_aLastGovernmentUsed.get()[governmentTier->GetCollectionIndex()]);
        }
    }
    if (iGovernment == -1) iGovernment = static_cast<int>(GetCurrentGovernment());
    const auto* government = GameCore::Definitions::GetGovernmentDefinitions().At(
        static_cast<unsigned int>(iGovernment));
    if (!government) return -1;
    const auto* policyReference = government->GetPolicyToUnlockReference();
    if (!policyReference) return -1;
    const int iPolicy = static_cast<int>(policyReference->GetCollectionIndex());
    if (HasPolicy(static_cast<GameCore::PolicyTypes>(iPolicy))) return -1;
    return iPolicy;
}

// Linux XP2 RVA 0x2a74e40
bool Culture::CanPolicyBeSlotted(GameCore::PolicyTypes ePolicy,
        GameCore::GovernmentTypes eGovernment) const {
    if (!IsPolicyUnlocked(ePolicy)) return false;

    const auto* policy = GameCore::Definitions::GetPolicyDefinitions().Find(
        static_cast<unsigned int>(ePolicy));
    const auto* policyXP1 = GameCore::Definitions::GetPolicy_XP1Definitions().Find(
        policy->GetTypeHash());
    if (policyXP1) {
        if (policyXP1->GetMinimumGameEra()) {
            GameCore::EraTypes eMinEra = static_cast<GameCore::EraTypes>(
                policyXP1->GetMinimumGameEraReference()->GetCollectionIndex());
            if (GetPlayer().GetEras().GetGameEra()
                < eMinEra) return false;
        }
        if (policyXP1->GetMaximumGameEra()) {
            GameCore::EraTypes eMaxEra = static_cast<GameCore::EraTypes>(
                policyXP1->GetMaximumGameEraReference()->GetCollectionIndex());
            if (GetPlayer().GetEras().GetGameEra()
                > eMaxEra) return false;
        }
        if (policyXP1->IsRequiresDarkAge() && !GetPlayer().GetEras().HasDarkAge()
            && !static_cast<bool>(GetPlayer().GetDynamicProperties().GetVariant(0x45c5bd3eu))) {
            return false;
        }
        if (policyXP1->IsRequiresGoldenAge() && !GetPlayer().GetEras().HasGoldenAge()) return false;
    }

    if (GetCurrentGovernment() != GameCore::GovernmentTypes(-1)) {
        const auto* government = GameCore::Definitions::GetGovernmentDefinitions().Find(
            static_cast<unsigned int>(GetCurrentGovernment()));
        if (government && government->GetPolicyToUnlockReference()
            && government->GetPolicyToUnlockReference()->GetCollectionIndex()
                == static_cast<unsigned int>(ePolicy)) {
            return false;
        }
    }

    bool bExclusivePolicy = false;
    const auto& exclusives = GameCore::Definitions::GetPolicy_GovernmentExclusive_XP2Definitions();
    for (const auto* exclusive : exclusives) {
        if (GameCore::Utilities::MakeHash(exclusive->GetPolicyType()) != policy->GetTypeHash()) continue;
        bExclusivePolicy = true;
        const GameCore::Definition::Government* government;
        if (eGovernment != GameCore::GovernmentTypes(-1)) {
            government = GameCore::Definitions::GetGovernmentDefinitions().Find(
                static_cast<unsigned int>(eGovernment));
        } else {
            if (GetCurrentGovernment() == GameCore::GovernmentTypes(-1)) continue;
            const auto& governmentDefinitions = GameCore::Definitions::GetGovernmentDefinitions();
            government = governmentDefinitions.Find(
                static_cast<unsigned int>(GetCurrentGovernment()));
        }
        if (government && government->GetGovernmentTypeHash()
            == GameCore::Utilities::MakeHash(exclusive->GetGovernmentType())) {
            return true;
        }
    }
    return !bExclusivePolicy;
}

// Linux XP2 RVA 0x2a759d0
bool Culture::IsPolicyUnlocked(GameCore::PolicyTypes ePolicy) const {
    if (HasPolicy(ePolicy)) return true;
    const auto* policy = GameCore::Definitions::GetPolicyDefinitions().Find(
        static_cast<unsigned int>(ePolicy));
    if (policy->IsExplicitUnlock()) return false;
    if (policy->IsRequiresGovernmentUnlock().IsValid()
        && policy->IsRequiresGovernmentUnlock().Get()) {
        return false;
    }
    const auto* prerequisiteCivic = policy->GetPrereqCivicReference();
    if (prerequisiteCivic
        && !HasCivic(static_cast<GameCore::CivicTypes>(prerequisiteCivic->GetCollectionIndex()))) {
        return false;
    }
    const auto* prerequisiteTech = policy->GetPrereqTechReference();
    if (prerequisiteTech) {
        const auto techIndex = prerequisiteTech->GetCollectionIndex();
        if (!GetPlayer().GetTechs().HasTech(static_cast<GameCore::TechTypes>(techIndex))) {
            return false;
        }
    }
    const auto* policyXP1 = GameCore::Definitions::GetPolicy_XP1Definitions().Find(
        policy->GetPolicyTypeHash());
    if (!policyXP1) return true;
    if (policyXP1->IsRequiresDarkAge() || policyXP1->IsRequiresGoldenAge()) {
        const auto currentEra = GameCore::Game::Eras::Get().GetCurrentEra();
        const auto startEra = GameCore::Types::GetIndex(
            GameCore::Context::Globals::GetConfiguration()->GetStartEra());
        if (currentEra == startEra) return false;
    }
    return true;
}

// Linux XP2 RVA 0x2a760c0
bool Culture::SlotPolicy(GameCore::PolicyTypes ePolicy, int iSlotIndex) {
    const auto ePolicyIndex = GameCore::Types::GetIndex(ePolicy);
    if (!CanSlotPolicy(ePolicyIndex, iSlotIndex)) return false;
    SetPolicyEnacted(ePolicyIndex);
    SetPolicyActive(ePolicyIndex, true);
    const auto eOldPolicy = m_aActivePolicies.get()[static_cast<size_t>(iSlotIndex)].m_ePolicyType;
    if (eOldPolicy != GameCore::PolicyTypes(-1)) {
        GameCore::Context::Globals::GetGame()->GetSignals().OnPolicyRetracted.Dispatch(
            m_pPlayer.edit(), eOldPolicy);
        SetPolicyActive(eOldPolicy, false);
    }
    m_aActivePolicies.edit()[static_cast<size_t>(iSlotIndex)].m_ePolicyType =
        ePolicyIndex;
    GameCore::Context::Globals::GetGame()->GetSignals().OnPolicyEnacted.Dispatch(
        m_pPlayer.edit(), ePolicyIndex);
    GameCore::Reporting::Event::Send(
        GameCore::Reporting::Event::Type(0x44855c91u), static_cast<int>(GetPlayer().GetID()),
        static_cast<int>(ePolicyIndex));
    return true;
}

// Linux XP2 RVA 0x2a76230
bool Culture::ClearPolicySlot(int iSlotIndex) {
    if (static_cast<int>(m_aActivePolicies.get().size()) <= iSlotIndex) return false;
    const auto ePolicy = m_aActivePolicies.get()[static_cast<size_t>(iSlotIndex)].m_ePolicyType;
    if (ePolicy == GameCore::PolicyTypes(-1)) return false;
    SetPolicyActive(ePolicy, false);
    m_aActivePolicies.edit()[static_cast<size_t>(iSlotIndex)].m_ePolicyType =
        GameCore::PolicyTypes(-1);
    GameCore::Context::Globals::GetGame()->GetSignals().OnPolicyRetracted.Dispatch(
        m_pPlayer.edit(), ePolicy);
    GameCore::Reporting::Event::Send(
        GameCore::Reporting::Event::Type(0x44855c91u), static_cast<int>(GetPlayer().GetID()),
        static_cast<int>(ePolicy));
    return true;
}

// Linux XP2 RVA 0x2a792e0
int Culture::ComputeTurnsUntilDominant(GameCore::PlayerTypes ePlayer) {
    auto* pOtherPlayer = &GameCore::Context::Globals::GetPlayer(ePlayer);
    const int iLastTurnStaycationers = pOtherPlayer->GetCulture().GetLastTurnStaycationers();
    const int iStaycationers = pOtherPlayer->GetCulture().GetStaycationers();
    const int iLastTurnTouristsTo = GetLastTurnTouristsTo();
    const int iTouristsTo = GetTouristsTo();
    int iTourismRate = iTouristsTo - iLastTurnTouristsTo;
    iTourismRate += iLastTurnStaycationers - iStaycationers;
    if (iLastTurnTouristsTo <= 0 || iTourismRate <= 0) return -1;
    return (iStaycationers + 1 - iTouristsTo) / iTourismRate + 1;
}

// Linux XP2 RVA 0x2a79360
int Culture::GetTurnsUntilVictory() const {
    const auto ePlayer = GetPlayer().GetID();
    const auto eTeam = GetPlayer().GetTeam();
    const auto& aliveMajors = GameCore::Player::Manager::GetInstance().GetAliveMajors();
    auto player = aliveMajors.begin();
    const auto playerEnd = aliveMajors.end();
    int iTurns = -1;
    for (; player != playerEnd; ++player) {
        const auto eOtherPlayer = (*player)->GetID();
        if (eTeam != (*player)->GetTeam()) {
            const int iTurnsUntilDominant = GetTurnsUntilDominant(eOtherPlayer);
            iTurns = iTurnsUntilDominant < iTurns ? iTurns : iTurnsUntilDominant;
            if (iTurnsUntilDominant == -1) return -1;
        }
    }
    return iTurns;
}

// Linux XP2 RVA 0x2a79610
void Culture::OnBuildingConstructed(GameCore::City::Instance * pCity,
        GameCore::BuildingTypes eBuilding, int, bool bOriginalConstruction) {
    const auto eOwner = pCity->GetOwner();
    if (eOwner != GetPlayer().GetID() || !bOriginalConstruction) return;
    if (GetFreeCivicBoostWonderEra() <= 0) return;
    const auto* pBuilding = GameCore::Definitions::GetBuildingDefinitions().Find(
        static_cast<unsigned int>(eBuilding));
    if (!pBuilding || !pBuilding->IsIsWonder()) return;
    const auto eEra = GameCore::Rules::Era::Get().GetEraOfPrereqs(eBuilding);
    if (eEra == GameCore::EraTypes(-1)) return;
    GrantRandomBoostsByEra(GetFreeCivicBoostWonderEra(), eEra, eEra);
}

// Linux XP2 RVA 0x2a796c0
void Culture::OnPlayerCreatesBuilding(GameCore::City::Instance * pCity,
        GameCore::BuildingTypes eBuilding, int, bool) {
    const auto eOwner = pCity->GetOwner();
    if (eOwner != m_pPlayer->GetID()) return;
    const int iPolicy = GetPolicyToUnlock(eBuilding);
    if (iPolicy == -1) return;
    const auto ePolicy = static_cast<GameCore::PolicyTypes>(iPolicy);
    GameCore::Reporting::Event::Send(
        GameCore::Reporting::Event::Type(0x607bbe26u), static_cast<int>(m_pPlayer->GetID()),
        static_cast<int>(ePolicy));
    UnlockPolicy(ePolicy);
    SetPolicyChangeMade(false);
    SetCivicCompletedThisTurn(true);
}

// Linux XP2 RVA 0x2a79760
void Culture::OnPlayerBuildingDestroyed(GameCore::City::Instance * pCity,
        GameCore::BuildingTypes eBuilding, int, bool) {
    const auto eOwner = pCity->GetOwner();
    if (eOwner != m_pPlayer->GetID()) return;
    const auto* pBuilding = GameCore::Definitions::GetBuildingDefinitions().At(
        static_cast<unsigned int>(eBuilding));
    if (!pBuilding || !pBuilding->IsUnlocksGovernmentPolicy().IsValid()
        || !pBuilding->IsUnlocksGovernmentPolicy().Get()) {
        return;
    }
    const char* tierRequirement = pBuilding->GetGovernmentTierRequirement();
    if (!tierRequirement) return;
    const auto& governmentTiers = GameCore::Definitions::GetGovernmentTierDefinitions();
    const auto* governmentTier = governmentTiers.Find(GameCore::Utilities::MakeHash(
        pBuilding->GetGovernmentTierRequirement()));
    const auto& governments = governmentTier->GetGovernmentsOfTier();
    auto government = governments.begin();
    const auto governmentEnd = governments.end();
    for (; government != governmentEnd; ++government) {
        const auto* governmentDefinition = *government;
        if (!governmentDefinition) continue;
        if (!governmentDefinition->GetPolicyToUnlockReference()) continue;
        const auto ePolicy = static_cast<GameCore::PolicyTypes>(
            governmentDefinition->GetPolicyToUnlockReference()->GetCollectionIndex());
        if (!HasPolicy(ePolicy)) continue;
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0x20abbc3bu),
            static_cast<int>(m_pPlayer->GetID()), static_cast<int>(ePolicy));
        LockPolicy(ePolicy);
        if (!IsPolicyActive(ePolicy)) continue;
        int iSlot = 0;
        for (; iSlot < static_cast<int>(m_aActivePolicies.get().size()); ++iSlot) {
            if (m_aActivePolicies.get()[static_cast<size_t>(iSlot)].m_ePolicyType != ePolicy) continue;
            ClearPolicySlot(iSlot);
            SetPolicyChangeMade(false);
            break;
        }
    }
}

// Linux XP2 RVA 0x2a794e0
void Culture::OnPlayerCivicCulturevated(GameCore::Player::Instance * pPlayer,
        GameCore::CivicTypes eCivic) {
    if (!pPlayer || !pPlayer->IsMajor() || HasCivic(eCivic)
        || GetPlayer().IsMajor() || GetPlayer().IsBarbarian()) {
        return;
    }
    const int iAliveMajors = GameCore::Player::Manager::GetInstance().GetAliveMajorsCount();
    int iRequiredMajors = (iAliveMajors * 50 + 50) / 100;
    if (iRequiredMajors < 1) iRequiredMajors = 1;
    const auto& aliveMajors = GameCore::Player::Manager::GetInstance().GetAliveMajors();
    int iKnownMajors = 0;
    auto major = aliveMajors.begin();
    const auto majorEnd = aliveMajors.end();
    for (; major != majorEnd; ++major) {
        iKnownMajors += (*major)->GetCulture().HasCivic(eCivic);
    }
    if (iKnownMajors >= iRequiredMajors) {
        SetCulturalProgress(eCivic, GameCore::FixedPoint(GetCultureCost(eCivic) - 1));
    }
}

// Linux XP2 RVA 0x2a72a70
void Culture::CheckForDominance() {
    const int iTourists = GetTouristsTo();
    const auto ePlayer = GetPlayer().GetID();
    const auto eTeam = GetPlayer().GetTeam();
    const auto& aliveMajors = GameCore::Player::Manager::GetInstance().GetAliveMajors();
    auto major = aliveMajors.begin();
    const auto majorEnd = aliveMajors.end();
    for (; major != majorEnd; ++major) {
        const auto eOtherPlayer = (*major)->GetID();
        if ((*major)->GetTeam() == eTeam || !GetPlayer().GetDiplomacy().HasMet(eOtherPlayer)) {
            SetDominantOver(eOtherPlayer, false);
            SetTurnsUntilDominant(eOtherPlayer, -1);
            continue;
        }

        const int iStaycationers = (*major)->GetCulture().GetStaycationers();
        if (iTourists > iStaycationers) {
            SetTurnsUntilDominant(eOtherPlayer, 0);
            if (IsDominantOver(eOtherPlayer)) continue;
            SetDominantOver(eOtherPlayer, true);

            Localization::String szMessage;
            Localization::String szSummary;
            {
                const auto lookup = Localization::Lookup(
                    "LOC_NOTIFICATION_MY_DOMINANT_CULTURE_MESSAGE");
                szMessage = lookup;
            }
            {
                const auto lookup = Localization::Lookup(
                    "LOC_NOTIFICATION_MY_DOMINANT_CULTURE_SUMMARY");
                szSummary = lookup;
            }
            szSummary << GameCore::Context::Globals::GetConfiguration()->
                GetPlayerConfiguration(static_cast<unsigned int>(eOtherPlayer)).
                GetCivilizationShortDescription();
            GameCore::Reporting::Notification::Send(
                ePlayer, GameCore::Reporting::Notification::Type(0xf813f600u),
                GameCore::PlotCoord(), szMessage, szSummary);

            {
                const auto lookup = Localization::Lookup(
                    "LOC_NOTIFICATION_OTHER_DOMINANT_CULTURE_MESSAGE");
                szMessage = lookup;
            }
            {
                const auto lookup = Localization::Lookup(
                    "LOC_NOTIFICATION_OTHER_DOMINANT_CULTURE_SUMMARY");
                szSummary = lookup;
            }
            szSummary << GameCore::Context::Globals::GetConfiguration()->
                GetPlayerConfiguration(static_cast<unsigned int>(ePlayer)).
                GetCivilizationShortDescription();
            GameCore::Reporting::Notification::Send(
                eOtherPlayer, GameCore::Reporting::Notification::Type(0x14b5c70du),
                GameCore::PlotCoord(), szMessage, szSummary);
        } else if (iTourists < iStaycationers) {
            SetDominantOver(eOtherPlayer, false);
            const int iTurnsUntilDominant = ComputeTurnsUntilDominant(eOtherPlayer);
            SetTurnsUntilDominant(eOtherPlayer,
                iTurnsUntilDominant < -1 ? -1 : iTurnsUntilDominant);
        }
    }

    auto* pGame = GameCore::Context::Globals::GetGame();
    if (!pGame) return;
    auto& victoryManager = pGame->GetVictoryManager();
    const auto eVictory = GameCore::VictoryTypes(
        GameCore::Utilities::MakeHash("VICTORY_CULTURE"));
    if (victoryManager.GetWinningTeam() != GameCore::TeamTypes(-1)
        || !victoryManager.IsVictoryEnabled(eVictory)) {
        return;
    }
    const int iTurnsUntilVictory = GetTurnsUntilVictory();
    if (static_cast<unsigned int>(iTurnsUntilVictory) > 10) return;

    Localization::String szMessage;
    Localization::String szSummary;
    {
        const auto lookup = Localization::Lookup(
            "LOC_NOTIFICATION_MY_CULTURE_VICTORY_SOON_MESSAGE");
        szMessage = lookup;
    }
    {
        const auto lookup = Localization::Lookup(
            "LOC_NOTIFICATION_MY_CULTURE_VICTORY_SOON_SUMMARY");
        szSummary = lookup;
    }
    GameCore::Reporting::Notification::Send(
        GetPlayer().GetID(), GameCore::Reporting::Notification::Type(0xe5c810cau),
        GameCore::PlotCoord(), szMessage, szSummary);

    const auto& victoryMajors = GameCore::Player::Manager::GetInstance().GetAliveMajors();
    auto victoryMajor = victoryMajors.begin();
    const auto victoryMajorEnd = victoryMajors.end();
    for (; victoryMajor != victoryMajorEnd; ++victoryMajor) {
        if (!GetPlayer().GetDiplomacy().HasMet((*victoryMajor)->GetID())) continue;
        {
            const auto lookup = Localization::Lookup(
                "LOC_NOTIFICATION_OTHER_CULTURE_VICTORY_SOON_MESSAGE");
            szMessage = lookup;
        }
        {
            const auto lookup = Localization::Lookup(
                "LOC_NOTIFICATION_OTHER_CULTURE_VICTORY_SOON_SUMMARY");
            szSummary = lookup;
        }
        szSummary << GameCore::Context::Globals::GetConfiguration()->
            GetPlayerConfiguration(static_cast<unsigned int>(GetPlayer().GetID())).
            GetCivilizationShortDescription();
        GameCore::Reporting::Notification::Send(
            (*victoryMajor)->GetID(), GameCore::Reporting::Notification::Type(0x63eaf28cu),
            GameCore::PlotCoord(), szMessage, szSummary);
    }
}

// Linux XP2 RVA 0x2a727f0
void Culture::DistributeTourists() {
    int iTotalLifetimeTourism = 0;
    for (auto& kLocation : m_aTourismLocations.edit()) {
        kLocation.m_aTouristCounts.clear();
        iTotalLifetimeTourism += kLocation.m_iLifetimeTourism;
    }

    eastl::vector<int, eastl::allocator> aTouristsFrom;
    aTouristsFrom.clear();
    aTouristsFrom.resize(64, 0);
    int iTotalTourists = 0;
    const auto& aliveMajors = GameCore::Player::Manager::GetInstance().GetAliveMajors();
    for (auto * const & majorCiv : aliveMajors) {
        if (majorCiv->GetID() != GetPlayer().GetID() && majorCiv->IsAlive()) {
            const int iTourists = GetTouristsFrom(majorCiv->GetID());
            aTouristsFrom[static_cast<unsigned int>(majorCiv->GetID())] = iTourists;
            iTotalTourists += iTourists;
        }
    }
    if (iTotalLifetimeTourism <= 0 || iTotalTourists <= 0) return;

    // Linux XP2 RVA 0x2a7dae0
    const auto compareLocations = [](const GameCore::Player::TourismLocation& first,
            const GameCore::Player::TourismLocation& second) {
        return first.m_iLifetimeTourism > second.m_iLifetimeTourism;
    };
    eastl::sort(m_aTourismLocations.edit().begin(), m_aTourismLocations.edit().end(),
        compareLocations);
    int iLeftToAssign = iTotalTourists;
    for (auto& kLocation : m_aTourismLocations.edit()) {
        const int iAmountForRounding = iTotalLifetimeTourism >> 1;
        const int iTouristsHere =
            (kLocation.m_iLifetimeTourism * iTotalTourists + iAmountForRounding)
            / iTotalLifetimeTourism;
        GameCore::Player::TouristCount kCount;
        kCount.m_ePlayerTouristsFrom = GameCore::PlayerTypes(-1);
        if (iTouristsHere <= 0) {
            kCount.m_iTouristCount = 1;
        } else if (iLeftToAssign <= iTouristsHere) {
            kCount.m_iTouristCount = iLeftToAssign;
        } else {
            kCount.m_iTouristCount = iTouristsHere;
        }
        kLocation.m_aTouristCounts.push_back(kCount);
        iLeftToAssign -= kCount.m_iTouristCount;
        if (iLeftToAssign <= 0) return;
    }
    if (m_aTourismLocations.get().size() > 0) {
        m_aTourismLocations.edit()[0].m_aTouristCounts[0].m_iTouristCount += iLeftToAssign;
    }
}

// Linux XP2 RVA 0x2a79960
int Culture::GetTheoreticalTouristsFrom(const GameCore::Player::Instance * pkPlayer) const {
    int iTotalTourists = 0;
    const int iWasEverAliveMajors =
        GameCore::Player::Manager::GetInstance().GetWasEverAliveMajorsCount();
    if (iWasEverAliveMajors <= 0) return 0;
    const auto& aliveMajors = GameCore::Player::Manager::GetInstance().GetAliveMajors();
    auto major = aliveMajors.begin();
    const auto majorEnd = aliveMajors.end();
    for (; major != majorEnd; ++major) {
        const int iTourismToMoveCitizen =
            GameCore::Context::Globals::GetParameters()->TOURISM_TOURISM_TO_MOVE_CITIZEN();
        const auto eMajor = (*major)->GetID();
        if (eMajor == pkPlayer->GetID()) continue;
        const bool bHasMet = pkPlayer->GetDiplomacy().HasMet((*major)->GetID());
        if (iTourismToMoveCitizen < 0 || !bHasMet) continue;
        const auto xTourism = (*major)->GetCulture().GetTourismOn(pkPlayer->GetID());
        const int iTourists = xTourism.AsInt() / iTourismToMoveCitizen / iWasEverAliveMajors;
        iTotalTourists += iTourists;
    }
    return iTotalTourists;
}

// Linux XP2 RVA 0x2a791b0
int Culture::ComputeTouristsFrom(const GameCore::Player::Instance * pkPlayer) const {
    const int iCulturePerCitizen =
        GameCore::Context::Globals::GetParameters()->TOURISM_CULTURE_PER_CITIZEN();
    if (iCulturePerCitizen <= 0) return 0;
    const int iTourismToMoveCitizen =
        GameCore::Context::Globals::GetParameters()->TOURISM_TOURISM_TO_MOVE_CITIZEN();
    if (iTourismToMoveCitizen <= 0) return 0;
    const int iWasEverAliveMajors =
        GameCore::Player::Manager::GetInstance().GetWasEverAliveMajorsCount();
    if (iWasEverAliveMajors <= 0) return 0;
    const int iCitizens = pkPlayer->GetCulture().GetLifetimeCulture().AsInt()
        / GameCore::Context::Globals::GetParameters()->TOURISM_CULTURE_PER_CITIZEN();
    const int iTheoreticalTourists = GetTheoreticalTouristsFrom(pkPlayer);
    const int iWasEverAliveMajorsAgain =
        GameCore::Player::Manager::GetInstance().GetWasEverAliveMajorsCount();
    const int iTourists = GetPlayer().GetCulture().GetTourismOn(pkPlayer->GetID()).AsInt()
        / GameCore::Context::Globals::GetParameters()->TOURISM_TOURISM_TO_MOVE_CITIZEN()
        / iWasEverAliveMajorsAgain;
    if (iCitizens < iTheoreticalTourists) {
        return iTourists * iCitizens / std::max(1, iTheoreticalTourists);
    }
    return iTourists;
}

// Linux XP2 RVA 0x2a78be0
GameCore::FixedPoint Culture::ComputeTourismOn(GameCore::PlayerTypes ePlayer) const {
    GameCore::FixedPoint xTourismThisTurn(0);
    const auto& kGovernments = GameCore::Definitions::GetGovernmentDefinitions();
    const auto eMyReligion = GetPlayer().GetReligion().GetReligionTypeCreated();
    auto& kPlayer = GameCore::Context::Globals::GetPlayer(ePlayer);
    const auto eTheirReligion = kPlayer.GetReligion().GetReligionInMajorityOfCities();
    const bool bSameOrMissingReligion = eMyReligion == GameCore::ReligionTypes(-1)
        || eTheirReligion == GameCore::ReligionTypes(-1) || eMyReligion == eTheirReligion;

    auto city = GetPlayer().GetCities().Begin();
    for (; city != GetPlayer().GetCities().End(); ++city) {
        int iReligiousTourism = city->GetCulture().GetReligiousTourism();
        if (iReligiousTourism > 0) {
            const int iReduction = kPlayer.GetCulture().GetReligiousTourismReduction();
            if (iReduction > 0 && !IsAlwaysFullReligiousTourism()) {
                iReligiousTourism = iReligiousTourism * (100 - iReduction) / 100;
            }
            if (!bSameOrMissingReligion) {
                const int iReduction = GameCore::Context::Globals::GetParameters()->
                    TOURISM_DIFFERENT_RELIGION_REDUCTION();
                iReligiousTourism = iReligiousTourism * (100 - iReduction) / 100;
            }
        }

        int iCityTourism = iReligiousTourism + city->GetCulture().GetNonreligiousTourism();
        if (iCityTourism <= 0) continue;

        const auto eCityMinEra = city->GetCulture().GetMinEraEnhancedTourism();
        if (eCityMinEra != GameCore::EraTypes(-1)) {
            const auto* pOtherEra = GameCore::Definitions::GetEraDefinitions().At(
                static_cast<unsigned int>(kPlayer.GetEras().GetEra()));
            const auto* pCityEra = GameCore::Definitions::GetEraDefinitions().At(static_cast<unsigned int>(
                city->GetCulture().GetMinEraEnhancedTourism()));
            if (pOtherEra && pCityEra
                && pOtherEra->GetChronologyIndex() >= pCityEra->GetChronologyIndex()) {
                iCityTourism = iCityTourism
                    * (100 + city->GetCulture().GetEnhancedTourismModifier()) / 100;
            }
        }
        xTourismThisTurn += GameCore::FixedPoint(iCityTourism);
    }

    if (xTourismThisTurn > GameCore::FixedPoint(0)) {
        int iModifiers = 0;
        if (GameCore::Trade::Manager::Get().HasAnyRoute(GetPlayer().GetID(), kPlayer.GetID())) {
            iModifiers += GameCore::Context::Globals::GetParameters()->
                TOURISM_TRADE_ROUTE_BONUS();
            iModifiers += GetExtraTradeRouteTourismModifier();
        }
        if (GetPlayer().GetDiplomacy().HasOpenBordersFrom(ePlayer)) {
            iModifiers += GameCore::Context::Globals::GetParameters()->
                TOURISM_OPEN_BORDERS_BONUS();
        }

        const auto eMyGovernment = GetPlayer().GetCulture().GetCurrentGovernment();
        const auto eTheirGovernment = kPlayer.GetCulture().GetCurrentGovernment();
        if (eMyGovernment != GameCore::GovernmentTypes(-1)
            && eTheirGovernment != GameCore::GovernmentTypes(-1)
            && eMyGovernment != eTheirGovernment) {
            const int iIntolerance =
                kGovernments.At(static_cast<unsigned int>(eMyGovernment))->
                    GetOtherGovernmentIntolerance()
                + kGovernments.At(static_cast<unsigned int>(eTheirGovernment))->
                    GetOtherGovernmentIntolerance();
            iModifiers += iIntolerance * GameCore::Context::Globals::GetParameters()->
                TOURISM_CONFLICTING_GOVERNMENT_MULTIPLIER();
        }

        const auto& kEconomicManager = GameCore::Game::Economic::Manager::Get();
        if (kEconomicManager.IsAllowedToUse(GetPlayer().GetID())) {
            const int iMonopolyTourism = kEconomicManager.GetTourismFromMonopolies(GetPlayer().GetID());
            if (iMonopolyTourism > 0) iModifiers += iMonopolyTourism;
        }

        iModifiers -= kPlayer.GetCulture().GetOverallTourismReduction();
        if (iModifiers < -100) iModifiers = -100;
        xTourismThisTurn = xTourismThisTurn * GameCore::FixedPoint(100 + iModifiers)
            / GameCore::FixedPoint(100);
    }
    xTourismThisTurn += m_axCachedAllianceTourismBonus.get();
    return xTourismThisTurn;
}

// Linux XP2 RVA 0x2a79140
void Culture::RecomputeTourismOn(GameCore::PlayerTypes ePlayer) {
    auto& otherPlayer = GameCore::Context::Globals::EditPlayer(ePlayer);
    const int iNewTourists = ComputeTouristsFrom(&otherPlayer);
    const int iPreviousTourists = GetTouristsFrom(ePlayer);
    m_aTouristsFrom.edit()[static_cast<unsigned int>(ePlayer)] = iNewTourists;
    otherPlayer.EditCulture().ChangeStaycationers(iPreviousTourists - iNewTourists);
}

// Linux XP2 RVA 0x2a72450
bool Culture::ChangeCulturalProgress(GameCore::CivicTypes eCivic, GameCore::FixedPoint xChange) {
    bool bCompleted = false;
    const auto civicIndex = GameCore::Types::GetIndex(eCivic);
    const auto* civic = GameCore::Definitions::GetCivicDefinitions().At(
        static_cast<unsigned int>(civicIndex));
    const auto& gameCulture = GameCore::Game::Culture::Get();
    bool bConvertToOverflow = false;
    if (civicIndex != GameCore::CivicTypes(-1) && civic && gameCulture.HasCivic(civicIndex)
        && (!HasCivic(civicIndex) || civic->IsRepeatable())) {
        const GameCore::FixedPoint xProgress =
            m_axCulturalProgress.get()[static_cast<size_t>(civicIndex)] + xChange;
        const GameCore::FixedPoint xCultureCost(GetCultureCost(civicIndex));
        bConvertToOverflow = xProgress > xCultureCost;
        if (bConvertToOverflow) m_xCulturalOverflow = xProgress - xCultureCost;
        bCompleted = SetCulturalProgress(civicIndex, xProgress);
        return bCompleted;
    }
    m_xCulturalOverflow += xChange;
    GameCore::Reporting::Event::Send(
        GameCore::Reporting::Event::Type(0x8aba2360u), static_cast<int>(GetPlayer().GetID()));
    return false;
}

// Linux XP2 RVA 0x2a76d90
bool Culture::SetCulturalProgress(GameCore::CivicTypes eCivic, GameCore::FixedPoint xNewValue) {
    const auto eCivicIndex = GameCore::Types::GetIndex(eCivic);
    const auto& kGameCulture = GameCore::Game::Culture::Get();
    bool bCompleted;
    if (kGameCulture.HasCivic(eCivicIndex)) {
        const GameCore::FixedPoint xCapped = xNewValue
            < GameCore::FixedPoint(GetCultureCost(eCivicIndex))
            ? xNewValue : GameCore::FixedPoint(GetCultureCost(eCivicIndex));
        xNewValue = xCapped;
        GameCore::FixedPoint xDelta = xNewValue
            - m_axCulturalProgress.edit()[static_cast<size_t>(eCivicIndex)];
        m_axCulturalProgress.edit()[static_cast<size_t>(eCivicIndex)] = xNewValue;
        if (xDelta > GameCore::FixedPoint(0)) {
            m_xLifetimeCulture = m_xLifetimeCulture.get() + xDelta;
            const int iTourismGlobal =
                GameCore::Context::Globals::GetParameters()->TOURISM_CULTURE_PER_CITIZEN();
            int iExpectedStaycationers;
            if (iTourismGlobal > 0) {
                iExpectedStaycationers = m_xLifetimeCulture.get().AsInt() / iTourismGlobal
                    - GetTotalTouristsFromMyCiv();
            } else {
                iExpectedStaycationers = 0;
            }
            m_iStaycationers = std::move(iExpectedStaycationers);
        }

        if (m_axCulturalProgress.get()[static_cast<size_t>(eCivicIndex)]
            >= GameCore::FixedPoint(GetCultureCost(eCivicIndex))) {
            SetCivic(eCivicIndex, true);
            m_axCulturalProgress.edit()[static_cast<size_t>(eCivicIndex)] = 0;
            GameCore::Reporting::Event::Send(
                GameCore::Reporting::Event::Type(0x87667464u),
                static_cast<int>(GetPlayer().GetID()), static_cast<int>(eCivicIndex));

            {
                Data::TypedVariantVectorMap kVarMap;
                kVarMap.SetVariant(0xe4d94f18u, static_cast<int>(eCivicIndex));
                const GameCore::Definition::CivicCollection& kCivicDefinitions =
                    GameCore::Definitions::GetCivicDefinitions();
                Localization::String szSummary;
                Localization::String szMessage;
                szMessage = static_cast<const Localization::String&>(
                    Localization::Lookup("LOC_NOTIFICATION_CIVIC_DISCOVERED_MESSAGE"));
                szSummary = static_cast<const Localization::String&>(
                    Localization::Lookup("LOC_NOTIFICATION_CIVIC_DISCOVERED_SUMMARY"));
                szMessage << kCivicDefinitions.At(static_cast<unsigned int>(eCivicIndex))->GetName();
                szSummary << kCivicDefinitions.At(static_cast<unsigned int>(eCivicIndex))->GetName();
                GameCore::Reporting::Notification::Send(
                    GetPlayer().GetID(), GameCore::Reporting::Notification::Type(0xb73826b0u),
                    szMessage, szSummary, kVarMap);
            }

            m_bCivicCompletedThisTurn = true;
            m_eCivicCompletedThisTurn = eCivicIndex;
            bCompleted = true;
            if (GetProgressingCivic() == eCivicIndex) {
                auto& civicQueue = m_kCivicQueue.edit();
                do {
                    civicQueue.PopFront();
                } while (civicQueue.GetSize() && HasCivic(*civicQueue.Front()));
            }
        } else {
            GameCore::Reporting::Event::Send(
                GameCore::Reporting::Event::Type(0xc5613042u),
                static_cast<int>(GetPlayer().GetID()), static_cast<int>(eCivicIndex));
            bCompleted = false;
        }
    } else {
        bCompleted = false;
    }
    CheckGovernmentNotifications();
    return bCompleted;
}

// Linux XP2 RVA 0x2a725c0
void Culture::RecordTourism() {
    auto& cities = EditPlayer().EditCities();
    auto city = cities.Begin();
    while (city != cities.End()) {
        city->EditCulture().RecordTourism();
        ++city;
    }
    GameCore::Game::NationalParks::Edit().RecordTourismFromParks(m_pPlayer->GetID());
}

// Linux XP2 RVA 0x2a726a0
void Culture::ApplyTourism() {
    GetPlayer().GetReligion().GetReligionTypeCreated();
    const auto& aliveMajors = GameCore::Player::Manager::GetInstance().GetAliveMajors();
    auto major = aliveMajors.begin();
    const auto majorEnd = aliveMajors.end();
    for (; major != majorEnd; ++major) {
        if (!GetPlayer().GetDiplomacy().HasMet((*major)->GetID())) continue;
        const GameCore::FixedPoint xAllianceTourism = GetPlayer().GetDiplomacy().GetTourismFromAlliances();
        m_axCachedAllianceTourismBonus.edit() = xAllianceTourism;
        const GameCore::FixedPoint xTourismThisTurn = ComputeTourismOn((*major)->GetID());
        ChangeTourismOn((*major)->GetID(), xTourismThisTurn);
        RecomputeTourismOn((*major)->GetID());
    }
}

// Linux XP2 RVA 0x2a6f5e0
void Culture::Reset() {
    m_eCurrentGovernment = GameCore::GovernmentTypes(-1);
    m_ePostAnarchyGovernment = GameCore::GovernmentTypes(-1);
    m_iTurnAdopted = 0;
    m_iAnarchyEndTurn = -1;
    m_bGovernmentChangeConsidered = false;

    const auto governmentCount = GameCore::Definitions::GetGovernmentDefinitions().GetCount();
    m_abGovernmentUnlocked.edit().clear();
    m_abGovernmentUnlocked.edit().resize(governmentCount, false);
    m_aiGovernmentUsageCount.edit().clear();
    m_aiGovernmentUsageCount.edit().resize(governmentCount, 0);
    m_aLastGovernmentUsed.edit().clear();
    m_aLastGovernmentUsed.edit().resize(
        GameCore::Definitions::GetGovernmentTierDefinitions().GetCount(), GameCore::GovernmentTypes(-1));

    const auto policyCount = GameCore::Definitions::GetPolicyDefinitions().GetCount();

    m_aActivePolicies.edit().clear();
    m_aPreviousGovernmentPolicies.edit().clear();
    m_aModifiedSlots.edit().clear();
    m_aModifiedRemovedSlots.edit().clear();
    m_aReplacedSlots.edit().clear();
    m_aGovernmentTypeModifiedSlots.edit().clear();

    m_abPolicyUnlocked.edit().clear();
    m_abPolicyUnlocked.edit().resize(policyCount, false);
    m_abPolicyPurchased.edit().clear();
    m_abPolicyPurchased.edit().resize(policyCount, false);
    m_abPolicyHasBeenEnacted.edit().clear();
    m_abPolicyIsInPlace.edit().clear();
    m_abPolicyHasBeenEnacted.edit().resize(policyCount, false);
    m_abPolicyIsInPlace.edit().resize(policyCount, false);
    m_abPolicyBanned.edit().resize(policyCount, false);

    m_uiCivicArraySize = GameCore::Game::Culture::Get().GetNumCivics();
    m_abHasCivic.edit().clear();
    m_abHasCivic.edit().resize(m_uiCivicArraySize.get(), false);
    m_abBoostTriggered.edit().clear();
    m_abBoostTriggered.edit().resize(m_uiCivicArraySize.get(), false);
    m_axCulturalProgress.edit().clear();
    m_axCulturalProgress.edit().resize(m_uiCivicArraySize.get(), GameCore::FixedPoint(0));
    m_kCivicQueue.edit().Clear();

    m_xCulturalOverflow = GameCore::FixedPoint(0);
    m_xCultureRateChange = GameCore::FixedPoint(0);
    m_bCivicCompletedThisTurn = false;
    m_eCivicCompletedThisTurn = GameCore::CivicTypes(-1);
    m_iTurnLastPolicyChange = -1;
    m_iModifiedBoost = 0;
    m_iNumRandomCivicBoostsOnNewEra = 0;
    m_iFreeCivicBoostWonderEra = 0;

    m_axTourismOn.edit().clear();
    m_axTourismOn.edit().resize(64, GameCore::FixedPoint(0));
    m_abDominantOver.edit().clear();
    m_abDominantOver.edit().resize(64, false);
    m_aiTurnsUntilDominant.edit().clear();
    m_aiTurnsUntilDominant.edit().resize(64, -1);
    m_iTourismModifier = 0;
    m_axCachedAllianceTourismBonus = GameCore::FixedPoint(0);
    m_axCachedAllianceCultureBonus = GameCore::FixedPoint(0);
    m_iReligiousTourismReduction = 0;
    m_iOverallTourismReduction = 0;
    m_bAlwaysFullReligiousTourism = 0;
    m_xLifetimeCulture = GameCore::FixedPoint(0);
    m_iStaycationers = 0;
    m_iLastTurnStaycationers = 0;
    m_iLastTurnTouristsTo = 0;
    m_aTouristsFrom.edit().clear();
    m_aTouristsFrom.edit().resize(64, 0);
    m_iExtraTradeRouteTourismModifier = 0;
    m_eAutoThemedBuilding = GameCore::BuildingTypes(-1);
    m_aTourismLocations.edit().clear();
    m_aCultureBombTriggers.edit().clear();
    m_aTourismIntoFavor.edit().clear();
    m_bCultureBombConvertsCity = false;
    m_aUnlockFeatures.edit().clear();
    m_xTourismNationalParksModifier = GameCore::FixedPoint(0);

    const auto& greatWorkObjectTypes = GameCore::Definitions::GetGreatWorkObjectTypeDefinitions();
    m_aGreatWorkObjectTourismModifiers.edit().clear();
    auto greatWorkObjectType = greatWorkObjectTypes.begin();
    const auto greatWorkObjectTypeEnd = greatWorkObjectTypes.end();
    for (; greatWorkObjectType != greatWorkObjectTypeEnd; ++greatWorkObjectType) {
        GreatWorkObjectTourismModifier modifier;
        modifier.m_eGreatWorkObjectType = static_cast<GameCore::GreatWorkObjectTypes>(
            (*greatWorkObjectType)->GetCollectionIndex());
        m_aGreatWorkObjectTourismModifiers.edit().push_back(modifier);
    }
    m_aPolicyFavorList.edit().clear();
    m_aBuildingFavorList.edit().clear();
    m_iOtherGovernmentIntoleranceMultiplier = GameCore::FixedPoint(1);
    m_iOtherGovernmentIntoleranceModifier = 0;
    m_iNumCivicsRepeated = 0;
    m_iAutoThemedBuildingsWithXSlots = 0x7fffffff;
    m_iAutoThemedWondersWithXSlots = 0x7fffffff;
    m_iAllGreatWorksTourismModifier = 0;
    m_iAllGreatWorksYieldModifier = 0;
}

} // namespace GameCore::Player
