#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Improvements.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Improvements_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.h"
#include "au/GameCore/Cache/Player/Improvements.cpp.h"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27dc9d0
Improvements::Improvements(GameCore::Cache::Player::Instance * pkPlayer)
    : m_pkPlayer(pkPlayer) {}

// Linux XP2 RVA 0x27dca60
void Improvements::Update(const GameCore::Cache::PlayerImprovements::EventStream::Entry & kEventData) {
    m_kValues = kEventData.m_kValues;
}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27dca70
void Improvements::GetImprovementPlots(GameCore::Cache::Player::Improvements::ImprovementLocationArray & kImprovements) const {
    const auto& plots = m_kValues.m_aiImprovements;
    for (unsigned int i = 0; i < plots.size(); ++i)
        kImprovements.push_back(plots[i]);
}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {
Improvements::~Improvements() = default;
}

void GameCore::Cache::Player::Improvements::Uninitialize() {
}
