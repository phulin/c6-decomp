#pragma once

#include "Libraries.hpp"

#include "Data/TypedVariant.hpp"
#include "Data/VariantKey.hpp"
#include "uint.hpp"

namespace Data {

struct KeyedTypedVariant {
    ::Data::VariantKey m_key;
    ::Data::TypedVariant m_kVariant;
    KeyedTypedVariant();
    KeyedTypedVariant(::Data::VariantKey);
    KeyedTypedVariant(const ::Data::KeyedTypedVariant &);
    KeyedTypedVariant(::Data::KeyedTypedVariant &&);
    KeyedTypedVariant(::Data::VariantKey, const ::Data::TypedVariant &);
    ::Data::KeyedTypedVariant & operator=(::Data::KeyedTypedVariant &&);
    ::Data::KeyedTypedVariant & operator=(const ::Data::KeyedTypedVariant &);
};

} // namespace Data
