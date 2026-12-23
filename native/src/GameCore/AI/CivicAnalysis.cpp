#include "FixedPointT.inl"
#include "Types/VectorLifetime.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/AI/CivicAnalysis.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Instance.hpp"

// Linux XP2 RVA 0x2037920
bool GameCore::AI::CivicAnalysis::IsOwned() const {
    return m_isOwned;
}

// Linux XP2 RVA 0x2037930
int GameCore::AI::CivicAnalysis::TurnsNeeded() const {
    return m_turnsToUnlock;
}

// Linux XP2 RVA 0x203b700
bool GameCore::AI::CivicAnalysis::HasBoost() const {
    return m_hasBoost;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x202a7e0
CivicAnalysis::CivicAnalysis()
    : m_player(nullptr), m_civic{-1}, m_isOwned(false),
    m_isFavored(false), m_hasBoost(false), m_isRepeatable(false), m_soloValue(0), m_fullValue(0),
    m_turnsToUnlock(-1), m_nextCivicNeeded{-1} {}

// Linux XP2 RVA 0x2037950
GameCore::CivicTypes CivicAnalysis::NextCivicNeeded() const { return m_nextCivicNeeded; }

// Linux XP2 RVA 0x2037960
GameCore::CivicTypes CivicAnalysis::GoalCivic() const { return m_civic; }

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x202a850
CivicAnalysis::~CivicAnalysis() = default;

} // namespace GameCore::AI
