#pragma once

#include <EASTL/vector.h>

// XP2 Cache/ReflectedIDContainer.h. City, district and unit caches share
// this block layout. Entry links and the previous free index overlap.
template<class T, unsigned int InstancesPerBlock, unsigned int IndexBitsTotal>
class ReflectedIDContainer {
    struct BlockEntry {
        T * m_pObject;
        struct Link {
            BlockEntry * m_pPrev;
            BlockEntry * m_pNext;
        };
        union {
            Link m_kLink;
            unsigned int m_uiPrev;
        };
    };
    struct BlockHeader {
        BlockEntry m_aEntries[InstancesPerBlock];
    };
    using BlockArray = eastl::vector<BlockHeader *>;

public:
    class iterator {
    protected:
        BlockEntry * m_pkBlock;
    };
    class const_iterator {
    protected:
        const BlockEntry * m_pkBlock;
    };

protected:
    BlockArray m_kBlocks;
    unsigned int m_uiCount;
    unsigned int m_uiLastIndex;
    BlockEntry * m_pHeadAllocatedEntry;
    BlockEntry * m_pTailAllocatedEntry;
};
