#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "CivTech/Libs/Platform/Common/Platform_Time.h"
#include <cassert>

namespace Platform { extern timestamp_t counter; }

int main() {
    using namespace GameCore::AI::Control;
    using Platform::counter;
    Platform::SimpleTimer timer;
    counter = 256;
    assert(timer.Peek() == 0.25);
    counter = 512;
    assert(timer.Mark() == 0.5);
    assert(timer.Peek() == 0.0);

    SetStartTurnTime();
    counter += 257;
    TurnComplete();
    assert(GetAccumulatedTurnTime() == 250);
    counter += 257;
    TurnComplete();
    assert(GetAccumulatedTurnTime() == 500);
    counter += 512;
    ResetAccumulatedTurnTime();
    assert(GetAccumulatedTurnTime() == 0);
    TurnComplete();
    assert(GetAccumulatedTurnTime() == 500);
}
