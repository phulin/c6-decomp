#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Player::Governors
namespace GameCore::Cache::Player {
class Governors {
private:
    using CacheGovernorList = eastl::vector<GameCore::Cache::Governor::Instance, eastl::allocator>;
    struct Values;
public:
    // XP2 declaration 0x27d7800
    Governors(GameCore::Cache::Player::Instance * pkPlayer);
    // XP2 declaration 0x27d7810
    ~Governors();
    // XP2 declaration 0x27d7820
    void Initialize(const GameCore::Player::Governors * pkGovernors, bool bInitailizeChildObjects);
    // XP2 declaration 0x27d7850
    void Uninitialize();
    // XP2 declaration 0x27d7830
    void Update(const GameCore::Player::Governors * pkGovernors, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27d79b0
    void Update(const GameCore::Cache::PlayerGovernors::EventStream::Entry & kEventData);
    // XP2 declaration 0x27a4940
    bool CanAppoint() const;
    // XP2 declaration 0x27d7a20
    bool CanAppointGovernor(GameCore::HashID eGovernorHash) const;
    // XP2 declaration 0x27d7a90
    bool CanEverAppointGovernor(GameCore::HashID eGovernorHash) const;
    // XP2 declaration 0x27a4950
    bool CanPromote() const;
    // XP2 declaration 0x27d7b00
    bool CanPromoteGovernor(GameCore::HashID eGovernorHash) const;
    // XP2 declaration 0x27d7b70
    bool CanEarnPromotion(GameCore::HashID eGovernorHash, GameCore::HashID ePromotionHash) const;
    // XP2 declaration 0x27d79c0
    bool HasGovernor(GameCore::HashID eGovernorHash) const;
    // XP2 declaration 0x27d7c00
    const GameCore::Cache::Governor::Instance * GetAssignedGovernor(GameCore::Cache::City::Instance * pkCity) const;
    // XP2 declaration 0x27d7c90
    const GameCore::Cache::City::Instance * GetAssignedCity(GameCore::Cache::Governor::Instance * pkGovernor) const;
    // XP2 declaration 0x27a48e0
    int GetGovernorPoints() const;
    // XP2 declaration 0x27a4960
    int GetGovernorPointsSpent() const;
    // XP2 declaration 0x27d7d10
    bool IsGovernorEstablished(GameCore::Cache::Governor::Instance * pkGovernor) const;
    // XP2 declaration 0x27d7d20
    bool CanAssignGovernor(GameCore::HashID eGovernorHash, GameCore::Cache::City::Instance * pkCity, GameCore::Player::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x27d7e20
    const GameCore::Cache::Governor::Instance * GetGovernor(GameCore::HashID eGovernorHash) const;
    // XP2 declaration 0x27d7e80
    bool GetGovernorList(eastl::vector<const GameCore::Cache::Governor::Instance *, eastl::allocator> * pGovernorList) const;
    // XP2 declaration 0x27d7cc0
    int GetTurnsToEstablish(GameCore::HashID eGovernorHash) const;
    // XP2 declaration 0x27a49c0
    const int GetBaseTurnsUntilEstablished() const;
    // XP2 declaration 0x27d7f00
    bool HasTitleBeenConsidered() const;
    // XP2 declaration 0x27d7f20
    void SetTitleConsidered(bool bConsidered);
    // XP2 declaration 0x27d7f40
    GameCore::HashID GetSecretSociety() const;
    // XP2 declaration 0x27d7fb0
    bool IsAwareOfSecretSociety(GameCore::HashID eSecretSocietyHash) const;
    // XP2 declaration 0x27d7890
    static void Fill(const GameCore::Player::Governors * pkGovernors, GameCore::Cache::Player::Governors::Values & kValues, bool bUpdateChildObjects);
    // XP2 declaration 0x27d7880
    static void Check(const GameCore::Player::Governors * pkGovernors, const GameCore::Cache::Player::Governors::Values & kValues);
private:
    GameCore::Cache::Player::Instance * m_pkPlayer;  // offset 0x0
    GameCore::Cache::Player::Governors::Values m_kValues;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Player::Governors::Values
namespace GameCore::Cache::Player {
struct Governors::Values {
public:
    // XP2 declaration 0x27d8010
    Values();
    // XP2 declaration 0x27d8020
    ~Values();
    // XP2 declaration 0x27d8050
    GameCore::Cache::Player::Governors::Values & operator=(const GameCore::Cache::Player::Governors::Values &);
    // XP2 declaration 0x27d99a0
    Values(GameCore::Cache::Player::Governors::Values &&);
    // XP2 declaration 0x27da230
    Values(const GameCore::Cache::Player::Governors::Values &);
    GameCore::Cache::Player::Governors::CacheGovernorList m_aPlayerGovernors;  // offset 0x0
    int m_iGovernorPoints;  // offset 0x20
    int m_iGovernorPointsSpent;  // offset 0x24
    int m_iBaseTurnsToEstablish;  // offset 0x28
    bool m_bCanAppoint;  // offset 0x2c
    bool m_bCanPromote;  // offset 0x2d
};
}
#endif // XP2 scaffold
