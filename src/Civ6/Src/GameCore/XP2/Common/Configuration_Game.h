#pragma once

#include <memory>
#include <utility>
#include <vector>
#include <EASTL/fixed_vector.h>

namespace GameCore::Configuration::Player { class Instance; }

namespace GameCore::Configuration::Game {

using PlayerList = eastl::fixed_vector<const GameCore::Configuration::Player::Instance *, 64, true, eastl::allocator>;

} // namespace GameCore::Configuration::Game

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"

namespace GameCore::Configuration::Game {

using PlayerInstanceList = eastl::fixed_vector<GameCore::Configuration::Player::Instance, 64, true, eastl::allocator>;

} // namespace GameCore::Configuration::Game

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Configuration::Game {

using PlayerIDList = eastl::fixed_vector<GameCore::PlayerTypes, 64, true, eastl::allocator>;

} // namespace GameCore::Configuration::Game

namespace Localization { class String; }
namespace Serialization { class IStream; }

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Configuration::Game {

class Instance {
    friend ::Serialization::IStream & operator>>(::Serialization::IStream &, GameCore::Configuration::Game::Instance &);
    using MapTypeManager = ::Data::TypedVariantManager;
    using MapType = ::Data::TypedVariantMap;
protected:
    GameCore::Configuration::Game::Instance::MapTypeManager m_kVariantManager;
    GameCore::Configuration::Game::Instance::MapType * m_pkRootVariants;
    GameCore::Configuration::Game::Instance::MapType * m_pkGameVariants;
    GameCore::Configuration::Game::PlayerInstanceList m_aPlayerConfigurations;
    GameCore::Configuration::Player::Instance m_kEmptyPlayerConfiguration;
    GameCore::Configuration::Game::PlayerIDList m_aParticipantIDs;
    GameCore::Configuration::Game::PlayerList m_aParticipants;
    GameCore::Configuration::Map::Instance m_kMapConfiguration;
    GameCore::Configuration::Game::Instance::MapType m_kEmptyConfigurationMap;
    bool m_bOwnsValues;
public:
    // XP2 declaration 0x28e4460
    Instance();
    // XP2 declaration 0x28e45f0
    Instance(GameCore::Configuration::Game::Instance::MapType * pkVariants, bool bOwnsValues);
    // XP2 declaration 0x28e46d0
    ~Instance();
    // XP2 declaration 0x28e4750
    const char * GetRuleSet() const;
    // XP2 declaration 0x28e4770
    void SetRuleSet(const char * pszRuleset);
    // XP2 declaration 0x28e47b0
    int GetStartTurn() const;
    // XP2 declaration 0x28e47d0
    int GetStartYear() const;
    // XP2 declaration 0x28e47f0
    bool HasStartYear() const;
    // XP2 declaration 0x28e4810
    GameCore::TurnLimitTypes GetTurnLimitType() const;
    // XP2 declaration 0x28e4830
    int GetMaxTurns() const;
    // XP2 declaration 0x28e49a0
    GameCore::EraTypes GetStartEra() const;
    // XP2 declaration 0x28e49c0
    void SetStartEra(GameCore::EraTypes eEra);
    // XP2 declaration 0x28e4a20
    uint32 GetSyncRandomSeed() const;
    // XP2 declaration 0x28e4dd0
    bool IsTeamInUse(GameCore::TeamTypes eTeam) const;
    // XP2 declaration 0x28e4e30
    GameCore::RealismSettingTypes GetRealism() const;
    // XP2 declaration 0x28e4cb0
    GameCore::HandicapTypes GetHandicapType() const;
    // XP2 declaration 0x28e4850
    GameCore::TurnTimerTypes GetTurnTimerType() const;
    // XP2 declaration 0x28e4870
    GameCore::TurnPhaseTypes GetTurnPhaseType() const;
    // XP2 declaration 0x28e4910
    GameCore::TurnPhaseTypes GetLastTurnPhaseType() const;
    // XP2 declaration 0x28e4940
    void SetLastTurnPhaseType(GameCore::TurnPhaseTypes newType);
    // XP2 declaration 0x28e4960
    GameCore::GameSpeedTypes GetGameSpeedType() const;
    // XP2 declaration 0x28e4980
    GameCore::CalendarTypes GetCalendarType() const;
    // XP2 declaration 0x28e4cd0
    bool IsQuickMovement() const;
    // XP2 declaration 0x28e4cf0
    bool IsAnyMultiplayer() const;
    // XP2 declaration 0x28e48b0
    bool IsNetworkMultiplayer() const;
    // XP2 declaration 0x28e4d50
    bool IsSynchronousMultiplayer() const;
    // XP2 declaration 0x28e4d70
    bool IsHotseat() const;
    // XP2 declaration 0x28e4d20
    bool IsLAN() const;
    // XP2 declaration 0x28e4da0
    bool IsPlayByCloud() const;
    // XP2 declaration 0x28e4e60
    GameCore::Configuration::GameModeTypes GetGameMode() const;
    // XP2 declaration 0x28e4e80
    bool IsWorldBuilderEditor() const;
    // XP2 declaration 0x2c7e600
    const GameCore::Configuration::Game::Instance::MapType & GetRootValues() const;
    // XP2 declaration 0x263d8a0
    GameCore::Configuration::Game::Instance::MapType & EditRootValues();
    // XP2 declaration 0x28e8990
    const GameCore::Configuration::Game::Instance::MapType & GetGameValues() const;
    // XP2 declaration 0x29fbd50
    GameCore::Configuration::Game::Instance::MapType & EditGameValues();
    // XP2 declaration 0x263da90
    const GameCore::Configuration::Game::PlayerInstanceList & GetPlayers() const;
    // XP2 declaration 0x28e4ea0
    const GameCore::Configuration::Player::Instance & GetPlayerConfiguration(uint uiPlayerIndex) const;
    // XP2 declaration 0x28e8a80
    const GameCore::Configuration::Map::Instance & GetMapConfiguration() const;
    // XP2 declaration 0x28e4ed0
    uint GetParticipatingPlayerCount(bool bFullCivsOnly) const;
    // XP2 declaration 0x28e4f50
    uint GetAvailablePlayerCount() const;
    // XP2 declaration 0x28e4fa0
    GameCore::PlayerTypes GetFirstAvailablePlayer() const;
    // XP2 declaration 0x28e5010
    GameCore::PlayerTypes GetFirstNotInUsePlayer() const;
    // XP2 declaration 0x28e5080
    uint GetInUsePlayerCount() const;
    // XP2 declaration 0x28e50d0
    uint GetHumanPlayerCount() const;
    // XP2 declaration 0x28e5120
    uint GetAIPlayerCount() const;
    // XP2 declaration 0x28e5170
    uint GetHiddenPlayerCount() const;
    // XP2 declaration 0x28e51c0
    uint GetObserverCount() const;
    // XP2 declaration 0x2003e70
    const GameCore::Configuration::Game::PlayerIDList & GetParticipantsIDs() const;
    // XP2 declaration 0x2792270
    const GameCore::Configuration::Game::PlayerList & GetParticipants() const;
    // XP2 declaration 0x28e5210
    bool IsValidTeam(GameCore::TeamTypes eTeam) const;
    // XP2 declaration 0x28e5270
    uint GetTeamPlayerCount(GameCore::TeamTypes eTeam) const;
    // XP2 declaration 0x28e52f0
    Localization::String GetTeamName(GameCore::TeamTypes eTeam) const;
    // XP2 declaration 0x263d830
    GameCore::Configuration::Game::PlayerInstanceList & EditPlayers();
    // XP2 declaration 0x29fbd20
    GameCore::Configuration::Player::Instance & EditPlayerConfiguration(uint uiPlayerIndex);
    // XP2 declaration 0x28eabf0
    GameCore::Configuration::Map::Instance & EditMapConfiguration();
    // XP2 declaration 0x28e5350
    GameCore::Configuration::Game::Instance & operator=(const ::Data::TypedVariantMap & rhs);
    // XP2 declaration 0x28e4730
    GameCore::Configuration::Game::Instance::MapType * DisconnectValues();
    // XP2 declaration 0x28e55a0
    void UpdateMissingTeams();
    // XP2 declaration 0x28e5420
    void UpdatePlayerLists();
    // XP2 declaration 0x28e5650
    std::vector<std::pair<const char *, const char *>, std::allocator<std::pair<const char *, const char *> > > GetRequiredMods() const;
    // XP2 declaration 0x28e57e0
    std::vector<std::pair<const char *, const char *>, std::allocator<std::pair<const char *, const char *> > > GetEnabledMods() const;
protected:
    // XP2 declaration 0x28e4540
    void Initialize();
    // XP2 declaration 0x28e54d0
    void InitializeGameVariants();
    // XP2 declaration 0x28e5390
    void AllocateMap();
};

} // namespace GameCore::Configuration::Game

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Summary.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
inline const GameCore::Configuration::Game::PlayerInstanceList & GameCore::Configuration::Game::Instance::GetPlayers() const { return m_aPlayerConfigurations; }
inline const GameCore::Configuration::Game::PlayerList & GameCore::Configuration::Game::Instance::GetParticipants() const { return m_aParticipants; }
inline GameCore::Configuration::Map::Instance & GameCore::Configuration::Game::Instance::EditMapConfiguration() { return m_kMapConfiguration; }
namespace GameCore::Configuration::Game {
inline Instance::MapType& Instance::EditGameValues() {
    return *m_pkGameVariants;
}
}
namespace GameCore::Configuration::Game {
inline Instance::MapType& Instance::EditRootValues() {
    return *m_pkRootVariants;
}
}

