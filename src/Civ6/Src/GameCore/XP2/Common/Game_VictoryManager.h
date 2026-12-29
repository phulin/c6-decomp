#pragma once

#include <memory>
#include <tuple>
#include <vector>

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game {

using VictoryProgressVector = std::vector<std::tuple<GameCore::TeamTypes, GameCore::VictoryTypes, int, int>, std::allocator<std::tuple<GameCore::TeamTypes, GameCore::VictoryTypes, int, int> > >;

} // namespace GameCore::Game

namespace GameCore::Cache::Game { class VictoryManager; }
namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameCore::Game { class VictoryManager; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Game::VictoryManager &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Game::VictoryManager &);
}

namespace GameCore::Game {

class VictoryManager {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Game::VictoryManager &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Game::VictoryManager &);
    friend class GameCore::Cache::Game::VictoryManager;
    struct DefeatRequirement;
    struct VictoryRequirement;
    using DefeatRequirementVector = std::vector<GameCore::Game::VictoryManager::DefeatRequirement, std::allocator<GameCore::Game::VictoryManager::DefeatRequirement> >;
    using VictoryRequirementVector = std::vector<GameCore::Game::VictoryManager::VictoryRequirement, std::allocator<GameCore::Game::VictoryManager::VictoryRequirement> >;
    struct DefeatRequirement {
        GameCore::PlayerTypes PlayerId;
        GameCore::DefeatTypes DefeatType;
        GameEffects::RequirementSetReference RequirementSet;
        GameCore::Message::Handle RequirementSetEventHandle;
    };
    struct VictoryRequirement {
        GameCore::TeamTypes TeamId;
        GameCore::VictoryTypes VictoryType;
        bool RequiresMultipleTeams;
        GameEffects::RequirementSetReference RequirementSet;
        GameCore::Message::Handle RequirementSetEventHandle;
    };
    bool m_Initialized;
    GameCore::TeamTypes m_WinningTeam;
    GameCore::VictoryTypes m_WinningVictoryType;
    GameCore::Message::Handle m_OnPlayerRevivedEventHandle;
    std::vector<bool, std::allocator<bool> > m_EnabledVictories;
    std::vector<bool, std::allocator<bool> > m_EnabledDefeats;
    GameCore::Game::VictoryProgressVector m_VictoryProgress;
    GameCore::Game::VictoryManager::DefeatRequirementVector m_DefeatRequirements;
    GameCore::Game::VictoryManager::VictoryRequirementVector m_VictoryRequirements;
public:
    // XP2 declaration 0x2a31aa0
    VictoryManager();
    // XP2 declaration 0x2a31af0
    ~VictoryManager();
    VictoryManager(const GameCore::Game::VictoryManager &);
    GameCore::Game::VictoryManager & operator=(const GameCore::Game::VictoryManager &);
    // XP2 declaration 0x2a31b30
    bool Initialize();
    // XP2 declaration 0x2a31db0
    bool IsInitialized() const;
    // XP2 declaration 0x2a31dc0
    void Uninitialize();
    // XP2 declaration 0x2a31f00
    bool InitializeGlobalDefeats();
    // XP2 declaration 0x2a32420
    bool InitializePlayer(const GameCore::Player::Instance * player);
    // XP2 declaration 0x2a32d40
    bool IsDefeatEnabled(GameCore::DefeatTypes defeat) const;
    // XP2 declaration 0x2a32d90
    bool IsVictoryEnabled(GameCore::VictoryTypes victory) const;
    // XP2 declaration 0x2a32de0
    void RetirePlayer(GameCore::PlayerTypes player);
    // XP2 declaration 0x2a33790
    GameCore::TeamTypes GetWinningTeam() const;
    // XP2 declaration 0x2a337a0
    bool SetWinningTeam(GameCore::TeamTypes team, GameCore::VictoryTypes victoryType);
    // XP2 declaration 0x2a33ac0
    GameCore::VictoryTypes GetWinningVictoryType() const;
    // XP2 declaration 0x2a33ad0
    GameEffects::RequirementSetReference GetDefeatRequirements(GameCore::DefeatTypes defeat, GameCore::PlayerTypes player);
    // XP2 declaration 0x2a33b80
    GameEffects::RequirementSetReference GetVictoryRequirements(GameCore::VictoryTypes victory, GameCore::TeamTypes team);
    const GameCore::Game::VictoryManager::DefeatRequirementVector & GetDefeatRequirements() const;
    // XP2 declaration 0x2003830
    const GameCore::Game::VictoryManager::VictoryRequirementVector & GetVictoryRequirements() const;
    // XP2 declaration 0x2a33c40
    bool GetVictoryProgress(GameCore::TeamTypes eTeam, GameCore::VictoryTypes eVictory, int & current, int & total) const;
protected:
    // XP2 declaration 0x2a32320
    void CullRequirements();
    // XP2 declaration 0x2a33e00
    void HandleGlobalDefeat(GameCore::DefeatTypes defeatType);
    // XP2 declaration 0x2a32df0
    void HandlePlayerDefeat(GameCore::PlayerTypes defeatedPlayer, GameCore::DefeatTypes defeatType);
    // XP2 declaration 0x2a337c0
    void HandleTeamVictory(GameCore::TeamTypes team, GameCore::VictoryTypes victoryType);
    // XP2 declaration 0x2a340b0
    void Fill(GameCore::Game::VictoryProgressVector & kProgress) const;
};

} // namespace GameCore::Game

inline const GameCore::Game::VictoryManager::VictoryRequirementVector &
GameCore::Game::VictoryManager::GetVictoryRequirements() const {
    return m_VictoryRequirements;
}
