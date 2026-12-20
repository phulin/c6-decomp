#include "FAutoVariableAccess.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Game/Culture.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameAttribute.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/Improvement_Tourism.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/StartingCivic.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/GovernmentSlot.hpp"
#include "GameCore/Player/GovernmentSlotReplacement.hpp"
#include "GameCore/Player/GovernmentTypeSlotModifier.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Utilities/Queue.hpp"
#include "Localization/String.hpp"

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

// Linux XP2 RVA 0x203b960
GameCore::Player::Culture::CivicQueue & Culture::EditCivicQueue() {
    return m_kCivicQueue.edit();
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

// Linux XP2 RVA 0x2a80080
const GameCore::Player::Instance & Culture::GetPlayer() const {
    return *m_pPlayer;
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

// Linux XP2 RVA 0x2a80c00
GameCore::Player::Instance & Culture::EditPlayer() {
    return *m_pPlayer;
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

// Linux XP2 RVA 0x27cb5a0
int GameCore::Player::Culture::GetAnarchyEndTurn() const { return m_iAnarchyEndTurn.get(); }

// Linux XP2 RVA 0x2a75f10
int GameCore::Player::Culture::GetEnactPolicyCost(GameCore::PolicyTypes) const { return 0; }

// Linux XP2 RVA 0x2869d70
int GameCore::Player::Culture::GetAllGreatWorksTourismReplacement() const { return m_iAllGreatWorksTourismModifier.get(); }
