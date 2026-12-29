#include "Civ6/Src/GameCore/Core/Common/MapGen/Area_Container.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

namespace Serialization {

static const int CurrentVersion = 1;

// Linux XP2 RVA 0x2cec530
OStream& operator<<(OStream& stream, const GameCore::Map::Area::Container& value) {
    stream << CurrentVersion;
    stream << value.m_kAreas;
    return stream;
}

// Linux XP2 RVA 0x2cec560
IStream& operator>>(IStream& stream, GameCore::Map::Area::Container& value) {
    int version;
    stream >> version;
    stream >> value.m_kAreas;
    return stream;
}

} // namespace Serialization

#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/algorithm"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityContainer.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_PlotYields.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

namespace GameCore::Map {

// Linux XP2 RVA 0x2cec590
Area::Container::Container(GameCore::Map::Instance * pkParent) : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x2cec7d0
const GameCore::Map::Area::Instance * Area::Container::Get(int iID) const {
    return m_kAreas.Find(iID);
}

// Linux XP2 RVA 0x2cec830
const GameCore::Map::Area::Instance * Area::Container::First(int * pIterIdx, bool bRev) const {
    return bRev ? m_kAreas.EndIndex(pIterIdx) : m_kAreas.BeginIndex(pIterIdx);
}

// Linux XP2 RVA 0x2cec870
const GameCore::Map::Area::Instance * Area::Container::Next(int * pIterIdx, bool bRev) const {
    return bRev ? m_kAreas.PrevIndex(pIterIdx) : m_kAreas.NextIndex(pIterIdx);
}

} // namespace GameCore::Map

namespace GameCore::Map::Area {

// Linux XP2 RVA 0x2cec7f0
GameCore::Map::Area::Instance * Container::Add() {
    Instance* entry = nullptr;
    const auto id = m_kAreas.Add(&entry);
    entry->SetID(id);
    return entry;
}

// Linux XP2 RVA 0x2cec5c0
int Container::GetLandCount() const {
    int count = 0;
    for (auto it = m_kAreas.Begin(); it != m_kAreas.End(); ++it)
        if (!(*it).IsWater()) ++count;
    return count;
}

// Linux XP2 RVA 0x2cec700
int Container::GetCountOfSize(int iPlotCount, bool bMustBeLand) const {
    int count = 0;
    for (auto area : m_kAreas)
        if (area.GetPlotCount() >= iPlotCount && (!bMustBeLand || !area.IsWater())) ++count;
    return count;
}

// Linux XP2 RVA 0x2cec8b0
const GameCore::Map::Area::Instance * Container::FindBiggestArea(bool bWater) const {
    const Instance* largest = nullptr;
    int size = 0;
    for (auto it = m_kAreas.Begin(); it != m_kAreas.End(); ++it) {
        const Instance* area = &*it;
        if (area->IsWater() != bWater) continue;
        const int plots = area->GetPlotCount();
        largest = plots > size ? area : largest;
        size = plots >= size ? plots : size;
    }
    return largest;
}

// Linux XP2 RVA 0x2cec970
int Container::GetSizeNthSmallest(int n, bool bMustBeLand) {
    if (n > static_cast<int>(m_kAreas.Size())) return -1;

    eastl::vector<int> aSizes;
    aSizes.reserve(m_kAreas.Size());
    for (auto& kArea : m_kAreas) {
        if (bMustBeLand && kArea.IsWater()) continue;
        aSizes.push_back(kArea.GetPlotCount());
    }
    if (n > static_cast<int>(aSizes.size())) return -1;

    ASL::StdLib::Sort::sort(aSizes.begin(), aSizes.end(),
        // Linux XP2 RVA 0x2cecfe0
        [](int a, int b) { return a > b; });
    return aSizes[n - 1];
}

// Linux XP2 RVA 0x2cecaf0
void Container::Clear() {
    m_kAreas.Clear();
}

Container::~Container() = default;
}

// Linux XP2 RVA 0x2cec5a0
void GameCore::Map::Area::Container::Initialize() {
}

namespace GameCore::Map::Area {

// Linux XP2 RVA 0x2cec660
int Container::GetImprovementCount(GameCore::ImprovementTypes eImprovement) const {
    int count = 0;
    for (auto it = m_kAreas.Begin(); it != m_kAreas.End(); ++it)
        count += it->GetImprovementCount(eImprovement);
    return count;
}

} // namespace GameCore::Map::Area

namespace GameCore::Map {

// Linux XP2 RVA 0x2cec820
void Area::Container::Remove(int iID) {
    m_kAreas.Remove(iID);
}

} // namespace GameCore::Map

namespace GameCore::Map {

GameCore::Map::Area::Instance * Area::Container::Get(int iID) {
    return m_kAreas.Find(iID);
}

GameCore::Map::Area::Instance * Area::Container::First(int * pIterIdx, bool bRev) {
    return bRev ? m_kAreas.EndIndex(pIterIdx) : m_kAreas.BeginIndex(pIterIdx);
}

GameCore::Map::Area::Instance * Area::Container::Next(int * pIterIdx, bool bRev) {
    return bRev ? m_kAreas.PrevIndex(pIterIdx) : m_kAreas.NextIndex(pIterIdx);
}

} // namespace GameCore::Map
