#pragma once
#include "Civ6/Src/GameCore/Interfaces/GameCore_DealTypes.h"
namespace GameCore::Diplomacy::Deal::Item {
inline bool IsActionTypeAlliance(ActionTypes action) {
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
}
