#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/Cache/AI/Diplomatic.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameCore/Cache/AI/DiplomaticUpdate.cpp.h"

namespace GameCore::Cache::AI {

// Linux XP2 RVA 0x2706060
void Diplomatic::Initialize(const GameCore::AI::Diplomatic* pkSource, bool) { Update(pkSource, false); }

// Linux XP2 RVA 0x2706070
void Diplomatic::Update(const GameCore::AI::Diplomatic* pkDiplomaticAI, bool) {
    if (m_pkParent->WasEverAlive()) Fill(pkDiplomaticAI, m_kValues);
}

// Linux XP2 RVA 0x27060c0
void Diplomatic::Fill(const GameCore::AI::Diplomatic* pkDiplomaticAI, Values& kValues) {
    if (!pkDiplomaticAI->GetPlayer() || !pkDiplomaticAI->GetPlayer()->IsInitialized()) return;
    auto& kVariants = kValues.m_kVariants;
    for (int i = 0; i < 64; ++i) {
        const auto ePlayer = static_cast<PlayerTypes>(i);
        kVariants.m_iDiplomaticScore[i] = pkDiplomaticAI->GetDiplomaticScore(ePlayer);
        kVariants.m_iDiplomaticStateIndex[i] = pkDiplomaticAI->GetDiplomaticStateIndex(ePlayer);
        kVariants.m_iKnownThreat[i] = pkDiplomaticAI->GetOpponentThreatRatingOfMe(ePlayer);
        kVariants.m_iKnownTrust[i] = pkDiplomaticAI->GetOpponentTrustRatingOfMe(ePlayer);
    }
}

} // namespace GameCore::Cache::AI
