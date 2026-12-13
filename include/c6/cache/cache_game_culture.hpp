#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Game::Culture
namespace GameCore::Cache::Game {
class Culture {
public:
    // XP2 declaration 0x2746400
    Culture();
    // XP2 declaration 0x2746410
    ~Culture();
private:
    using CivicNode = GameCore::GameCulture::Reflection::CivicNode1;
    using CivicNodeList = eastl::vector<GameCore::GameCulture::Reflection::CivicNode1, eastl::allocator>;
    struct Values;
public:
    // XP2 declaration 0x2746430
    void Initialize(const GameCore::Game::Culture * pkGameCulture, bool bInitailizeChildObjects);
    // XP2 declaration 0x2746510
    void Uninitialize();
    // XP2 declaration 0x2746520
    void Update(const GameCore::Game::Culture * pkGameCulture, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27465b0
    bool HasCivic(GameCore::CivicTypes eCivic) const;
    // XP2 declaration 0x27465d0
    uint GetNumCivics() const;
    // XP2 declaration 0x27465e0
    const GameCore::Cache::Game::CivicList & GetActiveCivics() const;
    // XP2 declaration 0x27465f0
    int GetCivicCost(GameCore::CivicTypes eCivic) const;
    // XP2 declaration 0x2746610
    const GameCore::Cache::Game::CivicList & GetCivicPrerequisites(GameCore::CivicTypes eCivic) const;
    // XP2 declaration 0x27465a0
    const GameCore::Cache::Game::Culture::CivicNodeList & GetActiveCivicNodes() const;
    // XP2 declaration 0x2746440
    static void Fill(const GameCore::Game::Culture * pkGameCulture, GameCore::Cache::Game::Culture::Values & kValues, bool bUpdateChildObjects);
    // XP2 declaration 0x2746550
    static void Check(const GameCore::Game::Culture * pkGameCulture, const GameCore::Cache::Game::Culture::Values & kValues);
protected:
    GameCore::Cache::Game::Culture::Values m_kValues;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Game::Culture::Values
namespace GameCore::Cache::Game {
struct Culture::Values {
public:
    // XP2 declaration 0x2746630
    Values();
    // XP2 declaration 0x2746640
    ~Values();
    GameCore::Cache::Game::Culture::CivicNodeList m_vActiveCivicNodes;  // offset 0x0
    // XP2 declaration 0x2746420
    bool operator==(const GameCore::Cache::Game::Culture::Values & rhs) const;
};
}
#endif // XP2 scaffold
