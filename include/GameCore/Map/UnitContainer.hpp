#pragma once

#include "GameCore/PlotCoord.hpp"
#include "GameCore/Map/SparseComponentIDGrid.hpp"
#include <map>

namespace GameCore::Map { class UnitContainer; }

namespace Serialization {
OStream& operator<<(OStream&, const GameCore::Map::UnitContainer&);
IStream& operator>>(IStream&, GameCore::Map::UnitContainer&);
}

namespace GameCore {

struct LayeredPlotCoord {
    PlotCoord location;
    unsigned layer;
    // Linux XP2 RVA 0x2807b20
    LayeredPlotCoord(const LayeredPlotCoord&) = default;
    LayeredPlotCoord(const PlotCoord&, unsigned layer);
    [[nodiscard]] unsigned GetLayerID() const;
};

} // namespace GameCore

namespace GameCore::Map {

struct IInstance;

struct SparseComponentIDGridEntry {
    unsigned m_uiID;
    SparseComponentIDGrid* m_pkGrid;
    SparseComponentIDGridEntry(unsigned, SparseComponentIDGrid*);
    unsigned GetID() const;
    SparseComponentIDGrid* GetGrid() const;
};

using SparseComponentIDGridVector = ::Types::Vector<SparseComponentIDGridEntry, ::Types::LinearAlloc::Default<1, 0>>;

class UnitContainer {
    friend Serialization::OStream& Serialization::operator<<(Serialization::OStream&, const UnitContainer&);
    friend Serialization::IStream& Serialization::operator>>(Serialization::IStream&, UnitContainer&);
public:
    UnitContainer();
    ~UnitContainer();
    UnitContainer(const UnitContainer&);
    UnitContainer& operator=(const UnitContainer&);

    void Initialize(unsigned width, unsigned height);
    void Uninitialize();
    void Clear();
    int GetLayerCount() const;
    int GetLayerIDIndex(unsigned layer) const;
    unsigned GetLayerIndexID(int index) const;
    const ComponentIDFixedVector& GetUnits(int x, int y, unsigned layer) const;
    const ComponentIDFixedVector& GetUnits(int x, int y, const SparseComponentIDGrid*) const;
    const ComponentIDFixedVector& GetUnits(const PlotCoord&, unsigned layer) const;
    const ComponentIDFixedVector& GetUnits(const PlotCoord&, const SparseComponentIDGrid*) const;
    const ComponentIDFixedVector& GetUnits(const PlotCoord&) const;
    const ComponentIDFixedVector& GetUnits(const LayeredPlotCoord&) const;
    const ComponentIDFixedVector& GetUnitsByIndex(int x, int y, int index) const;
    const ComponentIDFixedVector& GetUnitsByIndex(const PlotCoord&, int index) const;
    void AddUnit(const GameCore::Player::ComponentID&, int x, int y, unsigned layer);
    void AddUnit(const GameCore::Player::ComponentID&, const PlotCoord&, unsigned layer);
    unsigned RemoveUnit(const GameCore::Player::ComponentID&, int x, int y, unsigned layer);
    unsigned RemoveUnit(const GameCore::Player::ComponentID&, const PlotCoord&, unsigned layer);
    bool IsUnitAt(const GameCore::Player::ComponentID&, int x, int y, unsigned layer) const;
    unsigned GetUnitLayerID(const GameCore::Player::ComponentID&, int x, int y) const;
    int GetUnitCount(int x, int y, unsigned layer) const;
    int GetUnitCount(const PlotCoord&, unsigned layer) const;
    int GetUnitCount(int x, int y) const;
    int GetUnitCount(const PlotCoord&) const;
    int GetUnitCountByIndex(int x, int y, int index) const;
    int GetUnitCountByIndex(const PlotCoord&, int index) const;
    bool ChangeUnitLayer(const GameCore::Player::ComponentID&, const PlotCoord&, unsigned from, unsigned to,
                         const IInstance&, std::map<int, std::uint8_t>& layerZeroCounts);
    const SparseComponentIDGridVector& GetLayers() const;
    const SparseComponentIDGrid* FindLayer(unsigned layer) const;
    SparseComponentIDGrid* AddLayer(unsigned layer);
    // XP2 declaration 0x2a4ebe0
    AutoVariableString toString() const;

    // Synthetic maps can register a unit before Map::Instance::Initialize.
    void AddUnit(const GameCore::Player::ComponentID&, const PlotCoord&, unsigned layer, const IInstance&);
    void AddUnit(const GameCore::Player::ComponentID&, int x, int y, unsigned layer, const IInstance&);

protected:
    SparseComponentIDGrid* FindLayer(unsigned layer);
    void DestroyLayers();
    unsigned m_uiWidth = 0;
    unsigned m_uiHeight = 0;
    ComponentIDFixedVector m_kEmpty;
    SparseComponentIDGridVector m_aLayers;
    ComponentIDFixedVectorAllocator m_kAllocator;
};

static_assert(sizeof(SparseComponentIDGridEntry) == 16);
static_assert(sizeof(UnitContainer) == 168);

} // namespace GameCore::Map
