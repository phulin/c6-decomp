#include "Variant.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.parts/AutoVariableString.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantVector.hpp"
#include "Reconstruction/inc/Data/VariantManager.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantMap.hpp"
#include <cstring>

namespace Data {
namespace {

// Linux Civ6 VA 0x39673a0
const char* TypeName(VariantValueType type) {
    static const char* const names[] = {
        "None", "Bool", "Int", "UInt", "Float", "Char", "Char16", "GUID",
        "VariantMap", "VariantVector", "TypedVariantMap", "TypedVariantVector",
        "Coord2DInt16", "Coord2DInt32", "Coord2DFloat", "Coord3DInt16", "Coord3DInt32",
        "Coord3DFloat", "PairInt16", "PairInt32", "Int64", "UInt64"
    };
    const auto index = static_cast<unsigned>(type);
    return index < sizeof(names) / sizeof(*names) ? names[index] : "UndefinedType";
}

template<class T>
T Read(const void* bytes) {
    T value;
    std::memcpy(&value, bytes, sizeof(value));
    return value;
}

// Linux Civ6 VA 0x39677a0
void AppendElement(AutoVariableString& text, VariantValueType type, const void* bytes) {
    using T = VariantValueType;
    switch (type) {
    case T::dvt_None: text += "No Value"; break;
    case T::dvt_Bool: text += Read<bool>(bytes) ? "true" : "false"; break;
    case T::dvt_Int32: text.append_sprintf("%i", Read<int>(bytes)); break;
    case T::dvt_UInt32: text.append_sprintf("%u", Read<unsigned>(bytes)); break;
    case T::dvt_Float: text.append_sprintf("%f", Read<float>(bytes)); break;
    case T::dvt_char8: text += Read<char>(bytes); break;
    case T::dvt_UInt64: text.append_sprintf("%llu", Read<uint64>(bytes)); break;
    case T::dvt_TypedVariantMap:
        if (auto map = Read<TypedVariantMap*>(bytes)) text += map->toString();
        break;
    case T::dvt_TypedVariantVector:
        if (auto vector = Read<TypedVariantVector*>(bytes)) text += vector->toString();
        break;
    default: text += "Unparsed VarType"; break;
    }
}

void AppendArray(AutoVariableString& text, const ArrayVariant& value, VariantValueType type) {
    const auto count = value.GetElementCount();
    const auto size = value.GetElementSize();
    if (!count || !value.m_pBuffer) return;
    if (type == VariantValueType::dvt_char8 && size == 1) {
        text.append(value.m_pchBuffer, strnlen(value.m_pchBuffer, count));
        return;
    }
    for (unsigned i = 0; i < count; ++i)
        AppendElement(text, type, value.m_pchBuffer + i * size);
}

} // namespace

// Linux Civ6 VA 0x396b550, 0x39675a0
AutoVariableString TypedVariant::toString() const {
    AutoVariableString text(TypeName(GetType()));
    if (IsArray()) {
        text += '{';
        AppendArray(text, m_value, GetType());
        text += '}';
    } else {
        text += '(';
        AppendElement(text, GetType(), &m_value);
        text += ')';
    }
    return text;
}

// Linux Civ6 VA 0x3960fd0
AutoVariableString TypedVariantMap::toString() const {
    AutoVariableString text;
    for (auto it = variants.begin(); it != variants.end(); ++it) {
        const char* name = nullptr;
        if (manager) manager->FindKey(it->first, nullptr, &name);
        if (it != variants.begin()) text += ", ";
        if (name) text += name;
        else text.append_sprintf("Unknown Variant Key(%u)", it->first);
        text += '=';
        text += it->second.toString();
    }
    return text;
}

// Linux Civ6 VA 0x3969620, 0x39696a0
AutoVariableString VariantMap::toString() const {
    AutoVariableString text;
    for (const auto& entry : scalars) {
        const char* name = nullptr;
        const VariantType* type = nullptr;
        const auto& value = entry.second;
        if (!manager || !manager->FindKey(entry.first, &type, &name) || !name) {
            text.append_sprintf("Unknown Variant Key(%u), Int Value(%i), ", entry.first, value.m_iValue);
            continue;
        }
        using T = VariantValueType;
        switch (type->GetType()) {
        case T::dvt_None: text.append_sprintf("%s = No Value, ", name); break;
        case T::dvt_Bool: text.append_sprintf("%s = Bool(%s), ", name, value.m_bValue ? "True" : "False"); break;
        case T::dvt_Int32: text.append_sprintf("%s = Int(%i), ", name, value.m_iValue); break;
        case T::dvt_UInt32: text.append_sprintf("%s = UInt(%u), ", name, value.m_uiValue); break;
        case T::dvt_Float: text.append_sprintf("%s = Float(%f), ", name, value.m_fValue); break;
        case T::dvt_char8: text.append_sprintf("%s = Char(%c), ", name, value.m_iValue); break;
        case T::dvt_GUID: text.append_sprintf("%s = GUID(%u), ", name, value.m_uiValue); break;
        default: break;
        }
    }
    for (const auto& entry : arrays) {
        const char* name = nullptr;
        const VariantType* type = nullptr;
        if (!manager || !manager->FindKey(entry.first, &type, &name) || !name) {
            text.append_sprintf("Unknown Variant Key(%u), ", entry.first);
            continue;
        }
        text.append_sprintf("%s = %s(", name, TypeName(type->GetType()));
        AppendArray(text, entry.second, type->GetType());
        text += "), ";
    }
    if (text.size() > 0x807) text.resize(0x807);
    return text;
}

} // namespace Data

AutoVariableString& operator<<(AutoVariableString& text, const Data::TypedVariantMap& map) {
    text += map.toString();
    return text;
}

AutoVariableString& operator<<(AutoVariableString& text, const Data::VariantMap& map) {
    text += map.toString();
    return text;
}
