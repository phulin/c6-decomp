#pragma once

#include "XP2/Types.hpp"
#include "GameCore/GameCulture/Reflection/CivicNode1.hpp"
#include <EASTL/vector.h>

namespace GameCore::Cache::Game {

class Culture {
public:
    using CivicNode = GameCore::GameCulture::Reflection::CivicNode1;
    using CivicNodeList = eastl::vector<GameCore::GameCulture::Reflection::CivicNode1>;

    class Values {
    public:
        // XP2 declaration 0x2746420
        bool operator==(const Culture::Values & rhs) const;
        // XP2 declaration 0x2746630
        Values();
        // XP2 declaration 0x2746640
        ~Values();
    private:
        CivicNodeList m_vActiveCivicNodes;  // 0x0
    };

    // XP2 declaration 0x2746400
    Culture();
    // XP2 declaration 0x2746410
    ~Culture();
    // XP2 declaration 0x2746430
    void Initialize(const GameCore::Game::Culture * pkGameCulture, bool bInitailizeChildObjects);
    // XP2 declaration 0x2746440
    // DWARF: static void Fill(const GameCore::Game::Culture * pkGameCulture, GameCore::Cache::Game::Culture::Values & kValues, bool bUpdateChildObjects);
    static void Fill(const GameCore::Game::Culture * pkGameCulture, Values & kValues, bool bUpdateChildObjects);
    // XP2 declaration 0x2746510
    void Uninitialize();
    // XP2 declaration 0x2746520
    void Update(const GameCore::Game::Culture * pkGameCulture, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x2746550
    // DWARF: static void Check(const GameCore::Game::Culture * pkGameCulture, const GameCore::Cache::Game::Culture::Values & kValues);
    static void Check(const GameCore::Game::Culture * pkGameCulture, const Values & kValues);
    // XP2 declaration 0x27465a0
    // DWARF: const GameCore::Cache::Game::Culture::CivicNodeList & GetActiveCivicNodes() const;
    const CivicNodeList & GetActiveCivicNodes() const;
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
    Values m_kValues;  // 0x0
};

} // namespace GameCore::Cache::Game
