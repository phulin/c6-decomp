#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/Variant.hpp"
#include "Reconstruction/inc/Data/VariantContainer.hpp"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

#include "Reconstruction/inc/Data/VariantContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/Variant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.hpp"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include <EASTL/map.h>

namespace Serialization { class OStream; }

namespace Data {

// Civ6 VA 0x3968610 calls the exact map constructors at 0x396a720
// and 0x396a730. Member names and access are inferred.
class VariantMap : public VariantContainer {
public:
    VariantMap();
    VariantMap(VariantManager*);
    ~VariantMap() override;
    AutoVariableString toString() const;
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
    // Civ6 0x3968d20 and 0x3968d80 return a shared empty value for a missing key.
    const Variant& GetVariant(unsigned int) const;
    const ArrayVariant& GetArrayVariant(unsigned int) const;
    // Civ6 0x3968de0 to 0x3969410 return the stored value.
    Variant* SetVariant(unsigned int, bool);
    Variant* SetVariant(unsigned int, int);
    Variant* SetVariant(unsigned int, unsigned int);
    Variant* SetVariant(unsigned int, float);
    Variant* SetVariant(unsigned int, const Variant&);
    ArrayVariant* SetVariant(unsigned int, const char*);
    ArrayVariant* SetVariant(unsigned int, const char16_t*);
    ArrayVariant* SetVariant(unsigned int, const void*, unsigned int, unsigned int);
    ArrayVariant* SetVariant(unsigned int, const ArrayVariant&);
    bool RemoveVariant(unsigned int);

    // Civ6 0x3967ec0 iterates both maps.
    friend ::Serialization::OStream& operator<<(::Serialization::OStream&, const VariantMap&);

private:
    eastl::map<unsigned int, Variant> scalars;       // 0x28
    eastl::map<unsigned int, ArrayVariant> arrays;   // 0x58
};

C6_ASSERT(sizeof(VariantMap) == 0x88);

} // namespace Data
