#pragma once

#include "Libraries.hpp"

namespace GameCore::Map { class ComponentIDFixedVector; }
namespace GameCore::Player { class ComponentID; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/Map/ComponentIDFixedVectorAllocator.hpp"
#include "uint.hpp"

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
