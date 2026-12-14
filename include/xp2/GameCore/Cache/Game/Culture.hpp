#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::Game {

class Culture {
public:
    class Values;
    // XP2 declaration 0x2746400
    Culture();
    // XP2 declaration 0x2746410
    ~Culture();
    // XP2 declaration 0x2746430
    void Initialize(const GameCore::Game::Culture * pkGameCulture, bool bInitailizeChildObjects);
    // XP2 declaration 0x2746440
    // DWARF: static void Fill(const GameCore::Game::Culture * pkGameCulture, GameCore::Cache::Game::Culture::Values & kValues, bool bUpdateChildObjects);
    static void Fill(const GameCore::Game::Culture * pkGameCulture, xp2::Type<"GameCore::Cache::Game::Culture::Values"> & kValues, bool bUpdateChildObjects);
    // XP2 declaration 0x2746510
    void Uninitialize();
    // XP2 declaration 0x2746520
    void Update(const GameCore::Game::Culture * pkGameCulture, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x2746550
    // DWARF: static void Check(const GameCore::Game::Culture * pkGameCulture, const GameCore::Cache::Game::Culture::Values & kValues);
    static void Check(const GameCore::Game::Culture * pkGameCulture, const xp2::Type<"GameCore::Cache::Game::Culture::Values"> & kValues);
    // XP2 declaration 0x27465a0
    // DWARF: const GameCore::Cache::Game::Culture::CivicNodeList & GetActiveCivicNodes() const;
    const xp2::Type<"GameCore::Cache::Game::Culture::CivicNodeList"> & GetActiveCivicNodes() const;
    // XP2 declaration 0x27465b0
    bool HasCivic(GameCore::CivicTypes eCivic) const;
    // XP2 declaration 0x27465d0
    unsigned int GetNumCivics() const;
    // XP2 declaration 0x27465e0
    const GameCore::Cache::Game::CivicList & GetActiveCivics() const;
    // XP2 declaration 0x27465f0
    int GetCivicCost(GameCore::CivicTypes eCivic) const;
    // XP2 declaration 0x2746610
    const GameCore::Cache::Game::CivicList & GetCivicPrerequisites(GameCore::CivicTypes eCivic) const;
private:
    xp2::Type<"GameCore::Cache::Game::Culture::Values"> m_kValues;  // 0x0
};

class Culture::Values {
public:
    // XP2 declaration 0x2746420
    bool operator==(const Culture::Values & rhs) const;
    // XP2 declaration 0x2746630
    Values();
    // XP2 declaration 0x2746640
    ~Values();
private:
    xp2::Type<"GameCore::Cache::Game::Culture::CivicNodeList"> m_vActiveCivicNodes;  // 0x0
};

} // namespace xp2::GameCore::Cache::Game
