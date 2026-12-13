#pragma once

#if 0 // XP2 scaffold
// GameCore::Cache::Game::Techs
namespace GameCore::Cache::Game {
class Techs {
public:
    // XP2 declaration 0x2769ed0
    Techs();
    // XP2 declaration 0x2769ee0
    ~Techs();
private:
    using TechNode = GameCore::GameTechs::Reflection::TechNode1;
    using TechNodeList = eastl::vector<GameCore::GameTechs::Reflection::TechNode1, eastl::allocator>;
    struct Values;
public:
    // XP2 declaration 0x2769f00
    void Initialize(const GameCore::Game::Techs * pkGameTechs, bool bInitailizeChildObjects);
    // XP2 declaration 0x2769fe0
    void Uninitialize();
    // XP2 declaration 0x2769ff0
    void Update(const GameCore::Game::Techs * pkGameTechs, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x276a070
    bool HasTech(GameCore::TechTypes eTech) const;
    // XP2 declaration 0x276a0d0
    uint GetNumTechs() const;
    // XP2 declaration 0x276a0e0
    int GetTechCost(GameCore::TechTypes eTech) const;
    // XP2 declaration 0x276a100
    const GameCore::Cache::Game::TechList & GetTechPrerequisites(GameCore::TechTypes eTech) const;
    // XP2 declaration 0x276a120
    const GameCore::Cache::Game::TechList & GetActiveTechs() const;
    // XP2 declaration 0x276a0c0
    const GameCore::Cache::Game::Techs::TechNodeList & GetActiveTechNodes() const;
    // XP2 declaration 0x2769f10
    static void Fill(const GameCore::Game::Techs * pkGameTechs, GameCore::Cache::Game::Techs::Values & kValues, bool bUpdateChildObjects);
    // XP2 declaration 0x276a020
    static void Check(const GameCore::Game::Techs * pkGameTechs, const GameCore::Cache::Game::Techs::Values & kValues);
protected:
    // XP2 declaration 0x276a080
    const GameCore::Cache::Game::Techs::TechNode * GetTechNode(GameCore::TechTypes eTech) const;
    GameCore::Cache::Game::Techs::Values m_kValues;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Game::Techs::Values
namespace GameCore::Cache::Game {
struct Techs::Values {
public:
    // XP2 declaration 0x276a130
    Values();
    // XP2 declaration 0x276a140
    ~Values();
    GameCore::Cache::Game::Techs::TechNodeList m_vActiveTechNodes;  // offset 0x0
    // XP2 declaration 0x2769ef0
    bool operator==(const GameCore::Cache::Game::Techs::Values & rhs) const;
};
}
#endif // XP2 scaffold
