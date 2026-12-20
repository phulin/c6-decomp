#pragma once

#include "Data/VariantContainer.hpp"
#include "Data/Variant.hpp"
#include "Data/ArrayVariant.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include <EASTL/map.h>

namespace Data {

// Civ6 VA 0x3968610 calls the exact map constructors at 0x396a720
// and 0x396a730. Member names and access are inferred.
class VariantMap : public VariantContainer {
public:
    VariantMap();
    VariantMap(VariantManager*);
    ~VariantMap() override;
    void Clear(::Types::ArrayMap<unsigned, bool, 128, 1, 0, Platform::StaticHeapAllocator>* filter);
    void Copy(const VariantMap& source,
              ::Types::ArrayMap<unsigned, bool, 128, 1, 0, Platform::StaticHeapAllocator>* filter);
    // XP2 declaration 0x26932d0
    VariantMap& operator=(const VariantMap&);
    VariantContainerTypes GetType() const override;
    void SetManager(VariantManager*) override;
    const Variant* FindVariant(unsigned int) const;
    Variant* FindVariant(unsigned int);
    const ArrayVariant* FindArrayVariant(unsigned int) const;
    ArrayVariant* FindArrayVariant(unsigned int);

private:
    eastl::map<unsigned int, Variant> scalars;       // 0x28
    eastl::map<unsigned int, ArrayVariant> arrays;   // 0x58
};

static_assert(sizeof(VariantMap) == 0x88);

} // namespace Data
