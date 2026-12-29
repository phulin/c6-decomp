#pragma once

#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"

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

// Linux XP2 RVA 0x2dea1a0
inline bool River::Manager::HasWonderOnFloodplain(
    GameCore::BuildingTypes eBuilding, GameCore::NamedRiverTypes eRiver,
    bool, GameCore::PlayerTypes eFilterByPlayer, GameCore::PlayerTypes & eOwningPlayer) const {
    return GetRiverModel().River::RiverDataModel::HasWonderOnFloodplain(
        eBuilding, eRiver, false, eFilterByPlayer, eOwningPlayer);
}

} // namespace GameCore::Map
