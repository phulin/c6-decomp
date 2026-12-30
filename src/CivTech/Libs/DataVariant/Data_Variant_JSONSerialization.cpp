// The XP2 JSON serializers use RapidJSON's UTF-8 string buffer writer.
// Keep its release assertion settings local to this translation unit.
#ifndef NDEBUG
#define NDEBUG
#endif
#include "Host/Windows/rapidjson/document.h"
#include "Host/Windows/rapidjson/prettywriter.h"

namespace Data {

// The serializer table holds a constant UTF-8 name and its byte count.
struct VariantTypeName {
    const char* text;
    unsigned length;

    operator rapidjson::Value::StringRefType() const {
        return rapidjson::StringRef(text, length);
    }
};

} // namespace Data

namespace rapidjson {

template class Writer<StringBuffer>;
template class PrettyWriter<StringBuffer>;
template class GenericValue<UTF8<>>;
template class GenericDocument<UTF8<>>;
template bool Value::Accept<PrettyWriter<StringBuffer>>(PrettyWriter<StringBuffer>&) const;
template Value& Value::AddMember<int>(StringRefType, int, AllocatorType&);
template Value& Value::AddMember<bool>(StringRefType, bool, AllocatorType&);
template Value& Value::AddMember<::Data::VariantTypeName>(StringRefType, ::Data::VariantTypeName, AllocatorType&);

} // namespace rapidjson

#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include <cstring>
#include <cstdlib>
#include "CivTech/Libs/DataVariant/Data_Variant_JSONSerialization.h"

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

#include <new>
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

namespace Data::VariantJSON {
namespace {
const char source[] = R"(G:\BuildAgent\work\26d31e7d2eca7bbe\CivTech\Libs\DataVariant\Data_Variant_JSONSerialization.cpp)";
}

// Windows XP2 RVA 0x9a86b0, callback body 0x9a89d0
const Reader ReadTypedVariantMap = [](const Scalar& input, TypedVariant& result) {
    auto* map = new (Platform::GetMemBlockType(), source, 131, 1, 0) TypedVariantMap;
    result.Set(map, 0);
    return FromJSON(input, *map);
};

// Windows XP2 RVA 0x9a86c0, callback body 0x9a8a60
const Reader ReadTypedVariantVector = [](const Scalar& input, TypedVariant& result) {
    auto* vector = new (Platform::GetMemBlockType(), source, 146, 1, 0) TypedVariantVector;
    result.Set(vector, 0);
    return FromJSON(input, *vector);
};

// Windows XP2 RVA 0x9a84e0
JSONResult WriteTypedVariantMap(const TypedVariant& value, Scalar* result, void* pool, JSONOptions options, const TypedVariantManager* manager) {
    if (value.GetType() == VariantValueType::dvt_TypedVariantMap) {
        if (auto* map = value.GetValue().m_pkTypedVariantMap)
            return ToJSON(*map, result, *static_cast<Pool*>(pool), options, manager);
    }
    return JSONResult::Failed;
}

// Windows XP2 RVA 0x9a8560
JSONResult WriteTypedVariantVector(const TypedVariant& value, Scalar* result, void* pool, JSONOptions options, const TypedVariantManager* manager) {
    if (value.GetType() == VariantValueType::dvt_TypedVariantVector) {
        if (auto* vector = value.GetValue().m_pkTypedVariantVector)
            return ToJSON(*vector, *result, *static_cast<Pool*>(pool), options, manager);
    }
    return JSONResult::Failed;
}

Scalar::Scalar(Kind kind) {
    std::memset(this, 0, sizeof(*this));
    meta.flags = static_cast<unsigned short>(kind);
}

Scalar& Scalar::SetArray() {
    new (this) Scalar(Kind::Array);
    return *this;
}

Scalar& Scalar::Reserve(unsigned count, Pool& pool) {
    if (count > capacity) {
        auto* data = pool.Reallocate(Data(), capacity * sizeof(Scalar), count * sizeof(Scalar));
        SetData(data);
        capacity = count;
    }
    return *this;
}

Scalar& Scalar::Append(Scalar& value, Pool& pool) {
    if (size >= capacity)
        Reserve(capacity == 0 ? 16 : capacity + (capacity + 1) / 2, pool);
    auto& dest = Data()[size++];
    std::memcpy(&dest, &value, sizeof(Scalar));
    // VS2015 clears the source flags after copying the complete value.
    static_cast<volatile Scalar&>(value).meta.flags = 0;
    return *this;
}

// Windows XP2 RVA 0x9a9480
__declspec(noinline) JSONResult ToJSON(const TypedVariantVector& vector, Scalar& result, Pool& pool,
                                      JSONOptions options, const TypedVariantManager* manager) {
    auto status = JSONResult::Success;
    result.SetArray();
    result.Reserve(vector.GetSize(), pool);
    for (auto it = vector.begin(); it != vector.end(); ++it) {
        Scalar item;
        std::memset(&item, 0, sizeof(item));
        item.meta.flags = 0;
        const auto converted = ToJSON(*it, &item, pool, options, manager);
        if (converted != JSONResult::Failed) {
            result.Append(item, pool);
            if (converted == JSONResult::Partial) status = JSONResult::Partial;
        } else {
            status = JSONResult::Partial;
        }
    }
    return status;
}

} // namespace Data::VariantJSON

