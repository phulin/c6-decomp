#pragma once

#include "xp2/types.hpp"

#include <EASTL/utility.h>
#include <EASTL/vector.h>

namespace GameCore::Cache::Game::History {

class Manager {
public:
    class Values;
    // XP2 declaration 0x275dd50
    Manager();
    // XP2 declaration 0x275dd60
    ~Manager();
    // XP2 declaration 0x275dd70
    void Initialize(const GameCore::Game::History::Manager * pkGameHistoryManager, bool bInitailizeChildObjects);
    // XP2 declaration 0x275dd80
    // DWARF: static void Fill(const GameCore::Game::History::Manager * pkGameHistoryManager, GameCore::Cache::Game::History::Manager::Values & kValues, bool bUpdateChildObjects);
    static void Fill(const GameCore::Game::History::Manager * pkGameHistoryManager, xp2::Type<"GameCore::Cache::Game::History::Manager::Values"> & kValues, bool bUpdateChildObjects);
    // XP2 declaration 0x275de00
    void Uninitialize();
    // XP2 declaration 0x275de10
    void Update(const GameCore::Game::History::Manager * pkGameHistoryManager, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x275de40
    // DWARF: static void Check(const GameCore::Game::History::Manager * pkGameHistoryManager, const GameCore::Cache::Game::History::Manager::Values & kValues);
    static void Check(const GameCore::Game::History::Manager * pkGameHistoryManager, const xp2::Type<"GameCore::Cache::Game::History::Manager::Values"> & kValues);
    // XP2 declaration 0x275de90
    // DWARF: void Update(const GameCore::Cache::Game::History::Manager::Values & kValues);
    void Update(const xp2::Type<"GameCore::Cache::Game::History::Manager::Values"> & kValues);
    // XP2 declaration 0x275dea0
    // DWARF: void Update(const GameCore::Cache::Game::History::Manager::Moment & kValues);
    void Update(const xp2::Type<"GameCore::Cache::Game::History::Manager::Moment"> & kValues);
    // XP2 declaration 0x275deb0
    GameCore::MomentTypes GetMomentType(int iID) const;
    // XP2 declaration 0x275ded0
    // DWARF: const GameCore::Cache::Game::History::Manager::Moment * GetMoment(int iID) const;
    const xp2::Type<"GameCore::Cache::Game::History::Manager::Moment"> * GetMoment(int iID) const;
    // XP2 declaration 0x275df60
    int GetMomentTurn(int iID) const;
    // XP2 declaration 0x275df80
    GameCore::EraTypes GetMomentGameEra(int iID) const;
    // XP2 declaration 0x275dfa0
    GameCore::PlayerTypes GetMomentActingPlayer(int iID) const;
    // XP2 declaration 0x275dfc0
    // DWARF: void GetMomentExtraData(int iID, eastl::vector<eastl::pair<GameCore::MomentDataTypes, int>, eastl::allocator> & vExtraData) const;
    void GetMomentExtraData(int iID, eastl::vector<eastl::pair<GameCore::MomentDataTypes, int>> & vExtraData) const;
    // XP2 declaration 0x275e000
    int GetMomentCount() const;
protected:
    // XP2 declaration 0x275e0a0
    // DWARF: static void CopyMoment(GameCore::Cache::Game::History::Manager::Moment & kDest, const GameCore::Game::History::Moment & kSrc);
    static void CopyMoment(xp2::Type<"GameCore::Cache::Game::History::Manager::Moment"> & kDest, const GameCore::Game::History::Moment & kSrc);
public:
    // XP2 declaration 0x275e150
    // DWARF: static void Fill(const GameCore::Game::History::Manager * pkGameHistoryManager, GameCore::Cache::Game::History::Manager::Moment & kValues, bool bUpdateChildObjects);
    static void Fill(const GameCore::Game::History::Manager * pkGameHistoryManager, xp2::Type<"GameCore::Cache::Game::History::Manager::Moment"> & kValues, bool bUpdateChildObjects);
    // XP2 declaration 0x275e1b0
    // DWARF: const GameCore::Cache::Game::History::Manager::MomentVector * GetAllMoments() const;
    const xp2::Type<"GameCore::Cache::Game::History::Manager::MomentVector"> * GetAllMoments() const;
private:
    xp2::Type<"GameCore::Cache::Game::History::Manager::Values"> m_kValues;  // 0x0
};

class Manager::Values {
public:
    // XP2 declaration 0x275e010
    bool operator==(const Manager::Values & rhs) const;
    // XP2 declaration 0x275e1c0
    Values();
    // XP2 declaration 0x275e1d0
    ~Values();
    // XP2 declaration 0x275e1e0
    Manager::Values & operator=(const Manager::Values &);
private:
    xp2::Type<"GameCore::Cache::Game::History::Manager::MomentVector"> m_vkMoments;  // 0x0
};

} // namespace GameCore::Cache::Game::History
