#pragma once

#include "Libraries.hpp"

#include "GameCore/IDType.hpp"
#include "uint.hpp"

template<class T, unsigned int InstancesPerBlock, unsigned int IndexBitsTotal>
class ReflectedIDContainer {
    struct BlockEntry;
    struct BlockHeader;
public:
    class iterator;
    class const_iterator;
private:
    enum Bits { IndexBitsMask = 65535, IDCycleBits = IndexBitsTotal, InvalidID = -1, };
    using BlockArray = eastl::vector<ReflectedIDContainer::BlockHeader *, eastl::allocator>;
    struct BlockEntry {
        struct Link;
        T * m_pObject;
        struct Link {
            ReflectedIDContainer::BlockEntry * m_pPrev;
            ReflectedIDContainer::BlockEntry * m_pNext;
        };
        union {
            ReflectedIDContainer::BlockEntry::Link m_kLink;
            uint m_uiPrev;
        };
    };
    struct BlockHeader {
        ReflectedIDContainer::BlockEntry m_aEntries[InstancesPerBlock];
    };
public:
    class iterator {
    protected:
        ReflectedIDContainer::BlockEntry * m_pkBlock;
    public:
        iterator();
        // XP2 declaration 0x27c7100
        // XP2 declaration 0x27f48a0
        // XP2 declaration 0x2c8f630
        iterator(ReflectedIDContainer::BlockEntry * pkBlock);
        // XP2 declaration 0x27c6df0
        // XP2 declaration 0x27f3dd0
        // XP2 declaration 0x2c8f640
        T & operator*();
        T * operator->();
        ReflectedIDContainer::iterator & operator=(const ReflectedIDContainer::iterator &);
        // XP2 declaration 0x27c6de0
        // XP2 declaration 0x27f3da0
        bool operator!=(const ReflectedIDContainer::iterator & rhs);
        bool operator==(const ReflectedIDContainer::iterator &);
        const ReflectedIDContainer::iterator operator++(int);
        // XP2 declaration 0x27c6e00
        // XP2 declaration 0x27f3e70
        ReflectedIDContainer::iterator & operator++();
        ReflectedIDContainer::BlockEntry * data() const;
    };
    class const_iterator {
    protected:
        const ReflectedIDContainer::BlockEntry * m_pkBlock;
    public:
        // XP2 declaration 0x27c99e0
        const_iterator();
        // XP2 declaration 0x278b080
        // XP2 declaration 0x27c9a30
        // XP2 declaration 0x2c8f600
        const_iterator(const ReflectedIDContainer::BlockEntry * pkBlock);
        // XP2 declaration 0x278a470
        // XP2 declaration 0x27c99c0
        T & operator*();
        // XP2 declaration 0x27c99b0
        T * operator->();
        // XP2 declaration 0x27c99f0
        ReflectedIDContainer::const_iterator & operator=(const ReflectedIDContainer::const_iterator & rhs);
        // XP2 declaration 0x278a460
        // XP2 declaration 0x27c99a0
        bool operator!=(const ReflectedIDContainer::const_iterator & rhs);
        bool operator==(const ReflectedIDContainer::const_iterator &);
        // XP2 declaration 0x27c9a00
        const ReflectedIDContainer::const_iterator operator++(int notused);
        // XP2 declaration 0x278a590
        // XP2 declaration 0x27c99d0
        // XP2 declaration 0x2c8f610
        ReflectedIDContainer::const_iterator & operator++();
        // XP2 declaration 0x2c8d7b0
        // XP2 declaration 0x2c8f5c0
        // XP2 declaration 0x2c914a0
        const ReflectedIDContainer::BlockEntry * data() const;
    };
protected:
    ReflectedIDContainer::BlockArray m_kBlocks;
    uint m_uiCount;
    uint m_uiLastIndex;
    ReflectedIDContainer::BlockEntry * m_pHeadAllocatedEntry;
    ReflectedIDContainer::BlockEntry * m_pTailAllocatedEntry;
public:
    // XP2 declaration 0x27c9690
    // XP2 declaration 0x27d1600
    // XP2 declaration 0x27f3b10
    ReflectedIDContainer();
    // XP2 declaration 0x27c96b0
    // XP2 declaration 0x27d1620
    // XP2 declaration 0x27f3b30
    ~ReflectedIDContainer();
    // XP2 declaration 0x27c9920
    // XP2 declaration 0x27d17c0
    // XP2 declaration 0x27f3fb0
    T * Find(GameCore::IDType id) const;
    // XP2 declaration 0x279f310
    // XP2 declaration 0x27a3940
    // XP2 declaration 0x27a9f40
    T * GetAtIndex(uint uiIndex) const;
    // XP2 declaration 0x279f300
    // XP2 declaration 0x27a3930
    // XP2 declaration 0x27a9f30
    int GetLastIndex() const;
    // XP2 declaration 0x27c96e0
    // XP2 declaration 0x27d1650
    // XP2 declaration 0x27f3b60
    T * AddAt(GameCore::IDType id);
    // XP2 declaration 0x27c9850
    // XP2 declaration 0x27d1820
    // XP2 declaration 0x27f3e80
    void Remove(GameCore::IDType id);
    // XP2 declaration 0x27c97b0
    // XP2 declaration 0x27d1720
    // XP2 declaration 0x27f3c30
    void Clear();
    // XP2 declaration 0x27c9a90
    // XP2 declaration 0x27d1920
    // XP2 declaration 0x27f4050
    void Destroy();
    // XP2 declaration 0x279f2f0
    // XP2 declaration 0x27a3920
    // XP2 declaration 0x27a9f00
    uint Size() const;
    // XP2 declaration 0x27c9bf0
    // XP2 declaration 0x27d1a80
    // XP2 declaration 0x27f41b0
    uint Capacity() const;
    // XP2 declaration 0x27c9b80
    // XP2 declaration 0x27d1a10
    // XP2 declaration 0x27f4140
    void Reserve(uint uiCount);
    // XP2 declaration 0x27c9c00
    // XP2 declaration 0x27d1a90
    // XP2 declaration 0x27f41c0
    void AddBlock();
    // XP2 declaration 0x27c70e0
    // XP2 declaration 0x27f3d80
    ReflectedIDContainer::iterator Begin();
    // XP2 declaration 0x278b060
    // XP2 declaration 0x27c9a40
    // XP2 declaration 0x2c8f650
    ReflectedIDContainer::const_iterator Begin() const;
    // XP2 declaration 0x27c7110
    // XP2 declaration 0x27f3db0
    ReflectedIDContainer::iterator End();
    // XP2 declaration 0x278b0a0
    // XP2 declaration 0x27c9a10
    // XP2 declaration 0x2c8f670
    ReflectedIDContainer::const_iterator End() const;
    T * BeginIndex(int *);
    T * NextIndex(int *);
    T * EndIndex(int *);
    T * PrevIndex(int *);
    // XP2 declaration 0x279f280
    // XP2 declaration 0x27a38b0
    // XP2 declaration 0x27a9e90
    const T * BeginIndex(int * pIterIdx) const;
    // XP2 declaration 0x279f290
    // XP2 declaration 0x27a38c0
    // XP2 declaration 0x27a9ea0
    const T * NextIndex(int * pIterIdx) const;
    const T * EndIndex(int *) const;
    const T * PrevIndex(int *) const;
};
