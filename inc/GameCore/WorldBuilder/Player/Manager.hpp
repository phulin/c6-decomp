#pragma once
namespace GameCore::WorldBuilder::Player { class CommandUninitialize; }
namespace GameCore::WorldBuilder::Player { class CommandSetLeader; }
namespace GameCore::WorldBuilder::Player { class CommandInitialize; }

#include "Libraries.hpp"

namespace GameCore { struct PlotCoord; }

#include "GameCore/CivicTypes.hpp"
#include "GameCore/CivilizationLevelTypes.hpp"
#include "GameCore/CivilizationTypes.hpp"
#include "GameCore/EraTypes.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/LeaderTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/SlotStatus.hpp"
#include "GameCore/TechTypes.hpp"

namespace GameCore::WorldBuilder::Player {

class Manager {
    friend class ::GameCore::WorldBuilder::Player::CommandUninitialize;
    friend class ::GameCore::WorldBuilder::Player::CommandSetLeader;
    friend class ::GameCore::WorldBuilder::Player::CommandInitialize;
public:
    // XP2 declaration 0x2d6dcb0
    Manager();
    // XP2 declaration 0x2d6dcc0
    ~Manager();
    // XP2 declaration 0x2d6dcd0
    void Initialize();
    // XP2 declaration 0x2d6dce0
    void Uninitialize();
    // XP2 declaration 0x2d6dcf0
    bool InitializePlayer(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d6ddc0
    void UninitializePlayer(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d6df20
    bool IsPlayerInitialized(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2d6df80
    bool SetPlayerLeader(GameCore::PlayerTypes ePlayer, GameCore::LeaderTypes eLeader, GameCore::CivilizationTypes eCivilization, GameCore::CivilizationLevelTypes eCivLevel);
    // XP2 declaration 0x2d6e060
    bool SetPlayerSlotStatus(GameCore::PlayerTypes ePlayer, GameCore::SlotStatus eSlotStatus);
    // XP2 declaration 0x2d6e090
    bool SetPlayerStartingPosition(GameCore::PlayerTypes ePlayer, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2d6e0d0
    bool SetLeaderStartingPosition(GameCore::LeaderTypes eLeader, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2d6e110
    bool SetCivilizationStartingPosition(GameCore::CivilizationTypes eCiv, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2d6e150
    bool SetRandomMajorStartingPosition(const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2d6e180
    bool SetRandomMinorStartingPosition(const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2d6e1b0
    bool ClearPlayerStartingPosition(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d6e210
    bool ClearStartingPosition(const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2d6e240
    bool SetEra(GameCore::PlayerTypes ePlayer, GameCore::EraTypes eEra);
    // XP2 declaration 0x2d6e310
    bool SetHasTech(GameCore::PlayerTypes ePlayer, GameCore::TechTypes eTech, int iProgress);
    // XP2 declaration 0x2d6e3d0
    bool SetHasCivic(GameCore::PlayerTypes ePlayer, GameCore::CivicTypes eCivic, int iProgress);
    // XP2 declaration 0x2d6e490
    bool SetGold(GameCore::PlayerTypes ePlayer, GameCore::FixedPoint xAmount);
    // XP2 declaration 0x2d6e550
    bool SetFaith(GameCore::PlayerTypes ePlayer, GameCore::FixedPoint xAmount);
    // XP2 declaration 0x2d6e610
    GameCore::PlayerTypes AddPlayer(bool bAI);
    // XP2 declaration 0x2d6cbf0
    static GameCore::WorldBuilder::Player::Manager & GetInstance();
    // XP2 declaration 0x2d6cd60
    static void OnPlayerAdded();
    // XP2 declaration 0x2d6ce30
    static void OnPlayerRemoved(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d6d150
    static void OnPlayerEdited(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2d6d470
    static void OnPlayerTechEdited(GameCore::PlayerTypes ePlayer, GameCore::TechTypes eTech, int iProgress);
    // XP2 declaration 0x2d6d680
    static void OnPlayerCivicEdited(GameCore::PlayerTypes ePlayer, GameCore::CivicTypes eCivic, int iProgress);
    // XP2 declaration 0x2d6dc00
    static void OnStartPosChanged(int iPlot);
private:
    // XP2 declaration 0x2d6cc00
    bool DoInitializePlayer(GameCore::PlayerTypes ePlayer);
    Manager(const GameCore::WorldBuilder::Player::Manager &);
    GameCore::WorldBuilder::Player::Manager & operator=(const GameCore::WorldBuilder::Player::Manager &);
};

} // namespace GameCore::WorldBuilder::Player
