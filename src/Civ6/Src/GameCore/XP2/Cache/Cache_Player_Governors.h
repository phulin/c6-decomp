#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::City { class Instance; }
namespace GameCore::Cache::Player { class Instance; }
namespace GameCore::Cache::PlayerGovernors::EventStream { class Entry; }
namespace GameCore { class HashID; }
namespace GameCore::Player { class Governors; }

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"

namespace GameCore::Cache::Player {

class Governors {
public:
    struct Values;
private:
    using CacheGovernorList = eastl::vector<GameCore::Cache::Governor::Instance, eastl::allocator>;
public:
    struct Values {
        GameCore::Cache::Player::Governors::CacheGovernorList m_aPlayerGovernors;
        int m_iGovernorPoints;
        int m_iGovernorPointsSpent;
        int m_iBaseTurnsToEstablish;
        bool m_bCanAppoint;
        bool m_bCanPromote;
    };
private:
    GameCore::Cache::Player::Instance * m_pkPlayer;
    GameCore::Cache::Player::Governors::Values m_kValues;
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
};

} // namespace GameCore::Cache::Player

#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
namespace GameCore::Cache::Player {
inline int Governors::GetGovernorPoints() const {
    return m_kValues.m_iGovernorPoints;
}
}
namespace GameCore::Cache::Player {
inline bool Governors::CanAppoint() const {
    return m_kValues.m_bCanAppoint;
}
}
namespace GameCore::Cache::Player {
inline bool Governors::CanPromote() const {
    return m_kValues.m_bCanPromote;
}
}
namespace GameCore::Cache::Player {
inline int Governors::GetGovernorPointsSpent() const {
    return m_kValues.m_iGovernorPointsSpent;
}
}
namespace GameCore::Cache::Player {
inline const int Governors::GetBaseTurnsUntilEstablished() const {
    return m_kValues.m_iBaseTurnsToEstablish;
}
}
