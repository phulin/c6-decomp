#pragma once

#include "Libraries.hpp"

class AutoVariableString;
namespace GameCore { struct LayeredPlotCoord; }
namespace GameCore::Map { class SparseComponentIDGrid; }
namespace GameCore::Player { class ComponentID; }
namespace GameCore { struct PlotCoord; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/Map/ComponentIDFixedVector.hpp"
#include "GameCore/Map/ComponentIDFixedVectorAllocator.hpp"
#include "GameCore/Map/SparseComponentIDGridVector.hpp"
#include "Types/BlockAllocator.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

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
