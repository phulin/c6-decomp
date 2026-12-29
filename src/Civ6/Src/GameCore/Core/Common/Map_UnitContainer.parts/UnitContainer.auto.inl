#pragma once
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
namespace GameCore::Map {
inline UnitContainer::UnitContainer(const GameCore::Map::UnitContainer & rhs)
    : m_uiWidth(0), m_uiHeight(0), m_kAllocator(::Platform::StaticHeapAllocator<51, 0>()) {
    *this = rhs;
}
}
namespace GameCore::Map {
inline GameCore::Map::SparseComponentIDGrid * UnitContainer::FindLayer(uint layer) {
    auto entry = m_aLayers.begin();
    while (entry != m_aLayers.end()) {
        if (entry->m_uiID == layer) return entry->m_pkGrid;
        ++entry;
    }
    return nullptr;
}
}
namespace GameCore::Map {
inline AutoVariableString UnitContainer::toString() const {
    AutoVariableString text;
    return text;
}
}
namespace GameCore::Map {
inline int UnitContainer::GetUnitCount(const GameCore::PlotCoord & p) const { return GetUnitCount(p.x, p.y); }
}
namespace GameCore::Map {
inline int UnitContainer::GetUnitCount(const GameCore::PlotCoord & p, uint layer) const {
    return GetUnitCount(p.x, p.y, layer);
}
}
namespace GameCore::Map {
inline int UnitContainer::GetUnitCountByIndex(const GameCore::PlotCoord & p, int index) const {
    return GetUnitCountByIndex(p.x, p.y, index);
}
}
namespace GameCore::Map {
inline void UnitContainer::AddUnit(const GameCore::Player::ComponentID & id, const GameCore::PlotCoord & p, uint layer) {
    AddUnit(id, p.x, p.y, layer);
}
}
namespace GameCore::Map {
inline uint UnitContainer::RemoveUnit(const GameCore::Player::ComponentID & id, const GameCore::PlotCoord & p, uint layer) {
    return RemoveUnit(id, p.x, p.y, layer);
}
}
