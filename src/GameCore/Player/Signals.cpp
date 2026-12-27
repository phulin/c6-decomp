#include "GameCore/Player/Signals.inl"
#include "GameCore/Message/CollectorOr.inl"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "au/GameCore/Player/Signals.cpp.h"

namespace GameCore::Player {

template Signals::CollectorFirstValid<PlotCoord>::CollectorFirstValid();
template Signals::CollectorVector<::Types::Vector<unsigned, ::Types::LinearAlloc::Default<1, 0>>>::CollectorVector();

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

template GameCore::Message::CollectorOr<bool>::CollectorOr();
