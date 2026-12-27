#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/AI/SettleScoreInformation.hpp"
#include "GameCore/Cache/AI/GrandStrategic.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "au/GameCore/Cache/AI/GrandStrategicUpdate.cpp.h"

namespace GameCore::Cache::AI {

// Linux XP2 RVA 0x2706430
void GrandStrategic::Initialize(const GameCore::AI::GrandStrategic* pkSource, bool) { Update(pkSource, false); }

// Linux XP2 RVA 0x2706440
void GrandStrategic::Update(const GameCore::AI::GrandStrategic* pkAI, bool) {
    if (m_pkParent->WasEverAlive()) Fill(pkAI, m_kValues);
}

// Linux XP2 RVA 0x2706480
void GrandStrategic::Initialize(const GameCore::AI::CultureAi* pkSource, bool) { Update(pkSource, false); }

// Linux XP2 RVA 0x2706490
void GrandStrategic::Update(const GameCore::AI::CultureAi* pkAI, bool) {
    if (m_pkParent->WasEverAlive()) Fill(pkAI, m_kValues);
}

// Linux XP2 RVA 0x27064d0
void GrandStrategic::Initialize(const GameCore::AI::Research* pkSource, bool) { Update(pkSource, false); }

// Linux XP2 RVA 0x27064e0
void GrandStrategic::Update(const GameCore::AI::Research* pkAI, bool) {
    if (m_pkParent->WasEverAlive()) Fill(pkAI, m_kValues);
}

// Linux XP2 RVA 0x2706530
void GrandStrategic::Fill(const GameCore::AI::GrandStrategic* pkAI, Values& kValues) {
    pkAI->GetBestSettleLocations(15, 0, kValues.m_kVariants.BestSettlingSpots, kValues.m_kVariants.BestSettlingScores);
}

// Linux XP2 RVA 0x2706570
void GrandStrategic::Fill(const GameCore::AI::CultureAi* pkAI, Values& kValues) {
    pkAI->GetBestCivicsToResearch(2, 0, kValues.m_kVariants.BestCivicsToResearch, kValues.m_kVariants.BestCivicsScores);
}

// Linux XP2 RVA 0x27065b0
void GrandStrategic::Fill(const GameCore::AI::Research* pkAI, Values& kValues) {
    pkAI->GetBestTechsToResearch(2, 0, kValues.m_kVariants.BestTechsToResearch, kValues.m_kVariants.BestTechScores);
}

} // namespace GameCore::Cache::AI
