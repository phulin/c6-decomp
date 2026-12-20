#include "GameCore/Player/Signals.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2026f80
Signals::CollectorOne::CollectorOne()
    : m_result(false) {}

// Linux XP2 RVA 0x2026f90
auto Signals::CollectorOne::Result() -> const CollectorResult& { return m_result; }

// Linux XP2 RVA 0x2027000
bool Signals::CollectorOne::operator()(AI::OffTurnProcessingStatus res) {
    m_result |= res != AI::OffTurnProcessingStatus::NOT_PROCESSED;
    return res != AI::OffTurnProcessingStatus::PROCESSED_STOP;
}

} // namespace GameCore::Player
