#pragma once

// The functions that Civ6's keyed container headers define inline.

#include "Data/TypedVariantKeyedContainer.hpp"
#include "Data/TypedVariantMap.hpp"
#include "Data/TypedVariantVectorMap.hpp"
#include "Data/VariantContainerTypes.hpp"

// KeyedContainers.cpp emits every function so that each one can be compared.
#ifndef DATA_INLINE
#define DATA_INLINE inline
#endif

namespace Data {

// Linux Civ6 VA 0x3961fd0
DATA_INLINE TypedVariantKeyedContainer::TypedVariantKeyedContainer() {}

// Linux Civ6 VA 0x3971740
DATA_INLINE TypedVariantKeyedContainer::~TypedVariantKeyedContainer() {}

// Linux Civ6 VA 0x39624e0
DATA_INLINE TypedVariantManager* TypedVariantKeyedContainer::GetManager() {
    return static_cast<TypedVariantManager*>(manager);
}

// Civ6 exports only the mutable overload. Both return the same field.
DATA_INLINE const TypedVariantManager* TypedVariantKeyedContainer::GetManager() const {
    return static_cast<const TypedVariantManager*>(manager);
}

// Linux Civ6 VA 0x39624f0
DATA_INLINE TypedVariantManager* TypedVariantKeyedContainer::EditManager() const {
    return static_cast<TypedVariantManager*>(manager);
}

// Linux Civ6 VA 0x39624d0
DATA_INLINE VariantContainerTypes TypedVariantMap::GetType() const { return VariantContainerTypes::TYPED_VARIANT_MAP; }

// Linux Civ6 VA 0x3966de0
DATA_INLINE const eastl::map<unsigned int, TypedVariant>& TypedVariantMap::GetMap() const { return variants; }

// Linux Civ6 VA 0x3966df0
DATA_INLINE eastl::map<unsigned int, TypedVariant>& TypedVariantMap::EditMap() { return variants; }

// Linux Civ6 VA 0x3962500
DATA_INLINE TypedVariantMap& TypedVariantMap::operator=(const TypedVariantVectorMap& source) {
    Copy(source, nullptr, false);
    return *this;
}

// Linux Civ6 VA 0x3962520
DATA_INLINE TypedVariantMap& TypedVariantMap::operator=(TypedVariantVectorMap&& source) {
    MoveFrom(source, nullptr, false);
    return *this;
}

// Linux Civ6 VA 0x3962540
DATA_INLINE TypedVariantMap& TypedVariantMap::operator=(const TypedVariantKeyedContainer& source) {
    Copy(source, nullptr, false);
    return *this;
}

// Linux Civ6 VA 0x3962560
DATA_INLINE TypedVariantMap& TypedVariantMap::operator=(TypedVariantKeyedContainer&& source) {
    MoveFrom(source, nullptr, false);
    return *this;
}

// Linux Civ6 VA 0x3966e50
DATA_INLINE VariantContainerTypes TypedVariantVectorMap::GetType() const {
    return VariantContainerTypes::TYPED_VARIANT_VECTOR_MAP;
}

// Linux Civ6 VA 0x3962440
DATA_INLINE const eastl::vector<KeyedTypedVariant>& TypedVariantVectorMap::GetMap() const { return entries; }

// Linux Civ6 VA 0x3962480
DATA_INLINE eastl::vector<KeyedTypedVariant>& TypedVariantVectorMap::EditMap() { return entries; }

// Linux Civ6 VA 0x3966e60
DATA_INLINE TypedVariantVectorMap& TypedVariantVectorMap::operator=(const TypedVariantMap& source) {
    Copy(source, nullptr, false);
    return *this;
}

// Linux Civ6 VA 0x3966e80
DATA_INLINE TypedVariantVectorMap& TypedVariantVectorMap::operator=(TypedVariantMap&& source) {
    MoveFrom(source, nullptr, false);
    return *this;
}

// Linux Civ6 VA 0x3966ec0
DATA_INLINE TypedVariantVectorMap& TypedVariantVectorMap::operator=(TypedVariantVectorMap&& source) {
    MoveFrom(source, nullptr, false);
    return *this;
}

// Linux Civ6 VA 0x3966f00
DATA_INLINE TypedVariantVectorMap& TypedVariantVectorMap::operator=(TypedVariantKeyedContainer&& source) {
    MoveFrom(source, nullptr, false);
    return *this;
}

} // namespace Data
