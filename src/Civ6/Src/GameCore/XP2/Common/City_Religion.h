#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::City {

class ReligionInCity {
public:
    GameCore::ReligionTypes m_eReligion;
    int m_iFollowers;
    GameCore::FixedPoint m_xPressure;
    GameCore::FixedPoint m_xRemainder;
    bool m_bInitiationBonusPaid;
    // XP2 declaration 0x28c2b80
    ReligionInCity();
    // XP2 declaration 0x28c2bc0
    ReligionInCity(GameCore::ReligionTypes eReligion, int iFollowers, GameCore::FixedPoint xPressure, bool bInitiationBonusPaid);
};

} // namespace GameCore::City

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::City {

using ReligionInCityList = ::Types::Vector<GameCore::City::ReligionInCity, ::Types::LinearAlloc::DefaultInline<GameCore::City::ReligionInCity, 7, 51, 0> >;

} // namespace GameCore::City

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

namespace GameCore::City {

struct CityReligiousPressure {
    GameCore::Player::CityID kCityID;
    GameCore::ReligionTypes eReligionType;
    GameCore::FixedPoint xReligiousPressureFromCity;
    GameCore::FixedPoint xReligiousPressureFromTrade;
    // XP2 declaration 0x271fbf0
    GameCore::FixedPoint GetReligiousPressureTotal() const;
};

} // namespace GameCore::City

namespace GameCore::City { struct CityReligiousPressure; }

namespace GameCore::City {

using CityReligiousPressureList = eastl::vector<GameCore::City::CityReligiousPressure, eastl::allocator>;

enum ReligiousFollowerChangeReason { FOLLOWER_CHANGE_POP_CHANGE = 0, FOLLOWER_CHANGE_RELIGION_FOUNDED = 1, FOLLOWER_CHANGE_ADJACENT_PRESSURE = 2, FOLLOWER_CHANGE_CONQUEST = 3, FOLLOWER_CHANGE_MISSIONARY = 4, FOLLOWER_CHANGE_REMOVE_HERESY = 5, FOLLOWER_CHANGE_RELIGIOUS_COMBAT = 6, FOLLOWER_CHANGE_NEW_CITY_STATE_ALLY = 7, FOLLOWER_CHANGE_SCRIPT = 8, FOLLOWER_CHANGE_CULTURE_BOMB = 9, FOLLOWER_CHANGE_CITY_FOUNDED = 10, FOLLOWER_CHANGE_EMERGENCY = 11, };

} // namespace GameCore::City

class AutoVariableString;
namespace GameCore::Cache::City { class Religion; }
namespace GameCore::City { class Instance; }
namespace GameCore::Player { class ComponentID; }
namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

namespace GameCore::City { class Religion; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::City::Religion &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::City::Religion &);
}

