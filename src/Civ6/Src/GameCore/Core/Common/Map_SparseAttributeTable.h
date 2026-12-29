#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint16.hpp"

using IndexType = uint16;

using IndexContainer = eastl::vector<unsigned short, eastl::allocator>;

namespace GameCore { struct PlotCoord; }

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Map {

namespace {

template<class T>
class SparseAttributeTable {
    using TypeInstanceContainer = eastl::vector<T, eastl::allocator>;
    using iterator = typename eastl::vector<T, eastl::allocator>::iterator;
    using const_iterator = typename eastl::vector<T, eastl::allocator>::const_iterator;
    enum class Ranges : int { EmptyAttributeIndex = 0, };
protected:
    uint m_iWidth;
    uint m_iHeight;
    IndexContainer m_aIndices;
    TypeInstanceContainer m_kAttributes;
public:
    // XP2 declaration 0x2bcffd0
    SparseAttributeTable();
    // XP2 declaration 0x2bd0080
    void Initialize(uint iWidth, uint iHeight);
    // XP2 declaration 0x2bd03d0
    uint GetWidth() const;
    // XP2 declaration 0x2bd03e0
    uint GetHeight() const;
    uint GetMaxIndex() const;
    // XP2 declaration 0x2bd03f0
    // XP2 declaration 0x2ccc790
    uint GetInstanceCount() const;
    // XP2 declaration 0x2bd0340
    void Reserve(uint uiAmount);
    // XP2 declaration 0x2bd0430
    const T * GetAt(int iPlotIndex) const;
    // XP2 declaration 0x2bd0490
    const T * GetAt(int iX, int iY) const;
    const T * GetAt(const GameCore::PlotCoord &);
    // XP2 declaration 0x2bd08e0
    const T * GetAtInstanceIndex(uint uiInstanceIndex) const;
    // XP2 declaration 0x2bd0b70
    T * EditAt(int iPlotIndex);
    T * EditAt(int, int);
    // XP2 declaration 0x2bd0570
    T * EditAt(const GameCore::PlotCoord & kLocation);
    T * EditAtInstanceIndex(uint);
    // XP2 declaration 0x2bd0350
    T * AddAt(int iPlotIndex);
    T * AddAt(int, int);
    // XP2 declaration 0x2bd0580
    T * AddAt(const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2bd0bc0
    void RemoveAt(int iPlotIndex);
    void RemoveAt(int, int);
    // XP2 declaration 0x2bd07a0
    void RemoveAt(const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2bd08b0
    iterator begin();
    // XP2 declaration 0x2bd08c0
    iterator end();
    // XP2 declaration 0x2bd0400
    const_iterator begin() const;
    // XP2 declaration 0x2bd0410
    const_iterator end() const;
};

} // namespace

} // namespace GameCore::Map
