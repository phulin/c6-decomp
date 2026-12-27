#pragma once

#include "Libraries.hpp"

struct lua_State;

#include "hks/GenericChunkHeader.hpp"
#include "hksBool.hpp"
#include "hksSize.hpp"
#include "hksUint32.hpp"

namespace hks {

class InternString : public hks::GenericChunkHeader {
public:
    static const hksSize STATIC_BIT_MASK = 9223372036854775808ULL;
    static const hksSize COMPILER_BIT_MASK = 4611686018427387904;
protected:
    hksSize m_lengthbits;
    hksUint32 m_hash;
    char m_data[30];
public:
    static hks::InternString * getStringMemory(lua_State *, hksSize);
    hksSize getLength() const;
    hksBool isStatic() const;
    hksBool isCompilerTemp() const;
    void setCompilerTemp();
    void unSetCompilerTemp();
    void init(const hksSize, const hksUint32);
    void init(const hksSize, const hksUint32, const char *);
    hksSize getAllocatedSize() const;
    const char * getData() const;
    hksUint32 getHash() const;
    InternString(hksSize, hksUint32, const char *);
};

} // namespace hks
