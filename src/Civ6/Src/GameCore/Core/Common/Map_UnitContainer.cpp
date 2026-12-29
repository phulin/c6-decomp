#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Default.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/SparseComponentIDGrid.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/SparseComponentIDGridEntry.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"

namespace Serialization {

static const int UnitContainer_CurrentVersion = 1;

// Linux XP2 RVA 0x2a4dab0
OStream& operator<<(OStream& stream, const GameCore::Map::UnitContainer& value) {
    stream << UnitContainer_CurrentVersion;
    stream << value.m_uiWidth;
    stream << value.m_uiHeight;
    stream << value.m_aLayers.size();
    for (auto it = value.m_aLayers.begin(); it != value.m_aLayers.end(); ++it) {
        stream << it->GetID();
        it->GetGrid()->Write(stream);
    }
    return stream;
}

// Linux XP2 RVA 0x2a4dc50
IStream& operator>>(IStream& stream, GameCore::Map::UnitContainer& value) {
    int version;
    stream >> version;
    stream >> value.m_uiWidth;
    stream >> value.m_uiHeight;
    unsigned count;
    stream >> count;
    while (count--) {
        unsigned id;
        stream >> id;
        auto* grid = value.AddLayer(id);
        grid->Clear();
        grid->Read(stream);
    }
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include <cstring>

namespace GameCore::Map {
static const int SparseComponentIDGrid_CurrentVersion = 1;
}

namespace GameCore::Map {

// Linux XP2 RVA 0x2a4ddc0
void SparseComponentIDGrid::Clear() {
    auto remaining = m_uiWidth * m_uiHeight;
    if (remaining != 0) {
        auto** entry = m_paEntries;
        do {
            auto* cell = *entry;
            if (cell) {
                m_pkAllocator->Free(cell);
                *entry = nullptr;
            }
            ++entry;
        } while (--remaining != 0);
    }
    m_uiNumAllocated = 0;
}

// Linux XP2 RVA 0x2a4dfa0
void SparseComponentIDGrid::Destroy() {
    if (!m_paEntries) return;
    Clear();
    auto** entry = m_paEntries;
    unsigned i = m_uiMaxIndex;
    while (i) {
        --i;
        if (*entry) m_pkAllocator->Free(*entry);
        ++entry;
    }
    delete[] m_paEntries;
    m_paEntries = nullptr;
}

// Linux XP2 RVA 0x2a4e030
const GameCore::Map::ComponentIDFixedVector * SparseComponentIDGrid::Get(int x, int y) const {
    return Get(y * m_uiWidth + x);
}

// Linux XP2 RVA 0x2a4e040
bool SparseComponentIDGrid::Add(const GameCore::Player::ComponentID & id, uint index) {
    if (index < m_uiMaxIndex) {
        auto* cell = m_paEntries[index];
        if (!cell) {
            cell = m_pkAllocator->Alloc();
            m_paEntries[index] = cell;
            ++m_uiNumAllocated;
        }
        if (!cell->Find(id)) cell->push_back(id);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2a4e0c0
GameCore::Map::ComponentIDFixedVector * SparseComponentIDGrid::Add(int x, int y) {
    const unsigned index = y * m_uiWidth + x;
    if (index < m_uiMaxIndex) {
        // The raw-m_paEntries[index] overload leaves m_uiNumAllocated unchanged.
        if (!m_paEntries[index]) {
            m_paEntries[index] = m_pkAllocator->Alloc();
            m_paEntries[index] = m_paEntries[index];
        }
        return m_paEntries[index];
    }
    return nullptr;
}

// Linux XP2 RVA 0x2a4e100
bool SparseComponentIDGrid::Remove(const GameCore::Player::ComponentID & id, int x, int y) {
    const unsigned index = y * m_uiWidth + x;
    if (index < m_uiMaxIndex) {
        auto* cell = m_paEntries[index];
        if (!cell || !cell->Remove(id)) return false;
        if (cell->size() == 0) {
            m_pkAllocator->Free(cell);
            m_paEntries[index] = nullptr;
            --m_uiNumAllocated;
        }
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2a4e170
bool SparseComponentIDGrid::Contains(const GameCore::Player::ComponentID & id, int x, int y) const {
    const unsigned index = y * m_uiWidth + x;
    if (index < m_uiMaxIndex) {
        const auto* cell = m_paEntries[index];
        if (cell) return cell->Find(id);
        return false;
    }
    return false;
}

// Linux XP2 RVA 0x2a4e1a0
void SparseComponentIDGrid::Clear(int x, int y) {
    const unsigned index = y * m_uiWidth + x;
    if (index >= m_uiMaxIndex) return;
    auto* cell = m_paEntries[index];
    if (cell) {
        m_pkAllocator->Free(cell);
        m_paEntries[index] = nullptr;
    }
}

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x2a4df10
SparseComponentIDGrid::SparseComponentIDGrid(
    uint uiWidth, uint uiHeight, ComponentIDFixedVectorAllocator* pkAllocator) {
    m_uiWidth = uiWidth;
    m_uiHeight = uiHeight;
    m_uiMaxIndex = uiHeight * uiWidth;
    m_uiNumAllocated = 0;
    if (m_uiMaxIndex) {
        m_paEntries = new (Platform::GetMemBlockType(),
            C6_SRC_CORE_COMMON("Map_UnitContainer.cpp"),
            95, 51, 0) ComponentIDFixedVector*[m_uiMaxIndex];
        std::memset(m_paEntries, 0, m_uiMaxIndex * sizeof(*m_paEntries));
    } else {
        m_paEntries = nullptr;
    }
    m_pkAllocator = pkAllocator;
}

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x2a4db70
void SparseComponentIDGrid::Write(Serialization::OStream& stream) const {
    stream << SparseComponentIDGrid_CurrentVersion;
    stream << m_uiNumAllocated;
    stream << m_uiMaxIndex;
    const uint count = m_uiWidth * m_uiHeight;
    uint i = 0;
    if (count) {
        auto** entry = m_paEntries;
        for (; i < count; ++entry, ++i) {
            auto* cell = *entry;
            if (!cell) continue;
            stream << i;
            stream << static_cast<uint>(cell->size());
            for (auto it = cell->begin(); it != cell->end(); ++it) stream << *it;
        }
    }
}

// Linux XP2 RVA 0x2a4de10
void SparseComponentIDGrid::Read(Serialization::IStream& stream) {
    int version;
    stream >> version;
    stream >> m_uiNumAllocated;
    stream >> m_uiMaxIndex;
    for (uint i = 0; i < m_uiNumAllocated; ++i) {
        uint index, size;
        stream >> index;
        stream >> size;
        auto* cell = m_paEntries[index];
        if (!cell) {
            cell = m_pkAllocator->Alloc();
            m_paEntries[index] = cell;
        }
        cell->resize(size);
        for (auto it = cell->begin(); it != cell->end(); ++it) stream >> *it;
    }
}

} // namespace GameCore::Map

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/LayeredPlotCoord.auto.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.auto.inl"

namespace GameCore::Map {

// Linux XP2 RVA 0x2a4e1e0
UnitContainer::UnitContainer()
    : m_uiWidth(0), m_uiHeight(0), m_kAllocator(::Platform::StaticHeapAllocator<51, 0>()) {}

// Linux XP2 RVA 0x2a4dd00
GameCore::Map::SparseComponentIDGrid * UnitContainer::AddLayer(uint layer) {
    auto entry = m_aLayers.begin();
    while (entry != m_aLayers.end()) {
        if (entry->m_uiID == layer) return entry->m_pkGrid;
        ++entry;
    }
    auto* grid = new SparseComponentIDGrid(m_uiWidth, m_uiHeight, &m_kAllocator);
    SparseComponentIDGridEntry newEntry(layer, grid);
    m_aLayers.push_back(std::move(newEntry));
    return grid;
}

// Linux XP2 RVA 0x2a4e240
UnitContainer::~UnitContainer() { DestroyLayers(); }

// Linux XP2 RVA 0x2a4e270
void UnitContainer::DestroyLayers() {
    auto layer = m_aLayers.begin();
    if (layer != m_aLayers.end()) {
        do {
            delete layer->m_pkGrid;
            ++layer;
        } while (layer != m_aLayers.end());
    }
    m_aLayers.clear();
}

// Linux XP2 RVA 0x2a4e350
GameCore::Map::UnitContainer & UnitContainer::operator=(const GameCore::Map::UnitContainer & rhs) {
    if (this != &rhs) {
        DestroyLayers();
        m_uiWidth = rhs.m_uiWidth;
        m_uiHeight = rhs.m_uiHeight;

        auto entry = rhs.m_aLayers.begin();
        const auto end = rhs.m_aLayers.end();
        while (entry != end) {
            auto* grid = AddLayer(entry->GetID());
            if (grid) {
                const auto* source = entry->GetGrid();
                if (source) {
                    const auto size = source->GetGridSize();
                    for (uint index = 0; index < size; ++index) {
                        if (const auto* units = source->Get(index)) {
                            auto unit = units->begin();
                            const auto unitsEnd = units->end();
                            while (unit != unitsEnd) {
                                grid->Add(*unit, index);
                                ++unit;
                            }
                        }
                    }
                }
            }
            ++entry;
        }
    }
    return *this;
}

// Linux XP2 RVA 0x2a4e480
void UnitContainer::Initialize(uint width, uint height) {
    if (m_aLayers.size() > 0 && m_aLayers[0].m_pkGrid) {
        if (m_aLayers[0].m_pkGrid->GetAllocationCount() ||
            m_aLayers[0].m_pkGrid->GetWidth() != width ||
            m_aLayers[0].m_pkGrid->GetHeight() != height)
            DestroyLayers();
    }
    m_uiWidth = width;
    m_uiHeight = height;
}

// Linux XP2 RVA 0x2a4e520
void UnitContainer::Uninitialize() { DestroyLayers(); }

// Linux XP2 RVA 0x2a4e530
int UnitContainer::GetLayerCount() const { return static_cast<int>(m_aLayers.size()); }

// Linux XP2 RVA 0x2a4e540
int UnitContainer::GetLayerIDIndex(uint layer) const {
    unsigned index = 0;
    auto entry = m_aLayers.begin();
    while (entry != m_aLayers.end()) {
        if (entry->m_uiID == layer) return static_cast<int>(index);
        ++index;
        ++entry;
    }
    return -1;
}

// Linux XP2 RVA 0x2a4e5b0
uint UnitContainer::GetLayerIndexID(int index) const {
    return index >= 0 && index < static_cast<int>(m_aLayers.size())
        ? m_aLayers[index].GetID() : UINT32_MAX;
}

// Linux XP2 RVA 0x2a4e660
const GameCore::Map::SparseComponentIDGrid * UnitContainer::FindLayer(uint layer) const {
    auto entry = m_aLayers.begin();
    while (entry != m_aLayers.end()) {
        if (entry->m_uiID == layer) return entry->m_pkGrid;
        ++entry;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2a4e6c0
const GameCore::Map::ComponentIDFixedVector & UnitContainer::GetUnits(int x, int y, uint layer) const {
    if (layer != UINT32_MAX) {
        auto entry = m_aLayers.begin();
        while (entry != m_aLayers.end()) {
            if (entry->m_uiID == layer)
                if (const auto* units = entry->m_pkGrid->Get(x, y)) return *units;
            ++entry;
        }
    }
    return m_kEmpty;
}

// Linux XP2 RVA 0x2a4e740
const GameCore::Map::ComponentIDFixedVector & UnitContainer::GetUnits(int x, int y, const GameCore::Map::SparseComponentIDGrid * layer) const {
    if (layer)
        if (const auto* units = layer->Get(x, y)) return *units;
    return m_kEmpty;
}

// Linux XP2 RVA 0x2a4e770
const GameCore::Map::ComponentIDFixedVector & UnitContainer::GetUnitsByIndex(int x, int y, int index) const {
    if (index >= 0 && index < static_cast<int>(m_aLayers.size()))
        if (const auto* units = m_aLayers[index].GetGrid()->Get(x, y)) return *units;
    return m_kEmpty;
}

// Linux XP2 RVA 0x2a4e7d0
const GameCore::Map::ComponentIDFixedVector & UnitContainer::GetUnits(const GameCore::PlotCoord & p) const {
    return GetUnits(p.x, p.y, 0u);
}

// Linux XP2 RVA 0x2a4e7f0
void UnitContainer::AddUnit(const GameCore::Player::ComponentID & id, int x, int y, uint layer) {
    if (auto* grid = AddLayer(layer)) grid->Add(id, x, y);
}

// Linux XP2 RVA 0x2a4e820
uint UnitContainer::RemoveUnit(const GameCore::Player::ComponentID & id, int x, int y, uint layer) {
    if (layer != UINT32_MAX) {
        auto* grid = FindLayer(layer);
        if (grid && grid->Remove(id, x, y)) return layer;
        return UINT32_MAX;
    }
    unsigned last = UINT32_MAX;
    auto entry = m_aLayers.begin();
    while (entry != m_aLayers.end()) {
        if (entry->GetGrid()->Remove(id, x, y)) last = entry->GetID();
        ++entry;
    }
    return last;
}

// Linux XP2 RVA 0x2a4eb20
bool UnitContainer::ChangeUnitLayer(const GameCore::Player::ComponentID & id, const GameCore::PlotCoord & p,
                                    uint from, uint to) {
    if (RemoveUnit(id, p, from) == 0)
        --GameCore::Map::EditInstance().EditPlot(p)->m_kVariants.m_cUnitCount;
    AddUnit(id, p, to);
    if (to == 0)
        ++GameCore::Map::EditInstance().EditPlot(p)->m_kVariants.m_cUnitCount;
    return true;
}

// Linux XP2 RVA 0x2a4e8f0
bool UnitContainer::IsUnitAt(const GameCore::Player::ComponentID & id, int x, int y, uint layer) const {
    if (layer != UINT32_MAX) {
        const auto* grid = FindLayer(layer);
        if (grid) return grid->Contains(id, x, y);
        return false;
    }
    auto entry = m_aLayers.begin();
    while (entry != m_aLayers.end()) {
        if (entry->GetGrid()->Contains(id, x, y)) return true;
        ++entry;
    }
    return false;
}

// Linux XP2 RVA 0x2a4e990
uint UnitContainer::GetUnitLayerID(const GameCore::Player::ComponentID & id, int x, int y) const {
    int index = 0;
    auto entry = m_aLayers.begin();
    while (entry != m_aLayers.end()) {
        if (entry->GetGrid()->Contains(id, x, y)) return GetLayerIndexID(index);
        ++index;
        ++entry;
    }
    return UINT32_MAX;
}

// Linux XP2 RVA 0x2a4ea30
int UnitContainer::GetUnitCount(int x, int y, uint layer) const {
    if (const auto* grid = FindLayer(layer))
        if (const auto* units = grid->Get(x, y)) return static_cast<int>(units->size());
    return 0;
}

// Linux XP2 RVA 0x2a4ea70
int UnitContainer::GetUnitCount(int x, int y) const {
    // The implicit count selects the first layer even if its ID is nonzero.
    if (const auto* units = m_aLayers.begin()->m_pkGrid->Get(x, y))
        return static_cast<int>(units->size());
    return 0;
}

// Linux XP2 RVA 0x2a4eab0
int UnitContainer::GetUnitCountByIndex(int x, int y, int index) const {
    if (index >= 0 && index < static_cast<int>(m_aLayers.size()))
        if (const auto* units = m_aLayers[index].GetGrid()->Get(x, y)) return static_cast<int>(units->size());
    return 0;
}

// Linux XP2 RVA 0x2a4eb90
void UnitContainer::Clear() {
    auto layer = m_aLayers.begin();
    if (layer != m_aLayers.end()) {
        do {
            layer->m_pkGrid->Clear();
            ++layer;
        } while (layer != m_aLayers.end());
    }
}

} // namespace GameCore::Map

// Linux XP2 RVA 0x2a4ebf0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Map::UnitContainer & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
