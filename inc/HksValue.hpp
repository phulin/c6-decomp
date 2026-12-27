#pragma once

#include "Libraries.hpp"

namespace hks { struct HashTable; }
namespace hks { struct HksClosure; }
namespace hks { class InternString; }
namespace hks { class StructInst; }
namespace hks { struct UserData; }
namespace hks { struct cclosure; }
struct lua_State;

#include "HksNativeValueAsInt.hpp"
#include "HksNumber.hpp"
#include "hksInt32.hpp"
#include "hksUint64.hpp"

union HksValue {
    hks::cclosure * cClosure;
    hks::HksClosure * closure;
    hks::UserData * userData;
    hks::HashTable * table;
    hks::StructInst * tstruct;
    hks::InternString * str;
    lua_State * thread;
    void * ptr;
    HksNumber number;
    HksNativeValueAsInt native;
    hksInt32 boolean;
};
