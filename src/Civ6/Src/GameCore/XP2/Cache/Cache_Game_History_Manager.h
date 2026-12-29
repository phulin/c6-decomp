#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game::History { class Manager; }
namespace GameCore::Game::History { class Moment; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameHistoryManager_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Cache::Game::History {

class Manager {
public:
    struct Values;
    using Moment = GameCore::GameHistoryManager::Reflection::Moment1;
private:
    using MomentVector = eastl::vector<GameCore::GameHistoryManager::Reflection::Moment1, eastl::allocator>;
public:
    struct Values {
        GameCore::Cache::Game::History::Manager::MomentVector m_vkMoments;
        // XP2 declaration 0x275e010
        bool operator==(const GameCore::Cache::Game::History::Manager::Values & rhs) const;
    };
protected:
    GameCore::Cache::Game::History::Manager::Values m_kValues;
public:
    // XP2 declaration 0x275dd50
    Manager();
    // XP2 declaration 0x275dd60
    ~Manager();
    // XP2 declaration 0x275dd70
    void Initialize(const GameCore::Game::History::Manager * pkGameHistoryManager, bool bInitailizeChildObjects);
    // XP2 declaration 0x275de00
    void Uninitialize();
    // XP2 declaration 0x275de10
    void Update(const GameCore::Game::History::Manager * pkGameHistoryManager, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x275de90
    void Update(const GameCore::Cache::Game::History::Manager::Values & kValues);
    // XP2 declaration 0x275dea0
    void Update(const GameCore::Cache::Game::History::Manager::Moment & kValues);
    // XP2 declaration 0x275deb0
    GameCore::MomentTypes GetMomentType(int iID) const;
    // XP2 declaration 0x275df60
    int GetMomentTurn(int iID) const;
    // XP2 declaration 0x275df80
    GameCore::EraTypes GetMomentGameEra(int iID) const;
    // XP2 declaration 0x275dfa0
    GameCore::PlayerTypes GetMomentActingPlayer(int iID) const;
    // XP2 declaration 0x275dfc0
    void GetMomentExtraData(int iID, eastl::vector<eastl::pair<GameCore::MomentDataTypes, int>, eastl::allocator> & vExtraData) const;
    // XP2 declaration 0x275e000
    int GetMomentCount() const;
    // XP2 declaration 0x275ded0
    const GameCore::Cache::Game::History::Manager::Moment * GetMoment(int iID) const;
    // XP2 declaration 0x275e1b0
    const GameCore::Cache::Game::History::Manager::MomentVector * GetAllMoments() const;
    // XP2 declaration 0x275dd80
    static void Fill(const GameCore::Game::History::Manager * pkGameHistoryManager, GameCore::Cache::Game::History::Manager::Values & kValues, bool bUpdateChildObjects);
    // XP2 declaration 0x275e150
    static void Fill(const GameCore::Game::History::Manager * pkGameHistoryManager, GameCore::Cache::Game::History::Manager::Moment & kValues, bool bUpdateChildObjects);
    // XP2 declaration 0x275de40
    static void Check(const GameCore::Game::History::Manager * pkGameHistoryManager, const GameCore::Cache::Game::History::Manager::Values & kValues);
protected:
    // XP2 declaration 0x275e0a0
    static void CopyMoment(GameCore::Cache::Game::History::Manager::Moment & kDest, const GameCore::Game::History::Moment & kSrc);
};

} // namespace GameCore::Cache::Game::History
