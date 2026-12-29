#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include <cassert>

int main() {
    using namespace GameCore;
    using namespace GameCore::Player;
    Processor::UnitCounts counts;
    assert(counts.m_uiTotalUnits == 0 && counts.m_uiCanMoveCount == 0);
    assert(counts.m_uiAutomatedMoveCount == 0 && counts.m_uiNeedsAttentionCount == 0);
    Processor::Initialize(nullptr);
    assert(!Processor::IsHumanFirstActivated());
    assert(Processor::GetActivePlayerCount() == 0);
    assert(Processor::GetPlayerProcessingAutomation() == PlayerTypes::NO_PLAYER);
    assert(!Manager::HasInstance());
}
