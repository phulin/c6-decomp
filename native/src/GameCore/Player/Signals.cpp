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

} // namespace GameCore::Player