namespace GameCore::Configuration::Game {
inline const Instance::MapType& Instance::GetRootValues() const {
    return *m_pkRootVariants;
}
}

namespace GameCore::Configuration::Game {

// Linux XP2 RVA 0x28e8990
inline const Instance::MapType& Instance::GetGameValues() const {
    return *m_pkGameVariants;
}

// Linux XP2 RVA 0x28e8a80
inline const GameCore::Configuration::Map::Instance& Instance::GetMapConfiguration() const {
    return m_kMapConfiguration;
}

// Linux XP2 RVA 0x29fbd20
inline GameCore::Configuration::Player::Instance& Instance::EditPlayerConfiguration(uint playerIndex) {
    return m_aPlayerConfigurations[playerIndex];
}

// Linux XP2 RVA 0x2003e70
inline const PlayerIDList& Instance::GetParticipantsIDs() const {
    return m_aParticipantIDs;
}

} // namespace GameCore::Configuration::Game

// Linux XP2 RVA 0x263d830
inline GameCore::Configuration::Game::PlayerInstanceList&
GameCore::Configuration::Game::Instance::EditPlayers() {
    return m_aPlayerConfigurations;
}

namespace GameCore::Configuration::Game { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

namespace GameCore::Configuration::Game {

// XP2 declaration 0x28e5640
GameCore::Configuration::Game::Instance & EditInstance();
// XP2 declaration 0x28e5630
const GameCore::Configuration::Game::Instance & GetInstance();
// XP2 declaration 0x28e5970
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Configuration::Game::Instance & readFrom);
// XP2 declaration 0x28e5a10
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Configuration::Game::Instance & writeTo);

} // namespace GameCore::Configuration::Game
