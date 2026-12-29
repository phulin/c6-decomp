#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;
namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

namespace GameCore::Player { class CulturalIdentity; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Player::CulturalIdentity &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Player::CulturalIdentity &);
}

namespace GameCore::Player {

class CulturalIdentity {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Player::CulturalIdentity &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Player::CulturalIdentity &);
    FAutoArchiveClassContainer<GameCore::Player::CulturalIdentity> m_syncArchive;
    FAutoVariable<int, GameCore::Player::CulturalIdentity> m_iExtraCapitalPressureRadius;
    FAutoVariable<FixedPointT<8>, GameCore::Player::CulturalIdentity> m_xIdentityPerTurnForDomesticTradeRouteOrigin;
    FAutoVariable<int, GameCore::Player::CulturalIdentity> m_iMartialLawModifier;
    FAutoVariable<int, GameCore::Player::CulturalIdentity> m_iPostCombatForeignLoyalty;
    FAutoVariable<int, GameCore::Player::CulturalIdentity> m_iPostCombatLocalLoyalty;
    FAutoVariable<int, GameCore::Player::CulturalIdentity> m_iAdditionalGoldenAgePostCombatLoyalty;
    FAutoVariable<int, GameCore::Player::CulturalIdentity> m_iPostPillageForeignLoyalty;
    FAutoVariable<int, GameCore::Player::CulturalIdentity> m_iPostPillageLocalLoyalty;
    FAutoVariable<int, GameCore::Player::CulturalIdentity> m_iGetSkipFreeCityStep;
    FAutoVariable<FixedPointT<8>, GameCore::Player::CulturalIdentity> m_xForeignIdentityPerTurnFromNearbyGreatWorks;
    FAutoVariable<FixedPointT<8>, GameCore::Player::CulturalIdentity> m_xDomesticIdentityPerTurnFromNearbyGreatWorks;
    FAutoVariable<FixedPointT<8>, GameCore::Player::CulturalIdentity> m_xForeignIdentityPerTurnFromNearbyWonders;
    FAutoVariable<FixedPointT<8>, GameCore::Player::CulturalIdentity> m_xDomesticIdentityPerTurnFromNearbyWonders;
    FAutoVariable<int, GameCore::Player::CulturalIdentity> m_iAlwaysLoyalCoastalHomeContinentCount;
    GameCore::ParentPtr<GameCore::Player::Instance> m_pkPlayer;
public:
    // XP2 declaration 0x2a6b840
    CulturalIdentity();
    // XP2 declaration 0x2a6be70
    void Initialize(GameCore::Player::Instance * pkPlayer);
    // XP2 declaration 0x2a6c050
    void Uninitialize();
    // XP2 declaration 0x2a6bee0
    void Reset();
    // XP2 declaration 0x2a6c060
    AutoVariableString toString() const;
    // XP2 declaration 0x2a6c640
    const GameCore::Player::Instance & GetPlayer() const;
    GameCore::Player::Instance & EditPlayer();
    // XP2 declaration 0x2a6c1b0
    int GetCapitalPressureRadius() const;
    // XP2 declaration 0x2a6c1d0
    void ChangeExtraCapitalPressureRadius(int iChange);
    // XP2 declaration 0x2a6c1f0
    GameCore::FixedPoint GetIdentityPerTurnForDomesticTradeRouteOrigin() const;
    // XP2 declaration 0x2a6c210
    void ChangeIdentityPerTurnForTradeRouteOrigin(GameCore::FixedPoint xChange);
    // XP2 declaration 0x2879010
    int GetMartialLawModifier() const;
    // XP2 declaration 0x2428cb0
    void ChangeMartialLawModifier(int iDelta);
    // XP2 declaration 0x28e11e0
    int GetPostCombatForeignLoyalty() const;
    // XP2 declaration 0x2428d00
    void ChangePostCombatForeignLoyalty(int iDelta);
    // XP2 declaration 0x28e11d0
    int GetPostCombatLocalLoyalty() const;
    // XP2 declaration 0x2428ce0
    void ChangePostCombatLocalLoyalty(int iDelta);
    // XP2 declaration 0x28e11f0
    int GetAdditionalGoldenAgePostCombatLoyalty() const;
    // XP2 declaration 0x2428d20
    void ChangeAdditionalGoldenAgePostCombatLoyalty(int iDelta);
    // XP2 declaration 0x28e0b90
    int GetPostPillageForeignLoyalty() const;
    // XP2 declaration 0x2428d70
    void ChangePostPillageForeignLoyalty(int iDelta);
    // XP2 declaration 0x28e0b80
    int GetPostPillageLocalLoyalty() const;
    // XP2 declaration 0x2428d50
    void ChangePostPillageLocalLoyalty(int iDelta);
    // XP2 declaration 0x2879300
    bool GetSkipFreeCityStep() const;
    // XP2 declaration 0x242c8b0
    void ChangeGetSkipFreeCityStep(int iChange);
    // XP2 declaration 0x2879950
    GameCore::FixedPoint GetForeignIdentityPerTurnFromNearbyGreatWorks() const;
    // XP2 declaration 0x242be20
    void ChangeForeignIdentityPerTurnFromNearbyGreatWorks(GameCore::FixedPoint iChange);
    // XP2 declaration 0x2879930
    GameCore::FixedPoint GetDomesticIdentityPerTurnFromNearbyGreatWorks() const;
    // XP2 declaration 0x242bde0
    void ChangeDomesticIdentityPerTurnFromNearbyGreatWorks(GameCore::FixedPoint iChange);
    // XP2 declaration 0x2879e40
    GameCore::FixedPoint GetForeignIdentityPerTurnFromNearbyWonders() const;
    // XP2 declaration 0x242beb0
    void ChangeForeignIdentityPerTurnFromNearbyWonders(GameCore::FixedPoint iChange);
    // XP2 declaration 0x2879e20
    GameCore::FixedPoint GetDomesticIdentityPerTurnFromNearbyWonders() const;
    // XP2 declaration 0x242be70
    void ChangeDomesticIdentityPerTurnFromNearbyWonders(GameCore::FixedPoint iChange);
    // XP2 declaration 0x28793b0
    bool IsAlwaysLoyalCoastalHomeContinent() const;
    // XP2 declaration 0x242c040
    void ChangeAlwaysLoyalCoastalHomeContinentCount(int iChange);
    // XP2 declaration 0x2a6c250
    GameCore::FixedPoint GetCivWideLoyaltyPerCivilian() const;
};

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x2879300
inline bool CulturalIdentity::GetSkipFreeCityStep() const {
    return m_iGetSkipFreeCityStep.get() > 0;
}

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
namespace GameCore::Player {
inline const GameCore::Player::Instance & CulturalIdentity::GetPlayer() const {
    return *m_pkPlayer;
}
}
