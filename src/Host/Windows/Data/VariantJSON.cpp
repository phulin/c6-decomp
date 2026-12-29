#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include <cstring>
#include <cstdlib>
#include "Reconstruction/inc/Data/VariantJSON.hpp"

namespace Data {
inline void TypedVariant::Set(const char* value) {
    m_type.m_type = VariantValueType::dvt_char8;
    m_type.m_modifiers = VariantModifierType::dvt_NoModifiers;
    m_value.Set(value, 0);
}
}

namespace Data::VariantJSON {
namespace {
enum : unsigned short {
    FalseValue = 9, TrueValue = 10, Number = 0x16,
    Int = 0x20, Uint = 0x40, Long = 0x80, Ulong = 0x100, Double = 0x200
};

// The 32-bit conversions accept the low word of either 64-bit type.
uint32 LowWord(const TypedVariant& value) {
    if (!value.IsArray()) {
        const auto type = value.GetType();
        if (type == VariantValueType::dvt_Bool || type == VariantValueType::dvt_char8 ||
            type == VariantValueType::dvt_UInt32 || type == VariantValueType::dvt_Int32 ||
            type == VariantValueType::dvt_UInt64 || type == VariantValueType::dvt_Int64)
            return value.GetValue().m_uiValue;
    }
    return 0;
}

bool Truth(const TypedVariant& value) {
    if (!value.IsArray()) {
        const auto type = value.GetType();
        if (type == VariantValueType::dvt_Bool || type == VariantValueType::dvt_char8)
            return value.GetValue().m_bValue;
        if (type == VariantValueType::dvt_UInt32 || type == VariantValueType::dvt_Int32)
            return value.GetValue().m_iValue != 0;
        if (type == VariantValueType::dvt_UInt64 || type == VariantValueType::dvt_Int64)
            return value.GetValue().m_ilValue != 0;
    }
    return false;
}
}

// Windows XP2 RVA 0x9a8790
JSONResult ReadBool(const Scalar& value, TypedVariant& result) {
    result.Set(value.meta.flags == TrueValue);
    return JSONResult::Success;
}

// Windows XP2 RVA 0x9a86d0
JSONResult ReadInt32(const Scalar& value, TypedVariant& result) {
    result.Set(value.i);
    return JSONResult::Success;
}

// Windows XP2 RVA 0x9a8500
JSONResult ReadUInt32(const Scalar& value, TypedVariant& result) {
    result.Set(value.u);
    return JSONResult::Success;
}

// Windows XP2 RVA 0x9a8800
JSONResult ReadInt64(const Scalar& value, TypedVariant& result) {
    result.Set(value.i64);
    return JSONResult::Success;
}

// Windows XP2 RVA 0x9a8770
JSONResult ReadUInt64(const Scalar& value, TypedVariant& result) {
    result.Set(value.u64);
    return JSONResult::Success;
}

// Windows XP2 RVA 0x9a85b0
JSONResult ReadFloat(const Scalar& value, TypedVariant& result) {
    double x;
    if (value.meta.flags & Double) x = value.number;
    else if (value.meta.flags & Int) x = value.i;
    else if (value.meta.flags & Uint) x = value.u;
    else if (value.meta.flags & Long) x = static_cast<double>(value.i64);
    else x = static_cast<double>(value.u64);
    result.Set(static_cast<float>(x));
    return JSONResult::Success;
}

// Windows XP2 RVA 0x9a8470
JSONResult WriteBool(const TypedVariant& value, Scalar* result, void*, JSONOptions, const TypedVariantManager*) {
    const bool x = Truth(value);
    if (result) {
        std::memset(result, 0, sizeof(*result));
        result->meta.flags = x ? TrueValue : FalseValue;
    }
    return JSONResult::Success;
}

// Windows XP2 RVA 0x9a8420
JSONResult WriteInt32(const TypedVariant& value, Scalar* result, void*, JSONOptions, const TypedVariantManager*) {
    const int32 x = static_cast<int32>(LowWord(value));
    if (result) {
        std::memset(&result->meta, 0, sizeof(result->meta));
        result->i64 = x;
        result->meta.flags = Number | Int | Long | (x >= 0 ? Uint | Ulong : 0);
    }
    return JSONResult::Success;
}

// Windows XP2 RVA 0x9a8660
JSONResult WriteUInt32(const TypedVariant& value, Scalar* result, void*, JSONOptions, const TypedVariantManager*) {
    const uint32 x = LowWord(value);
    if (result) {
        std::memset(&result->meta, 0, sizeof(result->meta));
        result->u64 = x;
        // Map the inverse sign bit to the signed 32-bit compatibility flag.
        result->meta.flags = Number | Uint | Long | Ulong | (~(x >> 26) & Int);
    }
    return JSONResult::Success;
}

// Windows XP2 callback 0x9a8580 dispatches to 0x9a8930.
const Writer WriteInt64 = [](const TypedVariant& value, Scalar* result, void*, JSONOptions, const TypedVariantManager*) {
    const int64 x = static_cast<int64>(value);
    if (result) {
        std::memset(&result->meta, 0, sizeof(result->meta));
        result->i64 = x;
        result->meta.flags = Number | Long;
        if (x >= 0) {
            result->meta.flags |= Ulong;
            if (!(x & ~uint64(UINT32_MAX))) result->meta.flags |= Uint;
            if (!(x & ~uint64(INT32_MAX))) result->meta.flags |= Int;
        } else if (x >= INT32_MIN) {
            result->meta.flags |= Int;
        }
    }
    return JSONResult::Success;
};

// Windows XP2 RVA 0x9a86f0
JSONResult WriteUInt64(const TypedVariant& value, Scalar* result, void*, JSONOptions, const TypedVariantManager*) {
    const uint64 x = static_cast<uint64>(value);
    if (result) {
        std::memset(&result->meta, 0, sizeof(result->meta));
        result->u64 = x;
        result->meta.flags = Number | Ulong;
        if (static_cast<int64>(x) >= 0) result->meta.flags |= Long;
        if (!(x & ~uint64(UINT32_MAX))) result->meta.flags |= Uint;
        if (!(x & ~uint64(INT32_MAX))) result->meta.flags |= Int;
    }
    return JSONResult::Success;
}

// Windows XP2 RVA 0x9a8620
JSONResult WriteFloat(const TypedVariant& value, Scalar* result, void*, JSONOptions, const TypedVariantManager*) {
    const double x = static_cast<float>(value);
    if (result) {
        std::memset(&result->meta, 0, sizeof(result->meta));
        result->number = x;
        result->meta.flags = Number | Double;
    }
    return JSONResult::Success;
}

// Shared by the auxiliary JSON readers and the variant serializer.
// Windows XP2 RVA 0x614520
bool Pool::AddChunk(size_t capacity) {
    if (!allocator) ownedAllocator = allocator = new Allocator;
    const size_t bytes = sizeof(Chunk) + capacity;
    auto* chunk = bytes ? static_cast<Chunk*>(std::malloc(bytes)) : nullptr;
    if (!chunk) return false;
    chunk->capacity = capacity;
    chunk->used = 0;
    chunk->next = head;
    head = chunk;
    return true;
}

// Windows XP2 RVA 0x614db0
void* Pool::Allocate(size_t bytes) {
    if (!bytes) return nullptr;
    bytes = (bytes + 7) & ~size_t(7);
    if (!head || head->used + bytes > head->capacity) {
        if (!AddChunk(chunkSize > bytes ? chunkSize : bytes)) return nullptr;
    }
    auto* p = reinterpret_cast<char*>(head + 1) + head->used;
    head->used += bytes;
    return p;
}

// Windows XP2 RVA 0x6153e0
__declspec(noinline) void SetString(Scalar& value, const StringRef& s, Pool& pool) {
    char* buffer;
    if (s.length <= 13) {
        value.meta.flags = 0x1c05;
        buffer = reinterpret_cast<char*>(&value);
        buffer[13] = static_cast<char>(13 - s.length);
    } else {
        value.meta.flags = 0x0c05;
        value.u = s.length;
        buffer = static_cast<char*>(pool.Allocate(s.length + 1));
        value.meta.packed = (value.meta.packed & 0xffff000000000000ull) | reinterpret_cast<uint64>(buffer);
    }
    std::memcpy(buffer, s.text, s.length);
    buffer[s.length] = 0;
}

// Windows XP2 RVA 0x9a8520
JSONResult ReadUTF8(const Scalar& value, TypedVariant& result) {
    const auto* text = value.meta.flags & 0x1000 ? reinterpret_cast<const char*>(&value)
        : reinterpret_cast<const char*>(value.meta.packed & 0xffffffffffffull);
    result.Set(text);
    return JSONResult::Success;
}

// Windows XP2 RVA 0x9a87b0
JSONResult WriteUTF8(const TypedVariant& value, Scalar* result, void* pool, JSONOptions, const TypedVariantManager*) {
    const char* text = value.GetValue().m_pchBuffer;
    if (!text) text = "";
    const char* end = text;
    while (*end) ++end;
    SetString(*result, {text, static_cast<uint32>(end - text)}, *static_cast<Pool*>(pool));
    return JSONResult::Success;
}

} // namespace Data::VariantJSON
