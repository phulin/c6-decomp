#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "Reconstruction/inc/Data/VariantContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantSerializationOptions.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValueType.hpp"

#include "Reconstruction/inc/Data/VariantContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantSerializationOptions.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValueType.hpp"
#include <EASTL/vector.h>

class AutoVariableString;
namespace Serialization { class IStream; class OStream; }

namespace Data {

// Civ6 0x3963db0 checks the index against the vector at +0x28 and
// returns a pointer to the entry, or null when the index is out of range.
class TypedVariantVector : public VariantContainer {
public:
    // Civ6 0x39634c0 initializes the host container and vector.
    TypedVariantVector();
    TypedVariantVector(TypedVariantManager*);
    ~TypedVariantVector() override;
    VariantContainerTypes GetType() const override;
    void SetManager(VariantManager*) override;
    // Civ6 0x39643f0 and 0x3964400. Callers use the typed manager directly.
    TypedVariantManager* GetManager() override;
    const TypedVariantManager* GetManager() const override;
    // XP2 declaration 0x28e5df0
    unsigned int GetSize() const;
    const TypedVariant* begin() const { return entries.begin(); }
    const TypedVariant* end() const { return entries.end(); }
    // Civ6 0x3963660 to 0x3963a90 append a variant and return the last entry.
    TypedVariant* AddVariant(bool);
    TypedVariant* AddVariant(int);
    TypedVariant* AddVariant(unsigned int);
    TypedVariant* AddVariant(float);
    // Civ6 0x39637a0 forwards UTF-8 strings to the typed overload.
    TypedVariant* AddVariant(const char*);
    TypedVariant* AddVariant(const char16_t*);
    TypedVariant* AddVariant(const bool*, unsigned int);
    TypedVariant* AddVariant(const int*, unsigned int);
    TypedVariant* AddVariant(const unsigned int*, unsigned int);
    TypedVariant* AddVariant(const float*, unsigned int);
    TypedVariant* AddVariant(const TypedVariant&);
    TypedVariant* AddVariant(TypedVariant&&);
    TypedVariant* AddVariant(VariantValueType, const void*, unsigned int, unsigned int);
    TypedVariant* AddVariantType(VariantValueType);
    TypedVariant* InsertVariant(unsigned int, const TypedVariant&);
    TypedVariant* InsertVariantType(unsigned int, VariantValueType);
    TypedVariant* GetVariant(unsigned int);
    const TypedVariant* GetVariant(unsigned int) const;
    bool RemoveVariant(TypedVariant*);
    bool RemoveVariant(unsigned int);
    void Clear();
    void Copy(const TypedVariantVector&);
    void MoveFrom(TypedVariantVector&, bool);
    TypedVariantVector& operator=(const TypedVariantVector&);
    AutoVariableString toString() const;
    void Serialize(::Serialization::OStream&, VariantSerializationOptions) const;
    void Unserialize(::Serialization::IStream&, TypedVariantManager*);

private:
    // Civ6 0x3963e50
    void Clear(TypedVariant&);
    eastl::vector<TypedVariant> entries;
};

} // namespace Data
