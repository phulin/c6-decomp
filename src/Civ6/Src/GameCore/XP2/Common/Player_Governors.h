#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Governor { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"

namespace GameCore::Player {

using GovernorList = RecycledIDContainer<GameCore::Governor::Instance, 8, 16>;

} // namespace GameCore::Player

class AutoVariableString;
namespace GameCore::Cache::Player { class Governors; }
namespace GameCore::City { class Instance; }
namespace GameCore::Governor { class Instance; }
namespace GameCore { class HashID; }
namespace GameCore::Player { class CityID; }
namespace GameCore::Player { class IInstance; }
namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Player_ComponentAccessor.h"

#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"

#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Player { class Governors; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Player::Governors &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Player::Governors &);
}

namespace GameCore::Player {

class Governors : public GameCore::Player::Component::IInstance {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Player::Governors &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Player::Governors &);
    friend class GameCore::Cache::Player::Governors;
    using const_iterator = RecycledIDContainer<GameCore::Governor::Instance, 8, 16>::const_iterator;
protected:
    static uint ms_uiComponentIndex;
public:
    static const uint GOVERNORS_LOGGING = 1704570286;
protected:
    int iStartingGovernorCount;
    GameCore::Player::GovernorList m_aPlayerGovernors;
    int m_iMaxGovernorTitles;
    GameCore::ParentPtr<GameCore::Player::Instance> m_pPlayer;
    FAutoArchiveClassContainer<GameCore::Player::Governors> m_syncArchive;
    FAutoVariable<int, GameCore::Player::Governors> m_iGovernorPoints;
    FAutoVariable<int, GameCore::Player::Governors> m_iNeutralizedIndefinitely;
    FAutoVariable<bool, GameCore::Player::Governors> m_bTitleConsidered;
    FAutoVariable<GameCore::GovernorTypes, GameCore::Player::Governors> m_eFavoredGovernor;
    FAutoVariable<int, GameCore::Player::Governors> m_iDiplomaticFavor;
public:
    // XP2 declaration 0x2b09410
    static const GameCore::Player::Governors & Get(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2b09440
    static const GameCore::Player::Governors & Get(const GameCore::Player::IInstance * pkPlayer);
    // XP2 declaration 0x2b09460
    static const GameCore::Player::Governors & Get(const GameCore::Player::IInstance & kPlayer);
    // XP2 declaration 0x2b09480
    static GameCore::Player::Governors & Edit(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2b094b0
    static GameCore::Player::Governors & Edit(GameCore::Player::IInstance * pkPlayer);
    // XP2 declaration 0x2b094d0
    static GameCore::Player::Governors & Edit(GameCore::Player::IInstance & kPlayer);
    // XP2 declaration 0x2b094f0
    static void Register(const char * pszComponentID, GameCore::Player::CreateComponentFunc kFunc);
    // XP2 declaration 0x2b09560
    static GameCore::Player::Governors * Create();
    // XP2 declaration 0x2b095d0
    Governors();
    // XP2 declaration 0x2b09880
    // XP2 declaration 0x2b09900
    virtual ~Governors();
    // XP2 declaration 0x2b09920
    virtual void Initialize(GameCore::Player::IInstance * pPlayer);
    // XP2 declaration 0x2b099e0
    virtual void Uninitialize();
    // XP2 declaration 0x2b099f0
    virtual void Reset();
    // XP2 declaration 0x2b09aa0
    void DoTurn();
    // XP2 declaration 0x2b09e20
    const bool HasGovernor(GameCore::GovernorTypes eGovernor) const;
    // XP2 declaration 0x2b09ec0
    const GameCore::Governor::Instance * GetGovernor(GameCore::GovernorTypes eGovernor) const;
    // XP2 declaration 0x2b09f70
    const GameCore::Governor::Instance * GetGovernor(int id) const;
    // XP2 declaration 0x2b0a020
    GameCore::Governor::Instance * EditGovernor(GameCore::GovernorTypes eGovernor);
    // XP2 declaration 0x2b0a0d0
    GameCore::Governor::Instance * EditGovernor(int id);
    // XP2 declaration 0x2b0a180
    const bool CanAppoint() const;
    // XP2 declaration 0x2b0a300
    const bool CanPromote() const;
    // XP2 declaration 0x2b0a430
    const bool CanAppointGovernor(GameCore::GovernorTypes eGovernor) const;
    // XP2 declaration 0x2b0a470
    const bool CanEverAppointGovernor(GameCore::GovernorTypes eGovernor) const;
    // XP2 declaration 0x2b0a840
    bool AppointGovernor(GameCore::GovernorTypes eGovernor);
    // XP2 declaration 0x2b0af80
    const bool CanPromoteGovernor(GameCore::GovernorTypes eGovernor) const;
    // XP2 declaration 0x2b0b100
    const bool CanEverEarnPromotion(GameCore::GovernorTypes eGovernor, GameCore::GovernorPromotionTypes ePromotion) const;
    // XP2 declaration 0x2b0b020
    const bool CanEarnPromotion(GameCore::GovernorTypes eGovernor, GameCore::GovernorPromotionTypes ePromotion) const;
    // XP2 declaration 0x2b0b180
    const bool CanEarnPromotion(const GameCore::Governor::Instance * pkGovernor, GameCore::GovernorPromotionTypes ePromotion) const;
    // XP2 declaration 0x2b0ac10
    bool PromoteGovernor(GameCore::GovernorTypes eGovernor, GameCore::GovernorPromotionTypes ePromotion);
    // XP2 declaration 0x2b0b3b0
    const bool CanAssignGovernor(GameCore::GovernorTypes eGovernor, GameCore::Player::CityID cityID, GameCore::Player::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2b0b4a0
    const bool CanAssignGovernor(const GameCore::Governor::Instance * pkGovernor, const GameCore::City::Instance * pkCity, GameCore::Player::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2b0b810
    void AssignGovernor(GameCore::GovernorTypes eGovernor, GameCore::Player::CityID cityID);
    // XP2 declaration 0x2b0b900
    void AssignGovernor(GameCore::Governor::Instance * pkGovernor, GameCore::City::Instance * pkCity);
    // XP2 declaration 0x2b0c290
    const GameCore::Governor::Instance * GetAssignedGovernor(const GameCore::City::Instance * pkCity) const;
    // XP2 declaration 0x2b0c360
    const GameCore::Governor::Instance * GetAssignedGovernor(GameCore::Player::CityID cityId) const;
    // XP2 declaration 0x2b0c430
    GameCore::Governor::Instance * EditAssignedGovernor(const GameCore::City::Instance * pkCity);
    // XP2 declaration 0x2b0bdc0
    void UnassignGovernor(GameCore::Governor::Instance * pkGovernor, bool bIsMove, bool bIsForced);
    // XP2 declaration 0x2b0c510
    void RemoveGovernorFromCity(const GameCore::City::Instance * pkCity);
    // XP2 declaration 0x2b0c5e0
    void NeutralizeGovernor(GameCore::Governor::Instance * pkGovernor, int iTurnDuration);
    // XP2 declaration 0x27d80d0
    const int GetGovernorPoints() const;
    // XP2 declaration 0x2b0c6e0
    void ChangeGovernorPoints(int iDelta);
    // XP2 declaration 0x2b0a240
    const int GetGovernorPointsSpent() const;
    // XP2 declaration 0x2b0c790
    void HandleGovernorTitleMessaging();
    // XP2 declaration 0x2b0c8b0
    const GameCore::City::Instance * GetAssignedCity(const GameCore::Governor::Instance * pkGovernor) const;
    // XP2 declaration 0x2b0c8e0
    GameCore::City::Instance * EditAssignedCity(GameCore::Governor::Instance * pkGovernor);
    // XP2 declaration 0x2b0c910
    bool IsGovernorEstablished(GameCore::Governor::Instance * pkGovernor);
    // XP2 declaration 0x2b0c920
    bool HaveIdleGovernors() const;
    // XP2 declaration 0x2428070
    const GameCore::Player::GovernorList & GetGovernors() const;
    // XP2 declaration 0x29077a0
    const int GetNumGovernors() const;
    // XP2 declaration 0x2b0cbd0
    const int GetBaseTurnsUntilEstablished() const;
    // XP2 declaration 0x2b0c240
    const int GetTurnsToEstablish(GameCore::HashID eGovernorHash) const;
    void SetMaxGovernorTitles(int);
    const int GetMaxGovernorTitles() const;
    // XP2 declaration 0x2a37f80
    bool GetNeutralizedIndefinitely() const;
    // XP2 declaration 0x2b0cbe0
    void ChangeNeutralizedIndefinitely(int iDelta);
    // XP2 declaration 0x27d8170
    bool HasTitleBeenConsidered() const;
    // XP2 declaration 0x2b0af40
    void SetTitleConsidered(bool bConsidered);
    // XP2 declaration 0x2b0a800
    GameCore::SecretSocietyTypes GetSecretSociety() const;
    // XP2 declaration 0x2b0a7c0
    bool IsAwareOfSecretSociety(GameCore::SecretSocietyTypes eSecretSociety) const;
    // XP2 declaration 0x242bd00
    void SetTargetGovernor(GameCore::GovernorTypes eGovernor);
    // XP2 declaration 0x2b0d860
    GameCore::GovernorTypes GetTargetGovernor();
    // XP2 declaration 0x242bd30
    void ChangeDiplomaticFavor(int iDelta);
    // XP2 declaration 0x2b0d870
    int GetDiplomaticFavor();
    // XP2 declaration 0x2b0ae20
    void HandleLogging(::String::Basic sEventType, GameCore::Governor::Instance * pkGovernor, GameCore::City::Instance * pkCity);
    // XP2 declaration 0x211e090
    GameCore::Player::Governors::const_iterator begin() const;
    // XP2 declaration 0x211e0a0
    GameCore::Player::Governors::const_iterator end() const;
    // XP2 declaration 0x2b0ccb0
    AutoVariableString toString() const;
};

inline GameCore::Player::Governors::const_iterator Governors::begin() const {
    return m_aPlayerGovernors.begin();
}

inline GameCore::Player::Governors::const_iterator Governors::end() const {
    return m_aPlayerGovernors.end();
}

inline const GameCore::Player::GovernorList & Governors::GetGovernors() const {
    return m_aPlayerGovernors;
}

inline void Governors::SetTargetGovernor(GameCore::GovernorTypes eGovernor) {
    m_eFavoredGovernor = eGovernor;
}

inline void Governors::ChangeDiplomaticFavor(int iDelta) {
    m_iDiplomaticFavor += iDelta;
}

inline const int Governors::GetGovernorPoints() const {
    return m_iGovernorPoints.get();
}

inline bool Governors::HasTitleBeenConsidered() const {
    return m_bTitleConsidered.get();
}

inline const int Governors::GetNumGovernors() const {
    return m_aPlayerGovernors.Size();
}

inline bool Governors::GetNeutralizedIndefinitely() const {
    return m_iNeutralizedIndefinitely.get() > 0;
}

inline GameCore::GovernorTypes Governors::GetTargetGovernor() {
    return m_eFavoredGovernor.get();
}

inline int Governors::GetDiplomaticFavor() {
    return m_iDiplomaticFavor.get();
}

} // namespace GameCore::Player
