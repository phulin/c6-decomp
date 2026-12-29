#include "Variant.inl"
#include <cstring>
#include <new>
#include "Reconstruction/inc/Data/VariantJSON.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantVector.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"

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
    value.meta.flags = 0;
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
