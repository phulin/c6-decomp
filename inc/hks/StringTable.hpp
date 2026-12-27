#pragma once

#include "Libraries.hpp"

namespace hks { class InternString; }
namespace hks { class StringPinner; }
struct lua_State;

#include "hksBool.hpp"
#include "hksSize.hpp"
#include "hksUint32.hpp"

namespace hks {

class StringTable {
    hks::InternString ** m_data;
    hksUint32 m_count;
    hksUint32 m_mask;
public:
    hks::StringPinner * m_pinnedStrings;
    unsigned int removeItem(lua_State *, const unsigned int);
    hks::InternString * get(unsigned int) const;
private:
    int naturalPosition(unsigned int) const;
    hks::InternString * findItem(lua_State *, const char *, const hksSize, const unsigned int);
public:
    hks::InternString * internHashed(lua_State *, const char *, hksSize, hksUint32);
    hks::InternString * intern(lua_State *, const char *, hksSize);
    hks::InternString * const_intern_inplace(lua_State *, hks::InternString *, hksSize);
    hks::InternString * intern_inplace(lua_State *, hks::InternString *, hksSize);
    hks::InternString * internPinned(lua_State *, const char *, hksSize);
    void init(lua_State *, hksUint32);
    hks::StringPinner * pushPinnedStack(lua_State *);
    void popPinnedStack(lua_State *);
    void shutdown(lua_State *);
    hksSize profileDumpAllocations(lua_State *) const;
    hksUint32 getSize() const;
    hksUint32 getCount() const;
private:
    hksBool isEmptySlot(unsigned int) const;
    hks::InternString * real_intern_inplace(lua_State *, hks::InternString *, const char *, hksSize, hksUint32);
    void insert(hks::InternString *, const hksUint32);
    void grow(lua_State *);
};

} // namespace hks
