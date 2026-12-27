#pragma once

#include "Libraries.hpp"

struct lua_State;

#include "HksObject.hpp"
#include "hks/ChunkHeader.hpp"

namespace hks {

class UpValue : public hks::ChunkHeader {
public:
    HksObject m_storage;
    HksObject * loc;
    hks::UpValue * m_next;
    void close(lua_State *);
};

} // namespace hks
