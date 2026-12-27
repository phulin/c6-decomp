#pragma once

#include "Libraries.hpp"

namespace hks { struct HksGlobal; }
namespace hks { class InternString; }
namespace hks { class UpValue; }

#include "HksError.hpp"
#include "HksObject.hpp"
#include "hks/ApiStack.hpp"
#include "hks/CallStack.hpp"
#include "hks/ChunkHeader.hpp"
#include "hks/DebugHook.hpp"
#include "hks/ErrorHandler.hpp"
#include "hksInt32.hpp"

struct lua_State : public hks::ChunkHeader {
    enum Status { NEW = 1, RUNNING = 2, YIELDED = 3, DEAD_ERROR = 4, };
    hks::HksGlobal * m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
    hks::UpValue * pending;
    HksObject globals;
    HksObject m_cEnv;
    hks::ErrorHandler m_callsites;
    hksInt32 m_numberOfCCalls;
    void * m_context;
    hks::InternString * m_name;
    lua_State * m_next;
    lua_State * m_nextStateStack;
    lua_State::Status m_status;
    HksError m_error;
    hks::DebugHook m_debugHook;
};
