#pragma once
#include "GameCore/Map/River/RiverDataModel.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Map/Player/Visibility/PlayerTypeCount.hpp"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "FixedPointT.inl"
#include "AutoVariableString.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/NamedRiver.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/SparsePlotData.inl"
#include "FAutoArchive.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/River/Instance.inl"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
namespace GameCore::Map::River {
inline bool RiverDataModel::IsRiverInGame(NamedRiverTypes eRiver) const {
    for (auto* river : m_aRivers)
        if (river->GetType() == eRiver) return true;
    return false;
}
}
namespace GameCore::Map::River {
inline void RiverDataModel::ClearRivers() {
    auto river = m_aRivers.begin();
    while (river != m_aRivers.end()) {
        delete *river;
        ++river;
    }
    m_aRivers.clear();
}
}
namespace GameCore::Map::River {
inline Instance * RiverDataModel::EditRiverByIndex(uint uiIndex) {
    return uiIndex < m_aRivers.size() ? m_aRivers[uiIndex] : nullptr;
}
}
namespace GameCore::Map::River {
inline const Instance * RiverDataModel::GetRiverByID(RiverID riverID) const {
    for (auto* river : m_aRivers)
        if (river->GetID() == riverID) return river;
    return nullptr;
}
}
