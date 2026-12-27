#pragma once

#include "Libraries.hpp"

#include "Data/VariantKey.hpp"
#include "Data/VariantType.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/PaletteAllocator.hpp"

#include "Data/VariantKey.hpp"
#include "Data/VariantType.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/PaletteAllocator.hpp"
#include <EASTL/map.h>

namespace Data {

struct ArrayVariant;

// Civ6 VA 0x395ec20 constructs the two EASTL maps and palette at
// +0x08, +0x38 and +0x68. VA 0x396a0b0 destroys them in reverse.
// Names and access are inferred. The virtual order follows 0x53b3d00.
// The three buffer operations return success in AL at 0x396a3ae,
// 0x396a479 and 0x396a4bf. Nonvirtual declarations are partial.
class VariantManager {
public:
    VariantManager();
    virtual ~VariantManager();
    virtual VariantKey CreateKey(const char*) const;
    virtual bool CreateArrayBuffer(unsigned int, unsigned int, ArrayVariant*);
    virtual bool ResizeArrayBuffer(unsigned int, unsigned int, ArrayVariant*);
    virtual bool FreeArrayBuffer(ArrayVariant*);

    static VariantKey DefaultKeyCreator(const char*);
    static void RegisterDefaultKeyCreator(VariantKey (*)(const char*));
    VariantKey RegisterKey(const char*);
    VariantKey RegisterKey(const char*, VariantValueType, VariantModifierType);
    void RegisterKey(VariantKey, VariantValueType, VariantModifierType);
    void RegisterKey(VariantKey, const char*, VariantValueType, VariantModifierType);
    bool FindKey(VariantKey, const VariantType**, const char**) const;
    void Clear();

private:
    eastl::map<unsigned int, VariantType> types;
    eastl::map<unsigned int, char*> names;
    String::PaletteAllocator<16384, Platform::StaticHeapAllocator<5, 0>> allocator;
};

static_assert(sizeof(VariantManager) == 0x80);

} // namespace Data

