#pragma once

#include "XP2/Types.hpp"
#include <EASTL/fixed_vector.h>
#include <EASTL/hash_map.h>
#include "Data/TypedVariant.hpp"
#include "String/Basic.hpp"
#include <memory>
#include <vector>

namespace GameCore::Phase { class Processor; }
namespace Simulation { struct AutoplayEffects; }
namespace Simulation::Initialization { struct PlayerStorage; }

namespace GameCore::Player {

class Manager {
public:
    struct AIPlayerComponentEntry;
    struct PlayerComponentEntry;
    Manager();
    explicit Manager(GameCore::PlayerTypes local_observer);
    ~Manager();
    // XP2 declaration 0x2667930
    GameCore::PlayerTypes GetLocalObserver() const;
    bool ObserverCanSeePlayer(GameCore::PlayerTypes ePlayer) const;
    void SetAsObserver(GameCore::PlayerTypes ePlayer, GameCore::Phase::Processor& processor, const Simulation::AutoplayEffects& hooks);
    // XP2 declaration 0x2b52d80
    void InitializeLocalObserver(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2b52e00
    const char * GetCivilizationName(GameCore::PlayerTypes ePlayer) const;
protected:
    // The active roster stores its observer on the turn processor.
    std::weak_ptr<Simulation::Initialization::PlayerStorage> boundRoster;
private:
    using PlayerComponentRegistry = std::vector<PlayerComponentEntry>;
    using AIPlayerComponentRegistry = std::vector<AIPlayerComponentEntry>;
    using PlayerInstanceVector = std::vector<std::unique_ptr<GameCore::Player::Instance>>;
    using PlayerReferenceVector = std::vector<GameCore::Player::Instance*>;

    bool m_Initialized;  // 0x0
    unsigned int m_uiPlayerCount;  // 0x4
    PlayerReferenceVector m_aIndexToPlayer;  // 0x8
    PlayerReferenceVector m_aIDToPlayer;  // 0x20
    PlayerInstanceVector m_aAllocatedPlayers;  // 0x38
    GameCore::Player::List m_aAlivePlayers;  // 0x50
    GameCore::Player::IDList m_aAlivePlayerIDs;  // 0x278
    GameCore::Player::List m_aWasEverAlivePlayers;  // 0x3a8
    GameCore::Player::IDList m_aWasEverAlivePlayerIDs;  // 0x5d0
    GameCore::Player::List m_aAliveMajorCivs;  // 0x700
    GameCore::Player::IDList m_aAliveMajorCivIDs;  // 0x928
    GameCore::Player::List m_aWasEverAliveMajorCivs;  // 0xa58
    GameCore::Player::IDList m_aWasEverAliveMajorCivIDs;  // 0xc80
    GameCore::Player::List m_aAliveMinorCivs;  // 0xdb0
    GameCore::Player::IDList m_aAliveMinorCivIDs;  // 0xfd8
    GameCore::Player::List m_aAliveFreeCityCivs;  // 0x1108
    GameCore::Player::IDList m_aAliveFreeCityCivIDs;  // 0x1330
    GameCore::Player::List m_aWasEverAliveMinorCivs;  // 0x1460
    GameCore::Player::List m_aAliveBarbarianCivs;  // 0x1688
    GameCore::Player::IDList m_aAliveBarbarianCivIDs;  // 0x18b0
    GameCore::Player::TeamMap m_aTeamPlayersMap;  // 0x19e0
    GameCore::Player::IndexList m_aIDToIndex;  // 0x1a08
    GameCore::Player::IDList m_aIDToID;  // 0x1b38
    GameCore::PlayerTypes m_eLocalPlayer{static_cast<GameCore::PlayerTypes>(-1)};  // 0x1c68
    GameCore::PlayerTypes m_eLocalObserver{static_cast<GameCore::PlayerTypes>(-1)};  // 0x1c6c
    PlayerComponentRegistry m_kPlayerComponentRegistry;  // 0x1c70
    AIPlayerComponentRegistry m_kAIPlayerComponentRegistry;  // 0x1c88
    ::Data::TypedVariantMap m_kDefaultProperties;  // 0x1ca0
};

struct Manager::PlayerComponentEntry {
    PlayerComponentEntry();
    ~PlayerComponentEntry();
    PlayerComponentEntry(PlayerComponentEntry&&) noexcept;
    PlayerComponentEntry(const PlayerComponentEntry&);

    unsigned int m_uiID;  // 0x0
    String::BasicA m_szID;  // 0x8
    CreateComponentFunc m_kCreator;  // 0x10
};

struct Manager::AIPlayerComponentEntry {
    AIPlayerComponentEntry();
    ~AIPlayerComponentEntry();
    AIPlayerComponentEntry(AIPlayerComponentEntry&&) noexcept;
    AIPlayerComponentEntry(const AIPlayerComponentEntry&);

    unsigned int m_uiID;  // 0x0
    String::BasicA m_szID;  // 0x8
    CreateAIComponentFunc m_kCreator;  // 0x10
};

} // namespace GameCore::Player
