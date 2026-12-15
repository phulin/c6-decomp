#include "GameCore/Player/Signals/Collectors.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b4d1d0
Signals::~Signals() = default;

// Linux XP2 RVA 0x2026f80
Signals::CollectorOne::CollectorOne() : m_result(false) {}

// Linux XP2 RVA 0x2026f90
const Signals::CollectorOne::CollectorResult& Signals::CollectorOne::Result() { return m_result; }

// Linux XP2 RVA 0x2027000
bool Signals::CollectorOne::operator()(Status res) {
    m_result |= res != Status::NOT_PROCESSED;
    return res != Status::PROCESSED_STOP;
}

} // namespace GameCore::Player
