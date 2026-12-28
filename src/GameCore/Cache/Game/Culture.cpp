#include "auto/GameCore/Game/Culture.inl"
#include "GameCore/Game/Functions.hpp"
#include "EASTL/vector.h"
#include "GameCore/Cache/Game/Culture.hpp"
#include "GameCore/Game/CivicNode.hpp"
#include "GameCore/Game/Culture.hpp"
#include "au/GameCore/Cache/Game/Culture.cpp.h"

namespace GameCore::Cache::Game {



// Linux XP2 RVA 0x2746430
void Culture::Initialize(const GameCore::Game::Culture* pkGame, bool) { Fill(pkGame, m_kValues, C6_CACHE_FULL); }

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



// Linux XP2 RVA 0x2746520
void Culture::Update(const GameCore::Game::Culture* pkGame, bool, bool bSyncCheck) {
    if (bSyncCheck) Check(pkGame, m_kValues);
    Fill(pkGame, m_kValues, C6_CACHE_FULL);
}



} // namespace GameCore::Cache::Game

namespace GameCore::Cache::Game {
Culture::Culture() = default;
}

namespace GameCore::Cache::Game {
Culture::~Culture() = default;
}

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x27465f0
int Culture::GetCivicCost(GameCore::CivicTypes eCivic) const {
    return GameCore::Game::Culture::Get().GetCivicCost(eCivic, true);
}

// Linux XP2 RVA 0x27465b0
bool Culture::HasCivic(GameCore::CivicTypes eCivic) const {
    return GameCore::Game::Culture::Get().HasCivic(eCivic);
}

} // namespace GameCore::Cache::Game

namespace GameCore::Cache::Game {

} // namespace GameCore::Cache::Game

namespace GameCore::Cache::Game {

} // namespace GameCore::Cache::Game

namespace GameCore::Cache::Game {

// Linux XP2 RVA 0x27465d0
uint Culture::GetNumCivics() const {
    return GameCore::Game::Culture::Get().GetNumCivics();
}

} // namespace GameCore::Cache::Game
