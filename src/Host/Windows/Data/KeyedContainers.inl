#pragma once

// The functions that Civ6's keyed container headers define inline.

#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantContainerTypes.hpp"


namespace Data {

// Linux Civ6 VA 0x3961fd0
inline TypedVariantKeyedContainer::TypedVariantKeyedContainer() {}

// Linux Civ6 VA 0x3971740
inline TypedVariantKeyedContainer::~TypedVariantKeyedContainer() {}

// Linux Civ6 VA 0x39624e0
inline TypedVariantManager* TypedVariantKeyedContainer::GetManager() {
    return static_cast<TypedVariantManager*>(manager);
}

// Civ6 exports only the mutable overload. Both return the same field.
inline const TypedVariantManager* TypedVariantKeyedContainer::GetManager() const {
    return static_cast<const TypedVariantManager*>(manager);
}

// Linux Civ6 VA 0x39624f0
inline TypedVariantManager* TypedVariantKeyedContainer::EditManager() const {
    return static_cast<TypedVariantManager*>(manager);
}

// Linux Civ6 VA 0x39624d0
inline VariantContainerTypes TypedVariantMap::GetType() const { return VariantContainerTypes::TYPED_VARIANT_MAP; }

// Linux Civ6 VA 0x3966de0
inline const eastl::map<unsigned int, TypedVariant>& TypedVariantMap::GetMap() const { return variants; }

// Linux Civ6 VA 0x3966df0
inline eastl::map<unsigned int, TypedVariant>& TypedVariantMap::EditMap() { return variants; }

// Linux Civ6 VA 0x3962500
inline TypedVariantMap& TypedVariantMap::operator=(const TypedVariantVectorMap& source) {
    Copy(source, nullptr, false);
    return *this;
}

// Linux Civ6 VA 0x3962520
inline TypedVariantMap& TypedVariantMap::operator=(TypedVariantVectorMap&& source) {
    MoveFrom(source, nullptr, false);
    return *this;
}

// Linux Civ6 VA 0x3962540
inline TypedVariantMap& TypedVariantMap::operator=(const TypedVariantKeyedContainer& source) {
    Copy(source, nullptr, false);
    return *this;
}

// Linux Civ6 VA 0x3962560
inline TypedVariantMap& TypedVariantMap::operator=(TypedVariantKeyedContainer&& source) {
    MoveFrom(source, nullptr, false);
    return *this;
}

// Linux Civ6 VA 0x3962440
inline const eastl::vector<KeyedTypedVariant>& TypedVariantVectorMap::GetMap() const { return entries; }

// Linux Civ6 VA 0x3962480
inline eastl::vector<KeyedTypedVariant>& TypedVariantVectorMap::EditMap() { return entries; }

// Linux Civ6 VA 0x3966e60
inline TypedVariantVectorMap& TypedVariantVectorMap::operator=(const TypedVariantMap& source) {
    Copy(source, nullptr, false);
    return *this;
}

// Linux Civ6 VA 0x3966e80
inline TypedVariantVectorMap& TypedVariantVectorMap::operator=(TypedVariantMap&& source) {
    MoveFrom(source, nullptr, false);
    return *this;
}

// Linux Civ6 VA 0x3966ec0
inline TypedVariantVectorMap& TypedVariantVectorMap::operator=(TypedVariantVectorMap&& source) {
    MoveFrom(source, nullptr, false);
    return *this;
}

// Linux Civ6 VA 0x3966f00
inline TypedVariantVectorMap& TypedVariantVectorMap::operator=(TypedVariantKeyedContainer&& source) {
    MoveFrom(source, nullptr, false);
    return *this;
}

inline TypedVariantMap& TypedVariantMap::operator=(const TypedVariantMap& source) {
    Copy(source, nullptr, false);
    return *this;
}

inline TypedVariantMap& TypedVariantMap::operator=(TypedVariantMap&& source) {
    MoveFrom(source, nullptr, false);
    return *this;
}

inline unsigned int TypedVariantVectorMap::GetSize() const { return entries.size(); }

inline TypedVariantVectorMap& TypedVariantVectorMap::operator=(const TypedVariantVectorMap& source) {
    Copy(source, nullptr, false);
    return *this;
}

inline TypedVariantVectorMap& TypedVariantVectorMap::operator=(const TypedVariantKeyedContainer& source) {
    Copy(source, nullptr, false);
    return *this;
}

} // namespace Data
