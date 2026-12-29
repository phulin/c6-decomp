#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_PlotYields.h"

#include <cassert>

int main() {
    using namespace GameCore;

    assert(Context::Globals::GetGame() == nullptr);
    assert(!Game::Instance::IsInstanced());
    assert(Context::Globals::IsShuttingDown());

    Pathfinder::ResultNode node;
    auto location = node.GetLocation();
    assert(location.x == -1 && location.y == -1);
    node.m_iX = -32768;
    node.m_iY = 32767;
    const auto extreme = node.GetLocation();
    assert(extreme.x == -32768 && extreme.y == 32767);
    node.m_iFlags = 3;
    node.m_iData2 = 7;
    node.Clear();
    assert(node.m_iData2 == 0 && node.m_iFlags == 0);
    const auto cleared = node.GetLocation();
    assert(cleared.x == -1 && cleared.y == -1);

    const GameEffects::PlotYieldData empty(nullptr, nullptr, ImprovementTypes(-1));
    const auto missing = empty.GetPlotLocation();
    assert(missing.x == PlotCoord::INVALID_COORD && missing.y == PlotCoord::INVALID_COORD);
}
