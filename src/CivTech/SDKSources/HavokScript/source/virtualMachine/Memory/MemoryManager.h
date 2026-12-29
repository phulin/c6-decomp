#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace hks { class ChunkHeader; }
struct lua_State;

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/vm-types.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/Memory/MemoryChunk.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/Memory/GarbageCollectorWeights.h"
#include "CivTech/SDKSources/HavokScript/source/Platform/hksTypes.h"
#include "CivTech/SDKSources/HavokScript/source/Platform/hksTypes.h"
#include "CivTech/SDKSources/HavokScript/source/Platform/Memory/hks_dlmalloc_interface.h"

namespace hks {

class MemoryManager {
    enum ChunkColor { WHITE = 0, BLACK = 1, };
    lua_Alloc m_allocator;
    void * m_allocatorUd;
    hks::MemoryManager::ChunkColor m_chunkColor;
    hksSize m_used;
    hksSize m_highwatermark;
    hks::ChunkList m_allocationList;
    hks::ChunkList m_sweepList;
    hks::ChunkHeader * m_lastKeptChunk;
    lua_State * m_state;
public:
    hksSize getOccupiedMemory() const;
    hksSize getHighWaterMark() const;
    lua_Alloc getAllocator(void **);
    void setAllocator(lua_Alloc, void *);
private:
    void * externalAllocate(void *, hksSize, hksSize);
public:
    void init(lua_Alloc, void *);
    void shutdown();
    void releaseAllMethods();
    void * allocate(hksSize, hks::AllocTypes);
    void * allocateNonSweptMemory(hksSize, hks::AllocTypes);
    void * allocateNoHeader(hksSize, hks::AllocTypes);
    lua_State * allocateMainState();
    void initializeSweep();
    hks::HksGcCost sweep(hks::HksGcCost, hks::HksGcCost, hks::HksGcCost, hks::HksGcCost);
    void setNewAllocations(hks::MemoryManager::ChunkColor);
    void * allocateExternal(hksSize);
    void freeExternal(void *, hksSize);
    void SweepChunk(hks::ChunkHeader *);
    hksBool isSweeping();
    void release(void *, const hksSize, hks::AllocTypes);
    void checkChunkAndReleaseIfMethod(hks::ChunkHeader *);
};

} // namespace hks
