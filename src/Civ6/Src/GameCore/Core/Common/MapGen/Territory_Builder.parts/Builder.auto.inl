#pragma once
#include "Civ6/Src/GameCore/Core/Common/MapGen/Territory_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Territory_Builder.parts/Builder.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Landmass_Container.parts/Container.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Territory_Container.h"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVecConstructors.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Reconstruction/src/GameCore/Map/HexPlot.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_FeaturePlots.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Hexspace_Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Territory.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Territory_Builder.parts/OceanSplitter.inl"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/TPlotCoord2.inl"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "EASTL/sort.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "CivTech/Libs/Math/Common/Math_HexGrid.parts/DynamicHexGrid.inl"
#include "CivTech/Libs/Math/Common/Math_HexGrid.parts/HexGridData.inl"
#include "CivTech/Libs/Math/Common/Math_HexGrid.parts/SquareGridIndex.inl"
#include "CivTech/Libs/Math/Common/Math_HexGrid.parts/SquareGridPolicyX_OptionalWrapX.inl"
#include "CivTech/Libs/Platform/Common/Platform_dprintf.parts/DebugPrint.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/HeapAllocator.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Platform/Common/Platform_Time.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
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
