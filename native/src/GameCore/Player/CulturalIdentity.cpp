#include "GameCore/Player/CulturalIdentity.hpp"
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
