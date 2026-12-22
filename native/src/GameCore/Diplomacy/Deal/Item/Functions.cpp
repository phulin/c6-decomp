#include "GameCore/Diplomacy/Deal/Item/Functions.hpp"

namespace GameCore::Diplomacy::Deal::Item {

// Linux XP2 RVA 0x2c6da40
bool IsActionTypeAlliance(ActionTypes action) {
    switch (action) {
    case ActionTypes::ALLIANCE:
    case ActionTypes::ALLIANCE_CULTURAL:
    case ActionTypes::ALLIANCE_ECONOMIC:
    case ActionTypes::ALLIANCE_MILITARY:
    case ActionTypes::ALLIANCE_RESEARCH:
    case ActionTypes::ALLIANCE_RELIGIOUS:
        return true;
    default:
        return false;
    }
}

} // namespace GameCore::Diplomacy::Deal::Item
