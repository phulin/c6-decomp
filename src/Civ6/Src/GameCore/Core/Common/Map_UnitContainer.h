#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map { class ComponentIDFixedVector; }

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"

namespace GameCore::Map {

using ComponentIDFixedVectorAllocator = ::Types::BlockAllocator<GameCore::Map::ComponentIDFixedVector, 4096, ::Platform::StaticHeapAllocator<51, 0>, 8>;

} // namespace GameCore::Map

namespace GameCore::Map { class ComponentIDFixedVector; }

namespace GameCore::Map {

using LayerUnitIDVector = GameCore::Map::ComponentIDFixedVector;

} // namespace GameCore::Map

namespace GameCore::Map { class ComponentIDFixedVector; }
namespace GameCore::Player { class ComponentID; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Map {

class SparseComponentIDGrid {
    uint m_uiWidth;
    uint m_uiHeight;
    uint m_uiMaxIndex;
    uint m_uiNumAllocated;
    GameCore::Map::ComponentIDFixedVector ** m_paEntries;
    GameCore::Map::ComponentIDFixedVectorAllocator * m_pkAllocator;
public:
    // XP2 declaration 0x2a4df00
    SparseComponentIDGrid();
    // XP2 declaration 0x2a4df10
    SparseComponentIDGrid(uint uiWidth, uint uiHeight, GameCore::Map::ComponentIDFixedVectorAllocator * pkAllocator);
    // XP2 declaration 0x2a4df90
    ~SparseComponentIDGrid();
    // XP2 declaration 0x2a4ef70
    uint GetWidth() const;
    // XP2 declaration 0x2a4ef80
    uint GetHeight() const;
    // XP2 declaration 0x2a4ef50
    uint GetGridSize() const;
    // XP2 declaration 0x2a4ef60
    uint GetAllocationCount() const;
    // XP2 declaration 0x2a4e010
    const GameCore::Map::ComponentIDFixedVector * Get(uint uiIndex) const;
    // XP2 declaration 0x2a4e030
    const GameCore::Map::ComponentIDFixedVector * Get(int iX, int iY) const;
    // XP2 declaration 0x2a4e040
    bool Add(const GameCore::Player::ComponentID & kInfo, uint uiIndex);
    // XP2 declaration 0x2a4e0b0
    bool Add(const GameCore::Player::ComponentID & kInfo, int iX, int iY);
    // XP2 declaration 0x2a4e0c0
    GameCore::Map::ComponentIDFixedVector * Add(int iX, int iY);
    // XP2 declaration 0x2a4e100
    bool Remove(const GameCore::Player::ComponentID & kInfo, int iX, int iY);
    // XP2 declaration 0x2a4e170
    bool Contains(const GameCore::Player::ComponentID & kInfo, int iX, int iY) const;
    // XP2 declaration 0x2a4ddc0
    void Clear();
    // XP2 declaration 0x2a4e1a0
    void Clear(int iX, int iY);
    // XP2 declaration 0x2a4dfa0
    void Destroy();
    // XP2 declaration 0x2a4de10
    void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x2a4db70
    void Write(::Serialization::OStream & stream) const;
};

} // namespace GameCore::Map

namespace GameCore::Map { class SparseComponentIDGrid; }

namespace GameCore::Map {

struct SparseComponentIDGridEntry {
    uint m_uiID;
    GameCore::Map::SparseComponentIDGrid * m_pkGrid;
    SparseComponentIDGridEntry();
    // XP2 declaration 0x2a4f050
    SparseComponentIDGridEntry(uint uiID, GameCore::Map::SparseComponentIDGrid * pkGrid);
    // XP2 declaration 0x2a4ec80
    uint GetID() const;
    // XP2 declaration 0x27c4550
    GameCore::Map::SparseComponentIDGrid * GetGrid() const;
};

} // namespace GameCore::Map

namespace GameCore::Map { struct SparseComponentIDGridEntry; }

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Map {

using SparseComponentIDGridVector = ::Types::Vector<GameCore::Map::SparseComponentIDGridEntry, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::Map

class AutoVariableString;
namespace GameCore { struct LayeredPlotCoord; }
namespace GameCore::Map { class SparseComponentIDGrid; }
namespace GameCore::Player { class ComponentID; }
namespace GameCore { struct PlotCoord; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"

namespace GameCore::Map { class UnitContainer; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Map::UnitContainer &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Map::UnitContainer &);
}

namespace GameCore::Map {

class UnitContainer {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Map::UnitContainer &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Map::UnitContainer &);
protected:
    uint m_uiWidth;
    uint m_uiHeight;
    GameCore::Map::ComponentIDFixedVector m_kEmpty;
    GameCore::Map::SparseComponentIDGridVector m_aLayers;
    GameCore::Map::ComponentIDFixedVectorAllocator m_kAllocator;
public:
    // XP2 declaration 0x2a4e1e0
    UnitContainer();
    // XP2 declaration 0x2a4e240
    ~UnitContainer();
    // XP2 declaration 0x2a4e2d0
    UnitContainer(const GameCore::Map::UnitContainer & rhs);
    // XP2 declaration 0x2a4e350
    GameCore::Map::UnitContainer & operator=(const GameCore::Map::UnitContainer & rhs);
    // XP2 declaration 0x2a4e480
    void Initialize(uint uiWidth, uint uiHeight);
    // XP2 declaration 0x2a4e520
    void Uninitialize();
    // XP2 declaration 0x2a4eb90
    void Clear();
    // XP2 declaration 0x2a4e530
    int GetLayerCount() const;
    // XP2 declaration 0x2a4e540
    int GetLayerIDIndex(uint uiLayerID) const;
    // XP2 declaration 0x2a4e5b0
    uint GetLayerIndexID(int iLayerIndex) const;
    // XP2 declaration 0x2a4e6c0
    const GameCore::Map::ComponentIDFixedVector & GetUnits(int iX, int iY, uint uiLayerID) const;
    // XP2 declaration 0x2a4e740
    const GameCore::Map::ComponentIDFixedVector & GetUnits(int iX, int iY, const GameCore::Map::SparseComponentIDGrid * pkLayer) const;
    // XP2 declaration 0x213d060
    const GameCore::Map::ComponentIDFixedVector & GetUnits(const GameCore::PlotCoord & kLocation, uint uiLayerID) const;
    // XP2 declaration 0x21ac9c0
    const GameCore::Map::ComponentIDFixedVector & GetUnits(const GameCore::PlotCoord & kLocation, const GameCore::Map::SparseComponentIDGrid * pkLayer) const;
    // XP2 declaration 0x2a4e7d0
    const GameCore::Map::ComponentIDFixedVector & GetUnits(const GameCore::PlotCoord & kLocation) const;
    // XP2 declaration 0x21a3c30
    const GameCore::Map::ComponentIDFixedVector & GetUnits(const GameCore::LayeredPlotCoord & kLayeredLocation) const;
    // XP2 declaration 0x2a4e770
    const GameCore::Map::ComponentIDFixedVector & GetUnitsByIndex(int iX, int iY, int iLayerIndex) const;
    // XP2 declaration 0x2424230
    const GameCore::Map::ComponentIDFixedVector & GetUnitsByIndex(const GameCore::PlotCoord & kLocation, int iLayerIndex) const;
    // XP2 declaration 0x2a4e7f0
    void AddUnit(const GameCore::Player::ComponentID & kInfo, int iX, int iY, uint uiLayerID);
    // XP2 declaration 0x27f3fa0
    void AddUnit(const GameCore::Player::ComponentID & kInfo, const GameCore::PlotCoord & kLocation, uint uiLayerID);
    // XP2 declaration 0x2a4e820
    uint RemoveUnit(const GameCore::Player::ComponentID & kInfo, int iX, int iY, uint uiLayerID);
    // XP2 declaration 0x27f4010
    uint RemoveUnit(const GameCore::Player::ComponentID & kInfo, const GameCore::PlotCoord & kLocation, uint uiLayerID);
    // XP2 declaration 0x2a4e8f0
    bool IsUnitAt(const GameCore::Player::ComponentID & kInfo, int iX, int iY, uint uiLayerID) const;
    // XP2 declaration 0x2a4e990
    uint GetUnitLayerID(const GameCore::Player::ComponentID & kInfo, int iX, int iY) const;
    // XP2 declaration 0x2a4ea30
    int GetUnitCount(int iX, int iY, uint uiLayerID) const;
    // XP2 declaration 0x27b5c20
    int GetUnitCount(const GameCore::PlotCoord & kLocation, uint uiLayerID) const;
    // XP2 declaration 0x2a4ea70
    int GetUnitCount(int iX, int iY) const;
    // XP2 declaration 0x2167940
    int GetUnitCount(const GameCore::PlotCoord & kLocation) const;
    // XP2 declaration 0x2a4eab0
    int GetUnitCountByIndex(int iX, int iY, int iLayerIndex) const;
    // XP2 declaration 0x27b5c30
    int GetUnitCountByIndex(const GameCore::PlotCoord & kLocation, int iLayerIndex) const;
    // XP2 declaration 0x2a4eb20
    bool ChangeUnitLayer(const GameCore::Player::ComponentID & kInfo, const GameCore::PlotCoord & kLocation, uint uiFromLayerID, uint toLayerID);
    const GameCore::Map::SparseComponentIDGridVector & GetLayers() const;
    // XP2 declaration 0x2a4e660
    const GameCore::Map::SparseComponentIDGrid * FindLayer(uint uiLayerID) const;
    // XP2 declaration 0x2a4dd00
    GameCore::Map::SparseComponentIDGrid * AddLayer(uint uiLayerID);
    // XP2 declaration 0x2a4ebe0
    AutoVariableString toString() const;
protected:
    // XP2 declaration 0x2a4e600
    GameCore::Map::SparseComponentIDGrid * FindLayer(uint uiLayerID);
    // XP2 declaration 0x2a4e270
    void DestroyLayers();
};

} // namespace GameCore::Map

inline uint GameCore::Map::SparseComponentIDGrid::GetGridSize() const {
    return m_uiMaxIndex;
}
inline uint GameCore::Map::SparseComponentIDGrid::GetAllocationCount() const {
    return m_uiNumAllocated;
}
inline uint GameCore::Map::SparseComponentIDGrid::GetWidth() const {
    return m_uiWidth;
}
inline uint GameCore::Map::SparseComponentIDGrid::GetHeight() const {
    return m_uiHeight;
}
namespace GameCore::Map {
inline SparseComponentIDGrid::~SparseComponentIDGrid() { Destroy(); }
}
namespace GameCore::Map {
inline SparseComponentIDGrid::SparseComponentIDGrid()
    : m_uiWidth(0), m_uiHeight(0), m_uiMaxIndex(0), m_uiNumAllocated(0),
      m_paEntries(nullptr), m_pkAllocator(nullptr) {}
}
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
namespace GameCore::Map {
inline const GameCore::Map::ComponentIDFixedVector * SparseComponentIDGrid::Get(uint index) const {
    if (index < m_uiMaxIndex && m_paEntries[index]) return m_paEntries[index];
    return nullptr;
}
}
namespace GameCore::Map {
inline bool SparseComponentIDGrid::Add(const GameCore::Player::ComponentID & id, int x, int y) {
    return Add(id, y * m_uiWidth + x);
}
}

inline uint GameCore::Map::SparseComponentIDGridEntry::GetID() const {
    return m_uiID;
}
namespace GameCore::Map {
inline GameCore::Map::SparseComponentIDGrid * SparseComponentIDGridEntry::GetGrid() const { return m_pkGrid; }
}
namespace GameCore::Map {
inline SparseComponentIDGridEntry::SparseComponentIDGridEntry(uint id, GameCore::Map::SparseComponentIDGrid * grid)
    : m_uiID(id), m_pkGrid(grid) {}
}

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

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Map {

// Linux XP2 RVA 0x213d060
inline const ComponentIDFixedVector& UnitContainer::GetUnits(const PlotCoord& p, uint layer) const {
    return GetUnits(p.x, p.y, layer);
}

// Linux XP2 RVA 0x2424230
inline const ComponentIDFixedVector& UnitContainer::GetUnitsByIndex(const PlotCoord& p, int index) const {
    return GetUnitsByIndex(p.x, p.y, index);
}

// Linux XP2 RVA 0x21a3c30
inline const GameCore::Map::ComponentIDFixedVector & UnitContainer::GetUnits(const GameCore::LayeredPlotCoord & kLayeredLocation) const {
    return GetUnits(kLayeredLocation.x, kLayeredLocation.y, kLayeredLocation.hLayerID);
}

// Linux XP2 RVA 0x21ac9c0
inline const GameCore::Map::ComponentIDFixedVector & UnitContainer::GetUnits(const GameCore::PlotCoord & p, const GameCore::Map::SparseComponentIDGrid * layer) const {
    return GetUnits(p.x, p.y, layer);
}

} // namespace GameCore::Map
