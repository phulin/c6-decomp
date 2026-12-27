#pragma once

#include "Libraries.hpp"

struct HksObject;
namespace hks { struct HashTable; }
namespace hks { struct Method; }
namespace hks { class UpValue; }
struct hksInstruction;

#include "hks/ChunkHeader.hpp"
#include "hksByte.hpp"
#include "hksUshort16.hpp"

namespace hks {

struct HksClosure : public hks::ChunkHeader {
    struct MethodCache;
    hks::Method * m_method;
    hks::HashTable * m_env;
    hksByte m_mayHaveUpvalues;
    #pragma pack(push, 1)
    struct MethodCache {
        const HksObject * consts;
        const hksInstruction * inst;
        hksUshort16 m_numRegisters;
        hksByte m_flags;
        hksByte num_params;
    };
    #pragma pack(pop)
    hks::HksClosure::MethodCache m_cache;
    hks::UpValue * m_upvalues[1];
};

} // namespace hks
