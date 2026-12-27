#pragma once

#include "Libraries.hpp"

#include "hks/ChunkHeader.hpp"
#include "hksBool.hpp"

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
