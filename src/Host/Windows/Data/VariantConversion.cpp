#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/inc/Data/VariantJSON.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantVector.hpp"

#include <cstdio>
#include <cstring>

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
