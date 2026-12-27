#pragma once

#include "Libraries.hpp"

#include "hks/GenericChunkHeader.hpp"

namespace hks {

class ChunkHeader : public hks::GenericChunkHeader {
    hks::ChunkHeader * m_next;
public:
    void setNext(hks::ChunkHeader *);
    hks::ChunkHeader * getNext() const;
};

} // namespace hks
