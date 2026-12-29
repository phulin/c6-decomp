#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.parts/Signals.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorOr.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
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
