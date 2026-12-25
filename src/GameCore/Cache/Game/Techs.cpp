#include "EASTL/vector.h"
#include "GameCore/Cache/Game/Techs.hpp"
#include "GameCore/Game/TechNode.hpp"
#include "GameCore/Game/Techs.hpp"

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x2769ed0
Techs::Techs() = default;

// Linux XP2 RVA 0x2769ee0
Techs::~Techs() = default;

// Linux XP2 RVA 0x2769f00
void Techs::Initialize(const GameCore::Game::Techs* pkGame, bool) { Fill(pkGame, m_kValues, false); }

// Linux XP2 RVA 0x2769f10
void Techs::Fill(const GameCore::Game::Techs* pkGame, Values& kValues, bool) {
    if (!pkGame) return;
    kValues.m_vActiveTechNodes.resize(pkGame->GetNumTechs());
    auto* pkNode = kValues.m_vActiveTechNodes.data();
    for (const auto eType : *pkGame) {
        if (const auto* pkSource = pkGame->GetTechNode(eType)) {
            pkNode->m_eType = pkSource->GetType();
            pkNode->m_xCost = pkSource->GetCost();
            pkNode->m_vPrereqs = pkSource->GetPrereqs();
            ++pkNode;
        }
    }
}

// Linux XP2 RVA 0x2769ef0
bool Techs::Values::operator==(const Values& rhs) const { return m_vActiveTechNodes == rhs.m_vActiveTechNodes; }

// Linux XP2 RVA 0x2769fe0
void Techs::Uninitialize() {}

// Linux XP2 RVA 0x2769ff0
void Techs::Update(const GameCore::Game::Techs* pkGame, bool, bool bSyncCheck) {
    if (bSyncCheck) Check(pkGame, m_kValues);
    Fill(pkGame, m_kValues, false);
}

// Linux XP2 RVA 0x276a020
void Techs::Check(const GameCore::Game::Techs* pkGame, const Values&) {
    Values kValues;
    Fill(pkGame, kValues, false);
}

} // namespace GameCore::Cache::Game
