#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::Game {

class Techs {
public:
    class Values;
    // XP2 declaration 0x2769ed0
    Techs();
    // XP2 declaration 0x2769ee0
    ~Techs();
    // XP2 declaration 0x2769f00
    void Initialize(const GameCore::Game::Techs * pkGameTechs, bool bInitailizeChildObjects);
    // XP2 declaration 0x2769f10
    // DWARF: static void Fill(const GameCore::Game::Techs * pkGameTechs, GameCore::Cache::Game::Techs::Values & kValues, bool bUpdateChildObjects);
    static void Fill(const GameCore::Game::Techs * pkGameTechs, xp2::Type<"GameCore::Cache::Game::Techs::Values"> & kValues, bool bUpdateChildObjects);
    // XP2 declaration 0x2769fe0
    void Uninitialize();
    // XP2 declaration 0x2769ff0
    void Update(const GameCore::Game::Techs * pkGameTechs, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x276a020
    // DWARF: static void Check(const GameCore::Game::Techs * pkGameTechs, const GameCore::Cache::Game::Techs::Values & kValues);
    static void Check(const GameCore::Game::Techs * pkGameTechs, const xp2::Type<"GameCore::Cache::Game::Techs::Values"> & kValues);
    // XP2 declaration 0x276a070
    bool HasTech(GameCore::TechTypes eTech) const;
protected:
    // XP2 declaration 0x276a080
    // DWARF: const GameCore::Cache::Game::Techs::TechNode * GetTechNode(GameCore::TechTypes eTech) const;
    const xp2::Type<"GameCore::Cache::Game::Techs::TechNode"> * GetTechNode(GameCore::TechTypes eTech) const;
public:
    // XP2 declaration 0x276a0c0
    // DWARF: const GameCore::Cache::Game::Techs::TechNodeList & GetActiveTechNodes() const;
    const xp2::Type<"GameCore::Cache::Game::Techs::TechNodeList"> & GetActiveTechNodes() const;
    // XP2 declaration 0x276a0d0
    unsigned int GetNumTechs() const;
    // XP2 declaration 0x276a0e0
    int GetTechCost(GameCore::TechTypes eTech) const;
    // XP2 declaration 0x276a100
    const GameCore::Cache::Game::TechList & GetTechPrerequisites(GameCore::TechTypes eTech) const;
    // XP2 declaration 0x276a120
    const GameCore::Cache::Game::TechList & GetActiveTechs() const;
private:
    xp2::Type<"GameCore::Cache::Game::Techs::Values"> m_kValues;  // 0x0
};

class Techs::Values {
public:
    // XP2 declaration 0x2769ef0
    bool operator==(const Techs::Values & rhs) const;
    // XP2 declaration 0x276a130
    Values();
    // XP2 declaration 0x276a140
    ~Values();
private:
    xp2::Type<"GameCore::Cache::Game::Techs::TechNodeList"> m_vActiveTechNodes;  // 0x0
};

} // namespace xp2::GameCore::Cache::Game
