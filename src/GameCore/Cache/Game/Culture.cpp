#include "EASTL/vector.h"
#include "GameCore/Cache/Game/Culture.hpp"
#include "GameCore/Game/CivicNode.hpp"
#include "GameCore/Game/Culture.hpp"

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x2746400
Culture::Culture() = default;

// Linux XP2 RVA 0x2746410
Culture::~Culture() = default;

// Linux XP2 RVA 0x2746430
void Culture::Initialize(const GameCore::Game::Culture* pkGame, bool) { Fill(pkGame, m_kValues, false); }

// Linux XP2 RVA 0x2746440
void Culture::Fill(const GameCore::Game::Culture* pkGame, Values& kValues, bool) {
    if (!pkGame) return;
    kValues.m_vActiveCivicNodes.resize(pkGame->GetNumCivics());
    auto* pkNode = kValues.m_vActiveCivicNodes.data();
    for (const auto eType : *pkGame) {
        if (const auto* pkSource = pkGame->GetCivicNode(eType)) {
            pkNode->m_eType = pkSource->GetType();
            pkNode->m_xCost = pkSource->GetCost();
            pkNode->m_vPrereqs = pkSource->GetPrereqs();
            ++pkNode;
        }
    }
}

// Linux XP2 RVA 0x2746420
bool Culture::Values::operator==(const Values& rhs) const { return m_vActiveCivicNodes == rhs.m_vActiveCivicNodes; }

// Linux XP2 RVA 0x2746510
void Culture::Uninitialize() {}

// Linux XP2 RVA 0x2746520
void Culture::Update(const GameCore::Game::Culture* pkGame, bool, bool bSyncCheck) {
    if (bSyncCheck) Check(pkGame, m_kValues);
    Fill(pkGame, m_kValues, false);
}

// Linux XP2 RVA 0x2746550
void Culture::Check(const GameCore::Game::Culture* pkGame, const Values&) {
    Values kValues;
    Fill(pkGame, kValues, false);
}

} // namespace GameCore::Cache::Game
