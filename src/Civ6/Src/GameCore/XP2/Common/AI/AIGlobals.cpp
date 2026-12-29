#include "Reconstruction/inc/GameCore/AI/Control/Functions.hpp"
#include "CivTech/Libs/Platform/Common/Platform_Time.h"
#include "au/GameCore/AI/Control/Functions.cpp.h"

namespace GameCore::AI::Control {

static Platform::SimpleTimer g_TurnTimer;
static uint64 g_totalAITurnTime;
static unsigned int g_numAITurns;

// Linux XP2 RVA 0x1fc94a0
void SetStartTurnTime() {
    g_TurnTimer.Reset();
}

// Linux XP2 RVA 0x1fc94b0
void TurnComplete() {
    g_totalAITurnTime += static_cast<uint64>(g_TurnTimer.Mark() * 1000.0);
    ++g_numAITurns;
}

// Linux XP2 RVA 0x1fc9510
uint64 GetAccumulatedTurnTime() {
    return g_totalAITurnTime;
}

// Linux XP2 RVA 0x1fc9520
void ResetAccumulatedTurnTime() {
    g_totalAITurnTime = 0;
}

} // namespace GameCore::AI::Control
