#include "Reconstruction/inc/Data/VariantVector.hpp"

#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantContainerTypes.hpp"

namespace Data {

// Linux Civ6 VA 0x3969dd0
void VariantVector::Copy(const VariantVector& source) {
    Clear();
    for (auto entry = source.entries.begin(); entry != source.entries.end(); ++entry) entries.push_back(*entry);
}

// Linux Civ6 VA 0x3969e30
VariantVector::VariantVector() {}

// Linux Civ6 VA 0x396b5a0 0x396b5d0
VariantVector::~VariantVector() = default;

// Linux Civ6 VA 0x396b5f0
VariantContainerTypes VariantVector::GetType() const { return VariantContainerTypes::VARIANT_VECTOR; }

// Linux Civ6 VA 0x3969e70
void VariantVector::SetManager(VariantManager* value) { SetManager_Base(value); }

// Linux Civ6 VA 0x3969e80
Variant* VariantVector::AddVariant(bool value) {
    entries.push_back(Variant(value));
    return &entries.back();
}

// Linux Civ6 VA 0x3969ec0
Variant* VariantVector::AddVariant(int value) {
    entries.push_back(Variant(value));
    return &entries.back();
}

// Linux Civ6 VA 0x3969f00
Variant* VariantVector::AddVariant(unsigned int value) {
    entries.push_back(Variant(value));
    return &entries.back();
}

// Linux Civ6 VA 0x3969f40
Variant* VariantVector::AddVariant(float value) {
    entries.push_back(Variant(value));
    return &entries.back();
}

// Linux Civ6 VA 0x3969f80
Variant* VariantVector::AddVariant(unsigned int, const Variant& value) {
    entries.push_back(Variant(value));
    return &entries.back();
}

// Linux Civ6 VA 0x3969fb0
Variant* VariantVector::GetVariant(unsigned int index) {
    if (index < entries.size()) return &entries[index];
    return nullptr;
}

// Linux Civ6 VA 0x3969fe0
bool VariantVector::RemoveVariant(Variant* variant) {
    for (auto entry = entries.begin(); entry != entries.end(); ++entry) {
        if (entry == variant) {
            entries.erase(entry);
            return true;
        }
    }
    return false;
}

// Linux Civ6 VA 0x396a040
bool VariantVector::RemoveVariant(unsigned int index) {
    if (index < entries.size()) {
        for (auto entry = entries.begin(); entry != entries.end(); --index, ++entry) {
            if (index == 0) {
                entries.erase(entry);
                return true;
            }
        }
    }
    return false;
}

// Linux Civ6 VA 0x396a0a0
void VariantVector::Clear() { entries.clear(); }

} // namespace Data
