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

static_assert(sizeof(Variant) == 4 && sizeof(ArrayVariant) == 16);

// Civ6 VA 0x3968610 and 0x39687c0 construct and destroy two separate maps.
// Keep the native container bindings local to this map while the simulator's
// VariantContainer delegates signals to the host. No default manager is bound.
class VariantMap : public VariantContainer {
    VariantContainer* parent = nullptr;                 // 0x08
    std::shared_ptr<VariantChangedSignal> changed;       // 0x10
    VariantManager* manager = nullptr;                  // 0x20
    eastl::map<VariantKey, Variant> scalars;             // 0x28
    eastl::map<VariantKey, ArrayVariant> arrays;         // 0x58

public:
    std::uint32_t GetType() const override;
};

// XP2 FAutoVariable<Data::VariantMap, Owner> holds m_value at 0x10 of 0x98.
static_assert(sizeof(VariantMap) == 0x88);

} // namespace Data
