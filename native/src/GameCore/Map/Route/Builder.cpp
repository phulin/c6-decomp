#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"

namespace GameCore::Map::Route {

// Linux XP2 RVA 0x2bcd8d0
void Builder::SetRoutePillaged(int iX, int iY, bool bPillaged) {
    SetRoutePillaged(Context::Globals::EditMap()->EditPlot(iX, iY), bPillaged);
}

} // namespace GameCore::Map::Route
