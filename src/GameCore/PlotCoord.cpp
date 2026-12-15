#include "GameCore/PlotCoord.hpp"

namespace GameCore {

// Linux XP2 RVA 0x1fe5510
void PlotCoord::SetInvalid() { *this = Default(); }

// Linux XP2 RVA 0x1fe2340
bool PlotCoord::IsValid() const { return x > Default().x && y > Default().y; }

} // namespace GameCore