namespace GameCore::City {

class Religion {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::City::Religion &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::City::Religion &);
    friend class GameCore::Cache::City::Religion;
    GameCore::ParentPtr<GameCore::City::Instance> m_pCity;
    GameCore::ReligionTypes m_eMajorityReligion;
    GameCore::City::ReligionInCityList m_ReligionStatus;
    GameCore::ReligionTypes m_ePreviousRealReligion;
    GameCore::ReligionTypes m_eNextReligion;
    int m_iTurnsToNextReligion;
    int m_iPressureModifier;
    int m_iReligiousCombatBonus;
    int m_iExtraReligiousHeal;
    bool m_bReligionIgnorePressure;
    bool m_bReligionIgnoreCombat;
    int m_iNumExtraPromotions;
public:
    // XP2 declaration 0x28c2bf0
    Religion();
    // XP2 declaration 0x28c2c50
    ~Religion();
    // XP2 declaration 0x28c2c70
    void Initialize(GameCore::City::Instance * pCity);
    // XP2 declaration 0x28c2cb0
    void Uninitialize();
    void Copy(GameCore::City::Religion *);
    GameCore::City::Instance & EditCity();
    // XP2 declaration 0x28c52a0
    const GameCore::City::Instance & GetCity() const;
    // XP2 declaration 0x28c2cc0
    const GameCore::Player::Instance & GetPlayer() const;
    // XP2 declaration 0x28c2d00
    GameCore::Player::Instance & EditPlayer();
    // XP2 declaration 0x28c2d40
    void DoFoundCity();
    // XP2 declaration 0x28c2d50
    void DoConquest(GameCore::ReligionTypes eOldReligion, GameCore::PlayerTypes eNewOwner, GameCore::City::Instance * newCity);
    // XP2 declaration 0x2002a80
    GameCore::ReligionTypes GetMajorityReligion() const;
    // XP2 declaration 0x28c4e10
    void SetMajorityReligion(GameCore::ReligionTypes eNewReligion);
    // XP2 declaration 0x28c32f0
    GameCore::ReligionTypes ComputeReligiousMajority(GameCore::City::ReligionInCityList * pkCityReligions);
    // XP2 declaration 0x271fac0
    GameCore::ReligionTypes GetNextReligion() const;
    // XP2 declaration 0x271fad0
    int GetTurnsToNextReligion() const;
    // XP2 declaration 0x2939160
    GameCore::ReligionTypes GetLastRealReligion() const;
    // XP2 declaration 0x28c3420
    GameCore::BeliefTypes GetActivePantheon() const;
    // XP2 declaration 0x28c3440
    bool HasHolySite() const;
    // XP2 declaration 0x28c3530
    int GetNumFollowers(GameCore::ReligionTypes eReligion) const;
    // XP2 declaration 0x28c3590
    void DoPopulationChange(int iChange);
    // XP2 declaration 0x28c37f0
    void DoReligionFounded(GameCore::ReligionTypes eReligion);
    // XP2 declaration 0x28c3a40
    GameCore::FixedPoint GetPressureFromCity() const;
    // XP2 declaration 0x28c3d20
    GameCore::FixedPoint GetTotalPressureOnCity(GameCore::ReligionTypes eReligion) const;
    // XP2 declaration 0x28c3ef0
    GameCore::FixedPoint GetAdjacentCityReligiousPressure(GameCore::ReligionTypes eReligion, const GameCore::Player::ComponentID & kSourceCityID) const;
    // XP2 declaration 0x28c3fe0
    void GetReligiousPressureBreakdown(GameCore::City::CityReligiousPressureList & vBreakdown) const;
    // XP2 declaration 0x28c4200
    bool HasBeenInitiated(GameCore::ReligionTypes eReligion) const;
    // XP2 declaration 0x28c42b0
    void SetInitiated(GameCore::ReligionTypes eReligion, bool bNewValue);
    // XP2 declaration 0x28c38d0
    GameCore::FixedPoint PressureNeededForMajority(GameCore::ReligionTypes eReligion) const;
    // XP2 declaration 0x28c4360
    bool CanConvert() const;
    // XP2 declaration 0x28c43e0
    void AddOneFollower(GameCore::ReligionTypes eReligion);
    // XP2 declaration 0x28c4620
    void SetAllCityToReligion(GameCore::ReligionTypes eReligion);
    // XP2 declaration 0x28c3620
    void AddReligiousPressure(GameCore::City::ReligiousFollowerChangeReason eReason, GameCore::ReligionTypes eReligion, GameCore::FixedPoint xPressure, GameCore::PlayerTypes eResponsiblePlayer);
    // XP2 declaration 0x28c38a0
    void RemoveOtherReligions(GameCore::ReligionTypes eReligion, int iRemovalPercent, GameCore::PlayerTypes eResponsiblePlayer);
    // XP2 declaration 0x28c48a0
    void RemovePressureOneReligion(GameCore::ReligionTypes eReligion, GameCore::FixedPoint xPressureRemoved, GameCore::PlayerTypes eResponsiblePlayer);
    // XP2 declaration 0x28c4a20
    void SimulateSpreadReligion(GameCore::ReligionTypes eReligion, int iRemovalPercent, GameCore::FixedPoint xPressureAdded, GameCore::ReligionTypes & eMajorityResult, int & iNumFollowers);
    // XP2 declaration 0x28c4d70
    void OnPlayerGaveInfluenceToken(GameCore::PlayerTypes eFromPlayer, int iTokensReceived);
    // XP2 declaration 0x28c4e30
    void SetNextReligionDirty();
    // XP2 declaration 0x28c4e40
    void RecomputeNextReligion();
    int GetPressureModifier() const;
    // XP2 declaration 0x2428660
    void ChangePressureModifier(int iDelta);
    // XP2 declaration 0x2be22e0
    int GetReligiousCombatBonus() const;
    // XP2 declaration 0x2428680
    void ChangeReligiousCombatBonus(int iDelta);
    // XP2 declaration 0x2bf5670
    int GetExtraReligiousHeal() const;
    // XP2 declaration 0x24286a0
    void ChangeExtraReligiousHeal(int iDelta);
    // XP2 declaration 0x2b625c0
    bool IsReligionIgnorePressure() const;
    // XP2 declaration 0x2428640
    void SetReligionIgnorePressure(bool bNewValue);
    // XP2 declaration 0x2b62620
    bool IsReligionIgnoreCombat() const;
    // XP2 declaration 0x2428620
    void SetReligionIgnoreCombat(bool bNewValue);
    // XP2 declaration 0x28bcd40
    int GetNumExtraPromotions() const;
    // XP2 declaration 0x2420440
    void ChangeNumExtraPromotions(int iDelta);
    // XP2 declaration 0x28c4dc0
    AutoVariableString toString() const;
private:
    // XP2 declaration 0x28c2da0
    void RecomputeFollowers(GameCore::City::ReligiousFollowerChangeReason eReason, GameCore::ReligionTypes eOldMajorityReligion, GameCore::PlayerTypes eResponsibleParty);
    // XP2 declaration 0x28c4770
    void RemoveOtherReligionsFromList(GameCore::ReligionTypes eReligion, int iRemovalPercent, GameCore::City::ReligionInCityList & cityReligions);
    // XP2 declaration 0x28c46d0
    void AddReligiousPressureToList(GameCore::ReligionTypes eReligion, GameCore::FixedPoint xPressureAdded, GameCore::City::ReligionInCityList & cityReligions);
    // XP2 declaration 0x28c4b20
    void RecomputeFollowersForList(GameCore::ReligionTypes eReligion, GameCore::City::ReligionInCityList & cityReligions, GameCore::ReligionTypes & eMajorityResult, int & iNumFollowers);
};

