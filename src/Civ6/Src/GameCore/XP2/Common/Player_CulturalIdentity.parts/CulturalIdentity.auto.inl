#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Player_CulturalIdentity.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_CulturalIdentity.parts/CulturalIdentity.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
namespace GameCore::Player {
inline void CulturalIdentity::ChangeMartialLawModifier(int iDelta) {
    m_iMartialLawModifier += iDelta;
}
}
namespace GameCore::Player {
inline void CulturalIdentity::ChangePostCombatLocalLoyalty(int iDelta) {
    m_iPostCombatLocalLoyalty += iDelta;
}
}
namespace GameCore::Player {
inline void CulturalIdentity::ChangePostCombatForeignLoyalty(int iDelta) {
    m_iPostCombatForeignLoyalty += iDelta;
}
}
namespace GameCore::Player {
inline void CulturalIdentity::ChangeAdditionalGoldenAgePostCombatLoyalty(int iDelta) {
    m_iAdditionalGoldenAgePostCombatLoyalty += iDelta;
}
}
namespace GameCore::Player {
inline void CulturalIdentity::ChangePostPillageLocalLoyalty(int iDelta) {
    m_iPostPillageLocalLoyalty += iDelta;
}
}
namespace GameCore::Player {
inline void CulturalIdentity::ChangePostPillageForeignLoyalty(int iDelta) {
    m_iPostPillageForeignLoyalty += iDelta;
}
}
namespace GameCore::Player {
inline void CulturalIdentity::ChangeDomesticIdentityPerTurnFromNearbyGreatWorks(GameCore::FixedPoint iChange) {
    m_xDomesticIdentityPerTurnFromNearbyGreatWorks += iChange;
}
}
namespace GameCore::Player {
inline void CulturalIdentity::ChangeForeignIdentityPerTurnFromNearbyGreatWorks(GameCore::FixedPoint iChange) {
    m_xForeignIdentityPerTurnFromNearbyGreatWorks += iChange;
}
}
namespace GameCore::Player {
inline void CulturalIdentity::ChangeDomesticIdentityPerTurnFromNearbyWonders(GameCore::FixedPoint iChange) {
    m_xDomesticIdentityPerTurnFromNearbyWonders += iChange;
}
}
namespace GameCore::Player {
inline void CulturalIdentity::ChangeForeignIdentityPerTurnFromNearbyWonders(GameCore::FixedPoint iChange) {
    m_xForeignIdentityPerTurnFromNearbyWonders += iChange;
}
}
namespace GameCore::Player {
inline void CulturalIdentity::ChangeAlwaysLoyalCoastalHomeContinentCount(int iChange) {
    m_iAlwaysLoyalCoastalHomeContinentCount += iChange;
}
}
namespace GameCore::Player {
inline void CulturalIdentity::ChangeGetSkipFreeCityStep(int iChange) {
    m_iGetSkipFreeCityStep += iChange;
}
}
namespace GameCore::Player {
inline int CulturalIdentity::GetMartialLawModifier() const {
    return m_iMartialLawModifier.get();
}
}
namespace GameCore::Player {
inline bool CulturalIdentity::IsAlwaysLoyalCoastalHomeContinent() const {
    return m_iAlwaysLoyalCoastalHomeContinentCount.get() > 0;
}
}
namespace GameCore::Player {
inline GameCore::FixedPoint CulturalIdentity::GetDomesticIdentityPerTurnFromNearbyGreatWorks() const {
    return m_xDomesticIdentityPerTurnFromNearbyGreatWorks.get();
}
}
namespace GameCore::Player {
inline GameCore::FixedPoint CulturalIdentity::GetForeignIdentityPerTurnFromNearbyGreatWorks() const {
    return m_xForeignIdentityPerTurnFromNearbyGreatWorks.get();
}
}
namespace GameCore::Player {
inline GameCore::FixedPoint CulturalIdentity::GetDomesticIdentityPerTurnFromNearbyWonders() const {
    return m_xDomesticIdentityPerTurnFromNearbyWonders.get();
}
}
namespace GameCore::Player {
inline GameCore::FixedPoint CulturalIdentity::GetForeignIdentityPerTurnFromNearbyWonders() const {
    return m_xForeignIdentityPerTurnFromNearbyWonders.get();
}
}
namespace GameCore::Player {
inline int CulturalIdentity::GetPostPillageLocalLoyalty() const {
    return m_iPostPillageLocalLoyalty.get();
}
}
namespace GameCore::Player {
inline int CulturalIdentity::GetPostPillageForeignLoyalty() const {
    return m_iPostPillageForeignLoyalty.get();
}
}
namespace GameCore::Player {
inline int CulturalIdentity::GetPostCombatLocalLoyalty() const {
    return m_iPostCombatLocalLoyalty.get();
}
}
namespace GameCore::Player {
inline int CulturalIdentity::GetPostCombatForeignLoyalty() const {
    return m_iPostCombatForeignLoyalty.get();
}
}
namespace GameCore::Player {
inline int CulturalIdentity::GetAdditionalGoldenAgePostCombatLoyalty() const {
    return m_iAdditionalGoldenAgePostCombatLoyalty.get();
}
}
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
namespace GameCore::Player {
inline const GameCore::Player::Instance & CulturalIdentity::GetPlayer() const {
    return *m_pkPlayer;
}
}
namespace GameCore::Player {
inline GameCore::FixedPoint CulturalIdentity::GetCivWideLoyaltyPerCivilian() const {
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
}
