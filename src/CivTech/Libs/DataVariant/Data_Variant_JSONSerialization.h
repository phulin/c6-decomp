#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data {

enum class JSONResult : int { Success = 0, Partial = 1, Failed = 2, };

} // namespace Data

namespace Data {

enum class JSONOptions : int { None = 0, WriteKeyNames = 1, };

} // namespace Data

#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"

namespace Data::VariantJSON {

struct Pool;

// XP2 stores each JSON number in a 16-byte value. The flags also record
// which narrower numeric representations can hold that value.
struct Scalar {
    union {
        struct { uint32 size, capacity; };
        int32 i;
        uint32 u;
        int64 i64;
        uint64 u64;
        double number;
    };
    union Metadata {
        struct {
            unsigned char padding[6];
            unsigned short flags;
        };
        uint64 packed;
    } meta;

    Scalar() = default;
    enum class Kind : unsigned short { Object = 3, Array = 4 };
    explicit Scalar(Kind kind);
    Scalar& SetArray();
    Scalar& Reserve(unsigned count, Pool& pool);
    Scalar& Append(Scalar& value, Pool& pool);

    Scalar* Data() const { return reinterpret_cast<Scalar*>(meta.packed & 0xffffffffffffull); }
    void SetData(const void* p) {
        meta.packed = (meta.packed & 0xffff000000000000ull) | reinterpret_cast<uint64>(p);
    }
};
static_assert(sizeof(Scalar) == 16 && offsetof(Scalar, meta) + offsetof(Scalar::Metadata, flags) == 14, "XP2 value layout");

// The string representation shares its two high bytes with the flags.
// Up to 13 UTF-8 bytes plus a terminator fit inside the value.
struct StringRef {
    const char* text;
    uint32 length;
};

struct Pool {
    struct Chunk {
        size_t capacity;
        size_t used;
        Chunk* next;
    };
    struct Allocator {};
    Chunk* head;
    size_t chunkSize;
    void* userBuffer;
    Allocator* allocator;
    Allocator* ownedAllocator;

    bool AddChunk(size_t capacity);
    void* Allocate(size_t bytes);
    void* Reallocate(void* data, size_t oldSize, size_t newSize);
};

JSONResult ReadUTF8(const Scalar& value, TypedVariant& result);
JSONResult WriteUTF8(const TypedVariant& value, Scalar* result, void* pool, JSONOptions, const TypedVariantManager*);
void SetString(Scalar& value, const StringRef& s, Pool& pool);

JSONResult ReadBool(const Scalar& value, TypedVariant& result);
JSONResult ReadInt32(const Scalar& value, TypedVariant& result);
JSONResult ReadUInt32(const Scalar& value, TypedVariant& result);
JSONResult ReadInt64(const Scalar& value, TypedVariant& result);
JSONResult ReadUInt64(const Scalar& value, TypedVariant& result);
JSONResult ReadFloat(const Scalar& value, TypedVariant& result);
JSONResult WriteBool(const TypedVariant& value, Scalar* result, void*, JSONOptions, const TypedVariantManager*);
JSONResult WriteInt32(const TypedVariant& value, Scalar* result, void*, JSONOptions, const TypedVariantManager*);
JSONResult WriteUInt32(const TypedVariant& value, Scalar* result, void*, JSONOptions, const TypedVariantManager*);
using Writer = JSONResult (*)(const TypedVariant&, Scalar*, void*, JSONOptions, const TypedVariantManager*);
extern const Writer WriteInt64;
using Reader = JSONResult (*)(const Scalar&, TypedVariant&);
extern const Reader ReadTypedVariantMap;
extern const Reader ReadTypedVariantVector;
JSONResult WriteTypedVariantMap(const TypedVariant&, Scalar*, void*, JSONOptions, const TypedVariantManager*);
JSONResult WriteTypedVariantVector(const TypedVariant&, Scalar*, void*, JSONOptions, const TypedVariantManager*);
JSONResult FromJSON(const Scalar&, TypedVariantMap&);
JSONResult FromJSON(const Scalar&, TypedVariantVector&);
JSONResult ToJSON(const TypedVariant&, Scalar*, Pool&, JSONOptions, const TypedVariantManager*);
JSONResult ToJSON(const TypedVariantMap&, Scalar*, Pool&, JSONOptions, const TypedVariantManager*);
JSONResult ToJSON(const TypedVariantVector&, Scalar&, Pool&, JSONOptions, const TypedVariantManager*);
JSONResult WriteUInt64(const TypedVariant& value, Scalar* result, void*, JSONOptions, const TypedVariantManager*);
JSONResult WriteFloat(const TypedVariant& value, Scalar* result, void*, JSONOptions, const TypedVariantManager*);

} // namespace Data::VariantJSON
