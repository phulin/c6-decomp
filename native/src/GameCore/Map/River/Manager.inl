#pragma once

#include "GameCore/Map/River/Manager.hpp"

namespace GameCore::Map {

// Linux XP2 RVA 0x21d6940
inline const GameCore::Map::River::RiverDataModel & River::Manager::GetRiverModel() const {
    return m_kValues;
}

// Linux XP2 RVA 0x2d626c0
inline GameCore::Map::River::RiverDataModel & River::Manager::EditRiverModel() {
    return m_kValues;
}

// Linux XP2 RVA 0x2d72880
inline const GameCore::Map::River::RiverIDVector & River::Manager::GetRiverIDs(int iPlotIndex) const {
    return GetRiverModel().GameCore::Map::River::RiverDataModel::GetRiverIDs(iPlotIndex);
}

} // namespace GameCore::Map
