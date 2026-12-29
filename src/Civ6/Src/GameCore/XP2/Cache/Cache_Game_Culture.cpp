#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/Culture.auto.inl"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "EASTL/vector.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/CivicNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/GreatWork.auto.inl"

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

// Linux XP2 RVA 0x27465d0
uint Culture::GetNumCivics() const {
    return GameCore::Game::Culture::Get().GetNumCivics();
}

// Linux XP2 RVA 0x2746510
void Culture::Uninitialize() {}

// Linux XP2 RVA 0x2746550
void Culture::Check(const GameCore::Game::Culture* pkGame, const Values&) {
    Values kValues;
    Fill(pkGame, kValues, C6_CACHE_FULL);
}

} // namespace GameCore::Cache::Game
