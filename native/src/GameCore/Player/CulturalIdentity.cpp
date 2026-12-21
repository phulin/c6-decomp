#include "FixedPointT.inl"
#include "GameCore/ParentPtr.inl"
#include "GameCore/Player/ComponentID.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Player/CulturalIdentity.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Context/Globals.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Trade.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2a6bee0
void CulturalIdentity::Reset() {
    m_iExtraCapitalPressureRadius.edit() = 0;
    m_xIdentityPerTurnForDomesticTradeRouteOrigin.edit() = 0;
    m_iMartialLawModifier.edit() = 0;
    m_iPostCombatForeignLoyalty.edit() = 0;
    m_iPostCombatLocalLoyalty.edit() = 0;
    m_iAdditionalGoldenAgePostCombatLoyalty.edit() = 0;
    m_iPostPillageForeignLoyalty.edit() = 0;
    m_iPostPillageLocalLoyalty.edit() = 0;
    m_iGetSkipFreeCityStep.edit() = 0;
    m_xForeignIdentityPerTurnFromNearbyGreatWorks.edit() = 0;
    m_xDomesticIdentityPerTurnFromNearbyGreatWorks.edit() = 0;
    m_xForeignIdentityPerTurnFromNearbyWonders.edit() = 0;
    m_xDomesticIdentityPerTurnFromNearbyWonders.edit() = 0;
    m_iAlwaysLoyalCoastalHomeContinentCount.edit() = 0;
}

// Linux XP2 RVA 0x2a6c050
void CulturalIdentity::Uninitialize() {
    m_syncArchive.SetID(UINT32_MAX);
}

// Linux XP2 RVA 0x2a6c640
const GameCore::Player::Instance & CulturalIdentity::GetPlayer() const {
    if (m_pkPlayer.IsNULL()) throw std::logic_error("Missing cultural identity parent");
    return *m_pkPlayer;
}

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x2428cb0
void CulturalIdentity::ChangeMartialLawModifier(int iDelta) {
    m_iMartialLawModifier = m_iMartialLawModifier.get() + iDelta;
}

// Linux XP2 RVA 0x2428ce0
void CulturalIdentity::ChangePostCombatLocalLoyalty(int iDelta) {
    m_iPostCombatLocalLoyalty = m_iPostCombatLocalLoyalty.get() + iDelta;
}

// Linux XP2 RVA 0x2428d00
void CulturalIdentity::ChangePostCombatForeignLoyalty(int iDelta) {
    m_iPostCombatForeignLoyalty = m_iPostCombatForeignLoyalty.get() + iDelta;
}

// Linux XP2 RVA 0x2428d20
void CulturalIdentity::ChangeAdditionalGoldenAgePostCombatLoyalty(int iDelta) {
    m_iAdditionalGoldenAgePostCombatLoyalty = m_iAdditionalGoldenAgePostCombatLoyalty.get() + iDelta;
}

// Linux XP2 RVA 0x2428d50
void CulturalIdentity::ChangePostPillageLocalLoyalty(int iDelta) {
    m_iPostPillageLocalLoyalty = m_iPostPillageLocalLoyalty.get() + iDelta;
}

// Linux XP2 RVA 0x2428d70
void CulturalIdentity::ChangePostPillageForeignLoyalty(int iDelta) {
    m_iPostPillageForeignLoyalty = m_iPostPillageForeignLoyalty.get() + iDelta;
}

// Linux XP2 RVA 0x242bde0
void CulturalIdentity::ChangeDomesticIdentityPerTurnFromNearbyGreatWorks(GameCore::FixedPoint iChange) {
    m_xDomesticIdentityPerTurnFromNearbyGreatWorks = m_xDomesticIdentityPerTurnFromNearbyGreatWorks.get() + iChange;
}

// Linux XP2 RVA 0x242be20
void CulturalIdentity::ChangeForeignIdentityPerTurnFromNearbyGreatWorks(GameCore::FixedPoint iChange) {
    m_xForeignIdentityPerTurnFromNearbyGreatWorks = m_xForeignIdentityPerTurnFromNearbyGreatWorks.get() + iChange;
}

// Linux XP2 RVA 0x242be70
void CulturalIdentity::ChangeDomesticIdentityPerTurnFromNearbyWonders(GameCore::FixedPoint iChange) {
    m_xDomesticIdentityPerTurnFromNearbyWonders = m_xDomesticIdentityPerTurnFromNearbyWonders.get() + iChange;
}

// Linux XP2 RVA 0x242beb0
void CulturalIdentity::ChangeForeignIdentityPerTurnFromNearbyWonders(GameCore::FixedPoint iChange) {
    m_xForeignIdentityPerTurnFromNearbyWonders = m_xForeignIdentityPerTurnFromNearbyWonders.get() + iChange;
}

