#include "GameCore/PlotCoord.hpp"
#include "GameCore/City/Placement.hpp"

namespace GameCore::City {

// Linux XP2 RVA 0x2a5c7a0
GameCore::City::Placement::PLACEMENT_RESULT Placement::Set(GameCore::City::Instance * pkInstance, const GameCore::PlotCoord & kWhere, bool bCopyingCity) {
    return Set(pkInstance, kWhere.x, kWhere.y, bCopyingCity);
}

// Linux XP2 RVA 0x28607a0
GameCore::City::Placement::PLACEMENT_RESULT Placement::Set(GameCore::District::Instance * pkInstance, const GameCore::PlotCoord & kWhere) {
    return Set(pkInstance, kWhere.x, kWhere.y);
}

// Linux XP2 RVA 0x21269c0
GameCore::City::Placement::PLACEMENT_RESULT Placement::IsValidFoundLocation(GameCore::PlayerTypes ePlayer, const GameCore::PlotCoord & kWhere) {
    return IsValidFoundLocation(ePlayer, kWhere.x, kWhere.y);
}

} // namespace GameCore::City
