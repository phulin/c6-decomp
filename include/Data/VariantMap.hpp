#pragma once

#include "Data/TypedVariant.hpp"

#include <EASTL/map.h>
#include <cstdint>
#include <memory>

namespace Data {

class VariantChangedSignal;
class VariantManager;
class VariantMap;
class VariantVector;
class TypedVariantVector;

// Data_Variant.h:114 and :234. The pending attribute maps start empty.
// Array mutation and ownership of nested buffers and containers remain external.
struct Variant {
    union {
        bool m_bValue;
        std::int32_t m_iValue;
        std::uint32_t m_uiValue = 0;
        float m_fValue;
    };
};

struct ArrayVariant {
    union {
        bool m_bValue;
        std::int32_t m_iValue;
        std::uint32_t m_uiValue;
        float m_fValue;
        std::int64_t m_ilValue;
        std::uint64_t m_uilValue = 0;
        void* m_pBuffer;
        char* m_pchBuffer;
        char16_t* m_pch16Buffer;
        Variant* m_pkVariantBuffer;
        VariantMap* m_pkVariantMap;
        TypedVariantMap* m_pkTypedVariantMap;
        VariantVector* m_pkVariantVector;
        TypedVariantVector* m_pkTypedVariantVector;
        TypedVariantVectorMap* m_pkTypedVariantVectorMap;
    };

protected:
    unsigned int m_uiElementSize = 0;
    unsigned int m_uiElementCount = 0;
};

static_assert(sizeof(Variant) == 4 && sizeof(ArrayVariant) == 16);

// Civ6 0x3968610 and 0x39687c0 construct and destroy two separate maps.
// Keep the native container bindings local to this map while the simulator's
// VariantContainer delegates signals to the host. No default manager is bound.
class VariantMap : public VariantContainer {
    VariantContainer* parent = nullptr;                 // 0x08
    std::shared_ptr<VariantChangedSignal> changed;       // 0x10
    VariantManager* manager = nullptr;                  // 0x20
    eastl::map<VariantKey, Variant> scalars;             // 0x28
    eastl::map<VariantKey, ArrayVariant> arrays;         // 0x58

public:
    // Civ6 0x396b570
    std::uint32_t GetType() const override { return 0; }
};

// XP2 FAutoVariable<Data::VariantMap, Owner> holds m_value at 0x10 of 0x98.
static_assert(sizeof(VariantMap) == 0x88);

} // namespace Data
