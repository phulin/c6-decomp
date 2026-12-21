#include "FixedPointT.inl"
#include "GameCore/Game/GlobalParameters.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/City/CulturalIdentity.hpp"

namespace GameCore::City {

// Linux XP2 RVA 0x2713020
const GameCore::City::Instance & CulturalIdentity::GetCity() const {
    return *m_pCity;
}

// Linux XP2 RVA 0x2872f00
void CulturalIdentity::DoCityCreated() {
    RecalculateConversionTrends();
}

// Linux XP2 RVA 0x28737b0
void CulturalIdentity::DoCityUnitChanged() {
    RecalculateConversionTrends();
}

// Linux XP2 RVA 0x28737c0
void CulturalIdentity::DoCityKept() {
    RecalculateConversionTrends();
}

// Linux XP2 RVA 0x28737d0
void CulturalIdentity::DoGovernorChanged() {
    RecalculateConversionTrends();
}

// Linux XP2 RVA 0x2002a90
GameCore::FixedPoint CulturalIdentity::GetLoyalty() const {
    return m_xLoyalty.get();
}

// Linux XP2 RVA 0x1fe5bf0
GameCore::FixedPoint CulturalIdentity::GetLastLoyaltyChnage() const {
    return m_xLastLoyaltyChange.get();
}

// Linux XP2 RVA 0x2878fd0
GameCore::FixedPoint CulturalIdentity::GetExtraIdentityPerTurnPerCitizen() const {
    return m_xExtraIdentityPerTurnPerCitizen.get();
}

// Linux XP2 RVA 0x2713270
GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromModifiers() const {
    return m_xIdentityPerTurnFromModifiers.get();
}

// Linux XP2 RVA 0x2878da0
bool CulturalIdentity::IsMartialLaw() const {
    return GetMartialLawTarget() != PlayerTypes::NO_PLAYER;
}

// Linux XP2 RVA 0x2713290
GameCore::PlayerTypes CulturalIdentity::GetMartialLawTarget() const {
    return m_eMartialLawTarget.get();
}

// Linux XP2 RVA 0x29077b0
GameCore::PlayerTypes CulturalIdentity::GetTransferPlayer() const {
    return m_eTransferTo.get();
}

// Linux XP2 RVA 0x20a12f0
const GameCore::IdentityConversionOutcome CulturalIdentity::GetConversionOutcome() const {
    return m_eConversionOutcome;
}

// Linux XP2 RVA 0x27132a0
const int CulturalIdentity::GetTurnsToConversion() const {
    return m_iTurnsToConversion;
}

// Linux XP2 RVA 0x2876320
void CulturalIdentity::ChangeExtraIdentityPerTurnPerCitizen(GameCore::FixedPoint xDelta) {
    m_xExtraIdentityPerTurnPerCitizen = m_xExtraIdentityPerTurnPerCitizen.get() + xDelta;
}

// Linux XP2 RVA 0x28775e0
void CulturalIdentity::ChangeIdentityPressureFromAges(GameCore::FixedPoint xChange) {
    m_xIdentityPressureFromAges = m_xIdentityPressureFromAges.get() + xChange;
}

// Linux XP2 RVA 0x2877620
GameCore::FixedPoint CulturalIdentity::GetIdentityPressureFromModifiers(GameCore::PlayerTypes eToPlayer) const {
    return eToPlayer == PlayerTypes::NO_PLAYER ? FixedPoint(0) : m_xIdentityPressureFromModifiers.get();
}

// Linux XP2 RVA 0x2877650
void CulturalIdentity::ChangeIdentityPressureFromModifiers(GameCore::FixedPoint xChange) {
    m_xIdentityPressureFromModifiers = m_xIdentityPressureFromModifiers.get() + xChange;
}

// Linux XP2 RVA 0x28734c0
void CulturalIdentity::ResetAccumulatedIdentity() {
    m_aIdentitiesPresent.edit().clear();
}

// Linux XP2 RVA 0x2877ea0
void CulturalIdentity::ChangeCountAlwaysLoyalFlags(int iDelta) {
    m_iAlwaysLoyalFlagCount = m_iAlwaysLoyalFlagCount.get() + iDelta;
    RecalculateConversionTrends();
}

// Linux XP2 RVA 0x2873540
void CulturalIdentity::EndMartialLaw() {
    m_eMartialLawTarget = PlayerTypes::NO_PLAYER;
}

// Linux XP2 RVA 0x2875f30
GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromOriginalOwnership() const {
    if (!Context::Globals::GetPlayer(GetCity().GetOwner()).IsFreeCities()) return FixedPoint(0);
    return FixedPoint(Context::Globals::GetParameters()->IDENTITY_PER_TURN_FROM_ORIGINAL_OWNER_ON_FREE_CITY());
}

// Linux XP2 RVA 0x2875f80
GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromOwnershipBeforeOccupation() const {
    if (!Context::Globals::GetPlayer(GetCity().GetOwner()).IsFreeCities()) return FixedPoint(0);
    return FixedPoint(Context::Globals::GetParameters()->IDENTITY_PER_TURN_FROM_OWNER_BEFORE_OCCUPATION_ON_FREE_CITY());
}

// Linux XP2 RVA 0x2875eb0
GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromFreeCities(GameCore::PlayerTypes eCityPlayer, GameCore::PlotCoord kCityLocation) {
    if (!Context::Globals::GetPlayer(eCityPlayer).IsFreeCities()) return FixedPoint(0);
    return FixedPoint(Context::Globals::GetParameters()->IDENTITY_PER_TURN_FROM_FREE_CITIES());
}

// Linux XP2 RVA 0x2875ef0
GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromCityStates(GameCore::PlayerTypes eCityPlayer, GameCore::PlotCoord kCityLocation) {
    if (!Context::Globals::GetPlayer(eCityPlayer).IsMinor()) return FixedPoint(0);
    return FixedPoint(Context::Globals::GetParameters()->IDENTITY_PER_TURN_FROM_CITY_STATES());
}

// Linux XP2 RVA 0x2872ea0
void CulturalIdentity::Uninitialize() {
    m_eTransferTo = PlayerTypes(-1);
    m_eMartialLawTarget = PlayerTypes(-1);
    m_eLoyaltyLevel = LoyaltyLevels(-1);
}

} // namespace GameCore::City
