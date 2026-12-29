#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/vm-types.h"
#include "CivTech/SDKSources/HavokScript/source/Platform/hksTypes.h"

namespace hks {

class GenericChunkHeader {
    hksSize m_flags;
public:
    void setBlack();
    void setWhite();
    hksBool isBlack() const;
    hksBool isWhite() const;
    hksSize getSize() const;
    hks::AllocTypes getType() const;
    void setup(int, hks::AllocTypes, hksSize);
};

} // namespace hks

namespace hks {

class ChunkHeader : public hks::GenericChunkHeader {
    hks::ChunkHeader * m_next;
public:
    void setNext(hks::ChunkHeader *);
    hks::ChunkHeader * getNext() const;
};

} // namespace hks

namespace hks {

class ChunkList {
    hks::ChunkHeader m_head;
public:
    ChunkList();
    hks::ChunkHeader * getStart();
    hks::ChunkHeader * getStartPrev();
    hksBool isStartPrev(const hks::ChunkHeader *) const;
    void addToStart(hks::ChunkHeader *);
    void removeAfter(hks::ChunkHeader *, hks::ChunkHeader *);
    void append(hks::ChunkHeader *, hks::ChunkList &);
    void setList(hks::ChunkList &);
    void clearList();
};

} // namespace hks