// Linux XP2 RVA 0x242c040
void CulturalIdentity::ChangeAlwaysLoyalCoastalHomeContinentCount(int iChange) {
    m_iAlwaysLoyalCoastalHomeContinentCount = m_iAlwaysLoyalCoastalHomeContinentCount.get() + iChange;
}

// Linux XP2 RVA 0x242c8b0
void CulturalIdentity::ChangeGetSkipFreeCityStep(int iChange) {
    m_iGetSkipFreeCityStep = m_iGetSkipFreeCityStep.get() + iChange;
}

// Linux XP2 RVA 0x2879010
int CulturalIdentity::GetMartialLawModifier() const {
    return m_iMartialLawModifier.get();
}

// Linux XP2 RVA 0x2879300
bool CulturalIdentity::GetSkipFreeCityStep() const {
    return m_iGetSkipFreeCityStep.get() > 0;
}

// Linux XP2 RVA 0x28793b0
bool CulturalIdentity::IsAlwaysLoyalCoastalHomeContinent() const {
    return m_iAlwaysLoyalCoastalHomeContinentCount.get() > 0;
}

// Linux XP2 RVA 0x2879930
GameCore::FixedPoint CulturalIdentity::GetDomesticIdentityPerTurnFromNearbyGreatWorks() const {
    return m_xDomesticIdentityPerTurnFromNearbyGreatWorks.get();
}

// Linux XP2 RVA 0x2879950
GameCore::FixedPoint CulturalIdentity::GetForeignIdentityPerTurnFromNearbyGreatWorks() const {
    return m_xForeignIdentityPerTurnFromNearbyGreatWorks.get();
}

// Linux XP2 RVA 0x2879e20
GameCore::FixedPoint CulturalIdentity::GetDomesticIdentityPerTurnFromNearbyWonders() const {
    return m_xDomesticIdentityPerTurnFromNearbyWonders.get();
}

// Linux XP2 RVA 0x2879e40
GameCore::FixedPoint CulturalIdentity::GetForeignIdentityPerTurnFromNearbyWonders() const {
    return m_xForeignIdentityPerTurnFromNearbyWonders.get();
}

// Linux XP2 RVA 0x28e0b80
int CulturalIdentity::GetPostPillageLocalLoyalty() const {
    return m_iPostPillageLocalLoyalty.get();
}

// Linux XP2 RVA 0x28e0b90
int CulturalIdentity::GetPostPillageForeignLoyalty() const {
    return m_iPostPillageForeignLoyalty.get();
}

// Linux XP2 RVA 0x28e11d0
int CulturalIdentity::GetPostCombatLocalLoyalty() const {
    return m_iPostCombatLocalLoyalty.get();
}

// Linux XP2 RVA 0x28e11e0
int CulturalIdentity::GetPostCombatForeignLoyalty() const {
    return m_iPostCombatForeignLoyalty.get();
}

// Linux XP2 RVA 0x28e11f0
int CulturalIdentity::GetAdditionalGoldenAgePostCombatLoyalty() const {
    return m_iAdditionalGoldenAgePostCombatLoyalty.get();
}

// Linux XP2 RVA 0x2a6c1d0
void CulturalIdentity::ChangeExtraCapitalPressureRadius(int iChange) {
    m_iExtraCapitalPressureRadius = m_iExtraCapitalPressureRadius.get() + iChange;
}

// Linux XP2 RVA 0x2a6c1f0
GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnForDomesticTradeRouteOrigin() const {
    return m_xIdentityPerTurnForDomesticTradeRouteOrigin.get();
}

// Linux XP2 RVA 0x2a6c210
void CulturalIdentity::ChangeIdentityPerTurnForTradeRouteOrigin(GameCore::FixedPoint xChange) {
    m_xIdentityPerTurnForDomesticTradeRouteOrigin = m_xIdentityPerTurnForDomesticTradeRouteOrigin.get() + xChange;
}

// Linux XP2 RVA 0x2a6c1b0
int CulturalIdentity::GetCapitalPressureRadius() const {
    const int radius = Context::Globals::GetParameters()->CAPITAL_IDENTITY_PRESSURE_TILE_RADIUS_MAXIUMUM_BASE()
        + m_iExtraCapitalPressureRadius.get();
    return radius < 0 ? 0 : radius;
}

// Linux XP2 RVA 0x2a6be70
void CulturalIdentity::Initialize(GameCore::Player::Instance * pkPlayer) {
    m_pkPlayer = pkPlayer;
    m_syncArchive.SetID(ComponentID(GetPlayer().GetID(), 0, ComponentID::PLAYER_CULTURALIDENTITY).GetBits());
    Reset();
}

} // namespace GameCore::Player
