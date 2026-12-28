#pragma once
#include "GameCore/Map/Territory/Builder.hpp"
#include "GameCore/Map/Territory/Builder.inl"
#include "GameCore/Map/IInstance.inl"
#include "GameCore/Map/Landmass/Container.inl"
#include "GameCore/Map/Territory/Container.hpp"
#include "HEXVecConstructors.inl"
#include "RecycledIDContainer.inl"
#include "GameCore/Map/Plot/LandmassAccess.inl"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/HexPlot.inl"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/FeatureLayout.hpp"
#include "GameCore/Map/Hexspace/Functions.inl"
#include "GameCore/Map/Landmass/Instance.inl"
#include "GameCore/Map/Territory/Instance.inl"
#include "GameCore/Map/Territory/OceanSplitter.inl"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Message/Signal.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Pathfinder/InitializationParameters.hpp"
#include "GameCore/Pathfinder/Instance.hpp"
#include "GameCore/Pathfinder/WorkingNode.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/PlotCoordXY.inl"
#include "GameCore/TPlotCoord2.inl"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "EASTL/sort.h"
#include "fastdelegate/MakeDelegate.inl"
#include "Hex/DynamicHexGrid.inl"
#include "Hex/HexGridData.inl"
#include "Hex/SquareGridIndex.inl"
#include "Hex/SquareGridPolicyX_OptionalWrapX.inl"
#include "Platform/DebugPrint.inl"
#include "Platform/HeapAllocator.inl"
#include "Platform/Memory.hpp"
#include "Platform/SimpleTimer.hpp"
#include "Types/LinearAlloc/DefaultInline.hpp"
#include "Types/LinearAlloc/DefaultInline.inl"
#include "Types/Vector.inl"
inline void GameCore::Map::Territory::Builder::Reset() {
}
namespace GameCore::Map::Territory {
inline Builder::Builder(GameCore::Map::IInstance * owner)
    : IInstance(owner), m_pkTerritoryFinder(nullptr) {}
}
namespace GameCore::Map::Territory {
inline Builder::~Builder() {
    delete m_pkTerritoryFinder;
}
}
namespace GameCore::Map::Territory {
inline void Builder::Recalculate() {
    Container::Edit(EditParent()).Reset();
    Calculate();
}
}
namespace GameCore::Map {
inline const GameCore::Map::Territory::Builder & Territory::Builder::Get() {
    return *static_cast<const Territory::Builder*>(Map::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Map {
inline const GameCore::Map::Territory::Builder & Territory::Builder::Get(const GameCore::Map::IInstance * pkParent) {
    return *static_cast<const Territory::Builder*>(pkParent->GetComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Map {
inline const GameCore::Map::Territory::Builder & Territory::Builder::Get(const GameCore::Map::IInstance & kParent) {
    return *static_cast<const Territory::Builder*>(kParent.GetComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Map {
inline GameCore::Map::Territory::Builder & Territory::Builder::Edit() {
    return *static_cast<Territory::Builder*>(Map::EditInstance().EditComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Map {
inline GameCore::Map::Territory::Builder & Territory::Builder::Edit(GameCore::Map::IInstance * pkParent) {
    return *static_cast<Territory::Builder*>(pkParent->EditComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Map {
inline GameCore::Map::Territory::Builder & Territory::Builder::Edit(GameCore::Map::IInstance & kParent) {
    return *static_cast<Territory::Builder*>(kParent.EditComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Map {
inline const GameCore::Map::Instance & Territory::Builder::GetParent() const {
    return *static_cast<Map::Instance*>(m_pkParent);
}
}