inline ReligionInCity::ReligionInCity() {
    m_eReligion = ReligionTypes(-1);
    m_iFollowers = 0;
    m_xPressure = 0;
    m_bInitiationBonusPaid = false;
}
}
namespace GameCore::City {
inline ReligionInCity::ReligionInCity(GameCore::ReligionTypes eReligion, int iFollowers, GameCore::FixedPoint xPressure, bool bInitiationBonusPaid)
    : m_eReligion(eReligion), m_iFollowers(iFollowers), m_xPressure(xPressure),
      m_bInitiationBonusPaid(bInitiationBonusPaid) {}
}

namespace GameCore::City {
inline GameCore::FixedPoint CityReligiousPressure::GetReligiousPressureTotal() const {
    return xReligiousPressureFromCity + xReligiousPressureFromTrade;
}
}

inline void GameCore::City::Religion::SetReligionIgnoreCombat(bool bNewValue) {
    this->m_bReligionIgnoreCombat = bNewValue;
}
inline void GameCore::City::Religion::SetReligionIgnorePressure(bool bNewValue) {
    this->m_bReligionIgnorePressure = bNewValue;
}
inline int GameCore::City::Religion::GetTurnsToNextReligion() const {
    return m_iTurnsToNextReligion;
}
inline bool GameCore::City::Religion::IsReligionIgnorePressure() const {
    return m_bReligionIgnorePressure;
}
inline bool GameCore::City::Religion::IsReligionIgnoreCombat() const {
    return m_bReligionIgnoreCombat;
}
namespace GameCore::City {
inline void Religion::ChangePressureModifier(int iDelta) {
    m_iPressureModifier += iDelta;
}
}
namespace GameCore::City {
inline void Religion::ChangeReligiousCombatBonus(int iDelta) {
    m_iReligiousCombatBonus += iDelta;
}
}
namespace GameCore::City {
inline int Religion::GetExtraReligiousHeal() const {
    return m_iExtraReligiousHeal;
}
}
namespace GameCore::City {
inline void Religion::ChangeExtraReligiousHeal(int iDelta) {
    m_iExtraReligiousHeal += iDelta;
}
}
namespace GameCore::City {
inline int Religion::GetNumExtraPromotions() const {
    return m_iNumExtraPromotions;
}
}
namespace GameCore::City {
inline void Religion::ChangeNumExtraPromotions(int iDelta) {
    m_iNumExtraPromotions += iDelta;
}
}
namespace GameCore::City {
inline const Instance& Religion::GetCity() const {
    return *m_pCity;
}
}
namespace GameCore::City {
inline ReligionTypes Religion::GetNextReligion() const {
    return m_eNextReligion;
}
}
namespace GameCore::City {
inline ReligionTypes Religion::GetLastRealReligion() const {
    return m_ePreviousRealReligion;
}
}

namespace GameCore::City {

// Linux XP2 RVA 0x2002a80
inline ReligionTypes Religion::GetMajorityReligion() const {
    return m_eMajorityReligion;
}

// Linux XP2 RVA 0x2be22e0
inline int Religion::GetReligiousCombatBonus() const {
    return m_iReligiousCombatBonus;
}

} // namespace GameCore::City
