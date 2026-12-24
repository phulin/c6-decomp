#include "GameCore/AI/EspionageAnalyzer.hpp"
#include "GameCore/AI/EspionageCityAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20b0140
EspionageAnalyzer::EspionageAnalyzer() {
    m_analyzers = nullptr;
    m_playerId = PlayerTypes{-1};
    m_isUpdated = false;
}

} // namespace GameCore::AI
