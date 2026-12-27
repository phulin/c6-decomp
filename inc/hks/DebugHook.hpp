#pragma once

#include "Libraries.hpp"

struct hksInstruction;

#include "hksInt32.hpp"
#include "lua_Hook.hpp"

namespace hks {

struct DebugHook {
    lua_Hook m_callback;
    hksInt32 m_mask;
    hksInt32 m_count;
    hksInt32 m_counter;
    bool m_inuse;
    const hksInstruction * m_prevPC;
};

} // namespace hks