#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"

#include <cstdio>

namespace Data::VariantJSON {

// Windows XP2 RVA 0x70cbe0. Only the last allocation can grow in place.
void* Pool::Reallocate(void* data, size_t oldSize, size_t newSize) {
    if (!data) return Allocate(newSize);
    if (!newSize) return nullptr;
    oldSize = (oldSize + 7) & ~size_t(7);
    newSize = (newSize + 7) & ~size_t(7);
    if (oldSize >= newSize) return data;
    if (data == reinterpret_cast<char*>(head + 1) + head->used - oldSize &&
        head->used + (newSize - oldSize) <= head->capacity) {
        head->used += newSize - oldSize;
        return data;
    }
    void* result = Allocate(newSize);
    if (result && oldSize) std::memcpy(result, data, oldSize);
    return result;
}

namespace {
struct Serializer {
    VariantValueType type;
    const char* name;
    Writer write;
    Reader read;
};

// Windows XP2 initializer 0x9200. The other type slots have no callbacks.
const Serializer conversions[] = {
    {VariantValueType::dvt_Bool, "dvt_Bool", WriteBool, ReadBool},
    {VariantValueType::dvt_Int32, "dvt_Int32", WriteInt32, ReadInt32},
    {VariantValueType::dvt_UInt32, "dvt_UInt32", WriteUInt32, ReadUInt32},
    {VariantValueType::dvt_Float, "dvt_Float", WriteFloat, ReadFloat},
    {VariantValueType::dvt_char8, "dvt_char8", WriteUTF8, ReadUTF8},
    {VariantValueType::dvt_TypedVariantMap, "dvt_TypedVariantMap", WriteTypedVariantMap, ReadTypedVariantMap},
    {VariantValueType::dvt_TypedVariantVector, "dvt_TypedVariantVector", WriteTypedVariantVector, ReadTypedVariantVector},
    {VariantValueType::dvt_Int64, "dvt_Int64", WriteInt64, ReadInt64},
    {VariantValueType::dvt_UInt64, "dvt_UInt64", WriteUInt64, ReadUInt64},
};

const char* Text(const Scalar& s) {
    return s.meta.flags & 0x1000 ? reinterpret_cast<const char*>(&s)
                                 : reinterpret_cast<const char*>(s.Data());
}

const Scalar* Find(const Scalar& obj, const char* key) {
    auto* members = obj.Data();
    for (unsigned i = 0; i < obj.size; ++i)
        if (!std::strcmp(Text(members[2*i]), key)) return members + 2*i + 1;
    return nullptr;
}

void AddMember(Scalar& obj, const Scalar& key, const Scalar& value, Pool& pool) {
    if (obj.size >= obj.capacity) {
        const auto old = obj.capacity;
        obj.capacity = old ? old + (old + 1) / 2 : 16;
        obj.SetData(pool.Reallocate(obj.Data(), old * (2 * sizeof(Scalar)), obj.capacity * (2 * sizeof(Scalar))));
    }
    obj.Data()[2*obj.size] = key;
    obj.Data()[2*obj.size + 1] = value;
    ++obj.size;
}

Scalar Literal(const char* text) {
    Scalar s{};
    s.u = static_cast<unsigned>(std::strlen(text));
    s.meta.flags = 0x405;
    s.SetData(text);
    return s;
}

// Windows XP2 RVA 0x9a8c50
JSONResult FromJSON(const Scalar& input, TypedVariant& value) {
    const auto* type = Find(input, "type");
    const auto* data = Find(input, "value");
    if (!type || !data) return JSONResult::Failed;
    const auto* name = Text(*type);
    for (const auto& item : conversions)
        if (!std::strcmp(item.name, name)) return item.read(*data, value);
    return JSONResult::Failed;
}
} // namespace

// Windows XP2 RVA 0x9a8d50
JSONResult FromJSON(const Scalar& input, TypedVariantMap& map) {
    auto status = JSONResult::Success;
    for (auto* it = input.Data(); it != input.Data() + 2*input.size; it += 2) {
        unsigned key;
        if (std::sscanf(Text(*it), "%X", &key) == 1) {
            auto* item = map.CreateVariant(key, VariantValueType::dvt_None, VariantModifierType::dvt_NoModifiers);
            if (FromJSON(it[1], *item) == JSONResult::Failed) {
                map.RemoveVariant(key);
                status = JSONResult::Partial;
            }
        }
    }
    return status;
}

// Windows XP2 RVA 0x9a8e50
JSONResult FromJSON(const Scalar& input, TypedVariantVector& vector) {
    auto status = JSONResult::Success;
    for (auto* it = input.Data(); it != input.Data() + input.size; ++it) {
        auto* item = vector.AddVariant(0);
        const auto converted = FromJSON(*it, *item);
        if (converted == JSONResult::Failed) {
            vector.RemoveVariant(item);
            status = JSONResult::Partial;
        } else if (converted == JSONResult::Partial) status = JSONResult::Partial;
    }
    return status;
}

// Windows XP2 RVA 0x9a8f30
JSONResult ToJSON(const TypedVariant& value, Scalar* output, Pool& pool, JSONOptions options,
                  const TypedVariantManager* manager) {
    if (value.IsArray() && value.GetType() != VariantValueType::dvt_char8) return JSONResult::Failed;
    for (const auto& item : conversions) {
        if (item.type != value.GetType()) continue;
        Scalar data{};
        const auto status = item.write(value, &data, &pool, options, manager);
        if (status == JSONResult::Failed) return status;
        *output = Scalar{};
        output->meta.flags = 3;
        AddMember(*output, Literal("type"), Literal(item.name), pool);
        AddMember(*output, Literal("value"), data, pool);
        return status;
    }
    return JSONResult::Failed;
}

// Windows XP2 RVA 0x9a9120
JSONResult ToJSON(const TypedVariantMap& map, Scalar* output, Pool& pool, JSONOptions options,
                  const TypedVariantManager* manager) {
    *output = Scalar{};
    output->meta.flags = 3;
    auto status = JSONResult::Success;
    for (const auto& entry : map.GetMap()) {
        Scalar data{};
        const auto converted = ToJSON(entry.second, &data, pool, options, manager);
        if (converted != JSONResult::Failed) {
            const char* key = nullptr;
            if (static_cast<unsigned>(options) & static_cast<unsigned>(JSONOptions::WriteKeyNames)) {
                if (manager) manager->FindKey(entry.first, nullptr, &key);
                if (!key && map.GetManager()) map.GetManager()->FindKey(entry.first, nullptr, &key);
            }
            char hex[9];
            if (!key) {
                std::sprintf(hex, "%X", entry.first);
                key = hex;
            }
            Scalar name{};
            SetString(name, {key, static_cast<unsigned>(std::strlen(key))}, pool);
            AddMember(*output, name, data, pool);
        }
        if (converted != JSONResult::Success) status = JSONResult::Partial;
    }
    return status;
}

} // namespace Data::VariantJSON
