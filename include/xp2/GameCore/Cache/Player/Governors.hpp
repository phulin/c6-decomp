#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::Player {

class Governors {
public:
    class Values;
    // XP2 declaration 0x27a48e0
    int GetGovernorPoints() const;
    // XP2 declaration 0x27a4940
    bool CanAppoint() const;
    // XP2 declaration 0x27a4950
    bool CanPromote() const;
    // XP2 declaration 0x27a4960
    int GetGovernorPointsSpent() const;
    // XP2 declaration 0x27a49c0
    const int GetBaseTurnsUntilEstablished() const;
    // XP2 declaration 0x27d7800
    Governors(GameCore::Cache::Player::Instance * pkPlayer);
    // XP2 declaration 0x27d7810
    ~Governors();
    // XP2 declaration 0x27d7820
    void Initialize(const GameCore::Player::Governors * pkGovernors, bool bInitailizeChildObjects);
    // XP2 declaration 0x27d7830
    void Update(const GameCore::Player::Governors * pkGovernors, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27d7850
    void Uninitialize();
    // XP2 declaration 0x27d7880
    // DWARF: static void Check(const GameCore::Player::Governors * pkGovernors, const GameCore::Cache::Player::Governors::Values & kValues);
    static void Check(const GameCore::Player::Governors * pkGovernors, const xp2::Type<"GameCore::Cache::Player::Governors::Values"> & kValues);
    // XP2 declaration 0x27d7890
    // DWARF: static void Fill(const GameCore::Player::Governors * pkGovernors, GameCore::Cache::Player::Governors::Values & kValues, bool bUpdateChildObjects);
    static void Fill(const GameCore::Player::Governors * pkGovernors, xp2::Type<"GameCore::Cache::Player::Governors::Values"> & kValues, bool bUpdateChildObjects);
    // XP2 declaration 0x27d79b0
    void Update(const GameCore::Cache::PlayerGovernors::EventStream::Entry & kEventData);
    // XP2 declaration 0x27d79c0
    bool HasGovernor(GameCore::HashID eGovernorHash) const;
    // XP2 declaration 0x27d7a20
    bool CanAppointGovernor(GameCore::HashID eGovernorHash) const;
    // XP2 declaration 0x27d7a90
    bool CanEverAppointGovernor(GameCore::HashID eGovernorHash) const;
    // XP2 declaration 0x27d7b00
    bool CanPromoteGovernor(GameCore::HashID eGovernorHash) const;
    // XP2 declaration 0x27d7b70
    bool CanEarnPromotion(GameCore::HashID eGovernorHash, GameCore::HashID ePromotionHash) const;
    // XP2 declaration 0x27d7c00
    const GameCore::Cache::Governor::Instance * GetAssignedGovernor(GameCore::Cache::City::Instance * pkCity) const;
    // XP2 declaration 0x27d7c90
    const GameCore::Cache::City::Instance * GetAssignedCity(GameCore::Cache::Governor::Instance * pkGovernor) const;
    // XP2 declaration 0x27d7cc0
    int GetTurnsToEstablish(GameCore::HashID eGovernorHash) const;
    // XP2 declaration 0x27d7d10
    bool IsGovernorEstablished(GameCore::Cache::Governor::Instance * pkGovernor) const;
    // XP2 declaration 0x27d7d20
    bool CanAssignGovernor(GameCore::HashID eGovernorHash, GameCore::Cache::City::Instance * pkCity, GameCore::Player::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x27d7e20
    const GameCore::Cache::Governor::Instance * GetGovernor(GameCore::HashID eGovernorHash) const;
    // XP2 declaration 0x27d7e80
    // DWARF: bool GetGovernorList(eastl::vector<const GameCore::Cache::Governor::Instance *, eastl::allocator> * pGovernorList) const;
    bool GetGovernorList(xp2::Type<"eastl::vector<const GameCore::Cache::Governor::Instance *, eastl::allocator>"> * pGovernorList) const;
    // XP2 declaration 0x27d7f00
    bool HasTitleBeenConsidered() const;
    // XP2 declaration 0x27d7f20
    void SetTitleConsidered(bool bConsidered);
    // XP2 declaration 0x27d7f40
    GameCore::HashID GetSecretSociety() const;
    // XP2 declaration 0x27d7fb0
    bool IsAwareOfSecretSociety(GameCore::HashID eSecretSocietyHash) const;
private:
    GameCore::Cache::Player::Instance * m_pkPlayer;  // 0x0
    xp2::Type<"GameCore::Cache::Player::Governors::Values"> m_kValues;  // 0x8
};

class Governors::Values {
public:
    // XP2 declaration 0x27d8010
    Values();
    // XP2 declaration 0x27d8020
    ~Values();
    // XP2 declaration 0x27d8050
    Governors::Values & operator=(const Governors::Values &);
    // XP2 declaration 0x27d99a0
    Values(Governors::Values &&);
    // XP2 declaration 0x27da230
    Values(const Governors::Values &);
private:
    xp2::Type<"GameCore::Cache::Player::Governors::CacheGovernorList"> m_aPlayerGovernors;  // 0x0
    int m_iGovernorPoints;  // 0x20
    int m_iGovernorPointsSpent;  // 0x24
    int m_iBaseTurnsToEstablish;  // 0x28
    bool m_bCanAppoint;  // 0x2c
    bool m_bCanPromote;  // 0x2d
};

} // namespace xp2::GameCore::Cache::Player
