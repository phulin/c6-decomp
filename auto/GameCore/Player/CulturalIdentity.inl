#pragma once
#include "GameCore/Player/CulturalIdentity.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Player/CulturalIdentity.inl"
#include "GameCore/City/CulturalIdentity.hpp"
namespace GameCore::Player {
inline void CulturalIdentity::ChangeMartialLawModifier(int iDelta) {
    m_iMartialLawModifier = m_iMartialLawModifier.get() + iDelta;
}
}
namespace GameCore::Player {
inline void CulturalIdentity::ChangePostCombatLocalLoyalty(int iDelta) {
    m_iPostCombatLocalLoyalty = m_iPostCombatLocalLoyalty.get() + iDelta;
}
}
namespace GameCore::Player {
inline void CulturalIdentity::ChangePostCombatForeignLoyalty(int iDelta) {
    m_iPostCombatForeignLoyalty = m_iPostCombatForeignLoyalty.get() + iDelta;
}
}
namespace GameCore::Player {
inline void CulturalIdentity::ChangeAdditionalGoldenAgePostCombatLoyalty(int iDelta) {
    m_iAdditionalGoldenAgePostCombatLoyalty = m_iAdditionalGoldenAgePostCombatLoyalty.get() + iDelta;
}
}
namespace GameCore::Player {
inline void CulturalIdentity::ChangePostPillageLocalLoyalty(int iDelta) {
    m_iPostPillageLocalLoyalty = m_iPostPillageLocalLoyalty.get() + iDelta;
}
}
namespace GameCore::Player {
inline void CulturalIdentity::ChangePostPillageForeignLoyalty(int iDelta) {
    m_iPostPillageForeignLoyalty = m_iPostPillageForeignLoyalty.get() + iDelta;
}
}
namespace GameCore::Player {
inline void CulturalIdentity::ChangeDomesticIdentityPerTurnFromNearbyGreatWorks(GameCore::FixedPoint iChange) {
    m_xDomesticIdentityPerTurnFromNearbyGreatWorks = m_xDomesticIdentityPerTurnFromNearbyGreatWorks.get() + iChange;
}
}
namespace GameCore::Player {
inline void CulturalIdentity::ChangeForeignIdentityPerTurnFromNearbyGreatWorks(GameCore::FixedPoint iChange) {
    m_xForeignIdentityPerTurnFromNearbyGreatWorks = m_xForeignIdentityPerTurnFromNearbyGreatWorks.get() + iChange;
}
}
namespace GameCore::Player {
inline void CulturalIdentity::ChangeDomesticIdentityPerTurnFromNearbyWonders(GameCore::FixedPoint iChange) {
    m_xDomesticIdentityPerTurnFromNearbyWonders = m_xDomesticIdentityPerTurnFromNearbyWonders.get() + iChange;
}
}
namespace GameCore::Player {
inline void CulturalIdentity::ChangeForeignIdentityPerTurnFromNearbyWonders(GameCore::FixedPoint iChange) {
    m_xForeignIdentityPerTurnFromNearbyWonders = m_xForeignIdentityPerTurnFromNearbyWonders.get() + iChange;
}
}
namespace GameCore::Player {
inline void CulturalIdentity::ChangeAlwaysLoyalCoastalHomeContinentCount(int iChange) {
    m_iAlwaysLoyalCoastalHomeContinentCount = m_iAlwaysLoyalCoastalHomeContinentCount.get() + iChange;
}
}
namespace GameCore::Player {
inline void CulturalIdentity::ChangeGetSkipFreeCityStep(int iChange) {
    m_iGetSkipFreeCityStep = m_iGetSkipFreeCityStep.get() + iChange;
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
