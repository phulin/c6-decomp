#pragma once

#include "Libraries.hpp"

namespace GameCore::Game { class Techs; }

#include "GameCore/Cache/Game/TechList.hpp"
#include "GameCore/GameTechs/Reflection/TechNode1.hpp"
#include "GameCore/TechTypes.hpp"
#include "uint.hpp"

namespace GameCore::Cache::Game {

class Techs {
    struct Values;
public:
    using TechNode = GameCore::GameTechs::Reflection::TechNode1;
private:
    using TechNodeList = eastl::vector<GameCore::GameTechs::Reflection::TechNode1, eastl::allocator>;
    struct Values {
        GameCore::Cache::Game::Techs::TechNodeList m_vActiveTechNodes;
        // XP2 declaration 0x2769ef0
        bool operator==(const GameCore::Cache::Game::Techs::Values & rhs) const;
    };
protected:
    GameCore::Cache::Game::Techs::Values m_kValues;
public:
    // XP2 declaration 0x2769ed0
    Techs() = default;
    // XP2 declaration 0x2769ee0
    ~Techs() = default;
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
};

} // namespace GameCore::Cache::Game
