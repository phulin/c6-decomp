#include "FixedPointT.inl"
#include "GameCore/ParentPtr.inl"
#include "GameCore/Player/ComponentID.hpp"
#include "FAutoVariableAccess.inl"
#include "FAutoArchive.hpp"
#include "AutoVariable/Functions.hpp"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoArchiveClassContainer.inl"
#include "GameCore/Player/CulturalIdentity.inl"
#include "GameCore/Definition/AiScoutUse.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Resolution.hpp"
#include "GameCore/Definition/UnitOperation.hpp"
#include "GameCore/Definition/Discussion.hpp"
#include "au/GameCore/Player/CulturalIdentity.cpp.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x2a6b840
CulturalIdentity::CulturalIdentity()
    : m_syncArchive(*this, AutoVariableString("Player::CulturalIdentity"), AutoVariable::GetSyncManager()),
      m_iExtraCapitalPressureRadius(AutoVariableString("m_iExtraCapitalPressureRadius"), m_syncArchive, 0, false),
      m_xIdentityPerTurnForDomesticTradeRouteOrigin(
          AutoVariableString("m_xIdentityPerTurnForDomesticTradeRouteOrigin"), m_syncArchive, FixedPointT<8>(0), false),
      m_iMartialLawModifier(AutoVariableString("m_iMartialLawModifier"), m_syncArchive, 0, false),
      m_iPostCombatForeignLoyalty(AutoVariableString("m_iPostCombatForeignLoyalty"), m_syncArchive, 0, false),
      m_iPostCombatLocalLoyalty(AutoVariableString("m_iPostCombatLocalLoyalty"), m_syncArchive, 0, false),
      m_iAdditionalGoldenAgePostCombatLoyalty(
          AutoVariableString("m_iAdditionalGoldenAgePostCombatLoyalty"), m_syncArchive, 0, false),
      m_iPostPillageForeignLoyalty(AutoVariableString("m_iPostPillageForeignLoyalty"), m_syncArchive, 0, false),
      m_iPostPillageLocalLoyalty(AutoVariableString("m_iPostPillageLocalLoyalty"), m_syncArchive, 0, false),
      m_iGetSkipFreeCityStep(AutoVariableString("m_iGetSkipFreeCityStep"), m_syncArchive, 0, false),
      m_xForeignIdentityPerTurnFromNearbyGreatWorks(
          AutoVariableString("m_xForeignIdentityPerTurnFromNearbyGreatWorks"), m_syncArchive, FixedPointT<8>(0), false),
      m_xDomesticIdentityPerTurnFromNearbyGreatWorks(
          AutoVariableString("m_xDomesticIdentityPerTurnFromNearbyGreatWorks"), m_syncArchive, FixedPointT<8>(0), false),
      m_xForeignIdentityPerTurnFromNearbyWonders(
          AutoVariableString("m_xForeignIdentityPerTurnFromNearbyWonders"), m_syncArchive, FixedPointT<8>(0), false),
      m_xDomesticIdentityPerTurnFromNearbyWonders(
          AutoVariableString("m_xDomesticIdentityPerTurnFromNearbyWonders"), m_syncArchive, FixedPointT<8>(0), false),
      m_iAlwaysLoyalCoastalHomeContinentCount(
          AutoVariableString("m_iAlwaysLoyalCoastalHomeContinentCount"), m_syncArchive, 0, false),
      m_pkPlayer() {}

// Linux XP2 RVA 0x2a6c640
const GameCore::Player::Instance & CulturalIdentity::GetPlayer() const {
    return *m_pkPlayer;
}

} // namespace GameCore::Player

#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Context/Globals.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Trade.hpp"
#include "Data/TypedVariant.hpp"
#include <cmath>

namespace GameCore::Player {

// Linux XP2 RVA 0x2a6c250
GameCore::FixedPoint CulturalIdentity::GetCivWideLoyaltyPerCivilian() const {
    GameCore::FixedPoint result(Context::Globals::GetParameters()->CITIZEN_IDENTITY_PRESSURE_BASE());
    if (m_pkPlayer != nullptr) {
        if (m_pkPlayer->GetCities().GetCapitalCity()) {
            result += m_pkPlayer->GetCities().GetCapitalCity()->GetCulturalIdentity().GetExtraIdentityPerTurnPerCitizen();
        }
        const int excessScore = m_pkPlayer->GetDynamicProperties().GetVariant(0xdee04aeeu);
        if (excessScore <= 10) {
            result += GameCore::FixedPoint(
                Context::Globals::GetParameters()->LOYALTY_FROM_EXCESS_SCORE_MULTIPLIER() * excessScore);
        } else {
            result += GameCore::FixedPoint(
                Context::Globals::GetParameters()->LOYALTY_FROM_EXCESS_SCORE_MULTIPLIER()
                * (std::sqrt(excessScore - 9.75f) + 9.5f));
        }
    }
    return result;
}

// Linux XP2 RVA 0x2a6bee0
void CulturalIdentity::Reset() {
    m_iExtraCapitalPressureRadius = 0;
    m_xIdentityPerTurnForDomesticTradeRouteOrigin = 0;
    m_iMartialLawModifier = 0;
    m_iPostCombatForeignLoyalty = 0;
    m_iPostCombatLocalLoyalty = 0;
    m_iAdditionalGoldenAgePostCombatLoyalty = 0;
    m_iPostPillageForeignLoyalty = 0;
    m_iPostPillageLocalLoyalty = 0;
    m_iGetSkipFreeCityStep = 0;
    m_xForeignIdentityPerTurnFromNearbyGreatWorks = 0;
    m_xDomesticIdentityPerTurnFromNearbyGreatWorks = 0;
    m_xForeignIdentityPerTurnFromNearbyWonders = 0;
    m_xDomesticIdentityPerTurnFromNearbyWonders = 0;
    m_iAlwaysLoyalCoastalHomeContinentCount = 0;
}

// Linux XP2 RVA 0x2a6c050
void CulturalIdentity::Uninitialize() {
    m_syncArchive.SetID(UINT32_MAX);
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

#include "AutoVariableBodies.hpp"
