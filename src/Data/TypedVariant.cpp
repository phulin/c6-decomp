#include "Data/TypedVariant.hpp"
#include "Data/TypedVariantManager.hpp"

#include <bit>
#include <cstring>
#include <new>
#include <stdexcept>
#include <utility>

// Linux XP2 RVA 0x28ead60
bool IsNullOrEmpty(const char* text) { return !text || !*text; }

namespace Data {
using Index = std::int32_t;
using Hash = std::uint32_t;

// Read the native payload representation even when a different union
// member was written. These conversions do not consult the array flags.
template<class T>
static T payload(const ArrayVariant& value) {
    T result;
    std::memcpy(&result, &value, sizeof(result));
    return result;
}

// Linux XP2 RVA 0x206f160
ArrayVariant::operator unsigned() const { return payload<unsigned>(*this); }

// Linux XP2 RVA 0x2724920
ArrayVariant::operator int() const { return payload<int>(*this); }

// Linux XP2 RVA 0x29fc1b0
ArrayVariant::operator bool() const { return payload<unsigned char>(*this) != 0; }

// Linux XP2 RVA 0x27249d0
ArrayVariant::operator const char*() const { return payload<const char*>(*this); }

// Linux XP2 RVA 0x2429580
TypedVariant::TypedVariant() {
    const VariantType tag;
    type = static_cast<std::uint16_t>(tag.m_type);
    modifiers = static_cast<std::uint16_t>(tag.m_modifiers);
}

// Linux XP2 RVA 0x28eab10
TypedVariant::operator const char16_t*() const {
    return IsArray() && GetType() == VariantValueType::dvt_char16
        ? payload<const char16_t*>(*this) : nullptr;
}

// Native vector payloads borrow their container. Serialized entries are
// separate simulator trees and must never be cast to vector objects.
// Linux XP2 RVA 0x28e5dd0
TypedVariant::operator const TypedVariantVector*() const {
    return GetType() == VariantValueType::dvt_TypedVariantVector && !entries
        ? payload<const TypedVariantVector*>(*this) : nullptr;
}

// Linux XP2 RVA 0x2c4f1c0
TypedVariant::operator TypedVariantVector*() {
    return const_cast<TypedVariantVector*>(static_cast<const TypedVariantVector*>(std::as_const(*this)));
}

// Linux XP2 RVA 0x2911060
TypedVariant::operator const TypedVariantVectorMap*() const {
    return GetType() == VariantValueType::dvt_TypedVariantVectorMap && !entries
        ? payload<const TypedVariantVectorMap*>(*this) : nullptr;
}

// Linux XP2 RVA 0x2911040
TypedVariant::operator TypedVariantVectorMap*() {
    return const_cast<TypedVariantVectorMap*>(static_cast<const TypedVariantVectorMap*>(std::as_const(*this)));
}

// Linux XP2 RVA 0x206f170
TypedVariant::TypedVariant(Index value) { Set(value); }

// Linux XP2 RVA 0x2c6dac0
TypedVariant::TypedVariant(Hash value) { Set(value); }

// Simulator records store owned payloads in bytes. Keep the native buffer
// pointer bound to the current string, including after short-string moves.
TypedVariant::TypedVariant(std::uint16_t tag, std::uint64_t word, Hash options,
                           std::shared_ptr<TypedVariantMap> nested, std::uint16_t mods,
                           Hash width, std::string data)
    : type(tag), entries(std::move(nested)), modifiers(mods), bytes(std::move(data)) {
    flags = options;
    element_size = width;
    bits = word;
    if (IsArray()) m_pBuffer = bytes.empty() ? reinterpret_cast<void*>(word) : bytes.data();
}

TypedVariant::TypedVariant(const TypedVariant& other)
    : ArrayVariant(other), type(other.type), entries(other.entries), modifiers(other.modifiers),
      bytes(other.bytes) {
    if (!bytes.empty()) m_pBuffer = bytes.data();
}

TypedVariant::TypedVariant(TypedVariant&& other) noexcept { *this = std::move(other); }

TypedVariant& TypedVariant::operator=(const TypedVariant& other) {
    if (&other != this) *this = TypedVariant(other);
    return *this;
}

TypedVariant& TypedVariant::operator=(TypedVariant&& other) noexcept {
    if (&other == this) return *this;
    ArrayVariant::operator=(other);
    type = other.type;
    modifiers = other.modifiers;
    entries = std::move(other.entries);
    bytes = std::move(other.bytes);
    if (!bytes.empty()) m_pBuffer = bytes.data();
    other.Clear();
    return *this;
}

// Linux XP2 RVA 0x206f150
const ArrayVariant& TypedVariant::GetValue() const { return *this; }

static bool integral_scalar(const TypedVariant& value) {
    if (value.flags & 0x20000000u) return false;
    switch (value.type) {
        case 1: case 5: case 3: case 2: case 21: case 20: return true;
        default: return false;
    }
}

// Linux XP2 RVA 0x206f0d0
Index TypedVariant::AsInt() const {
    return integral_scalar(*this) ? static_cast<Index>(GetValue()) : 0;
}

// Linux XP2 RVA 0x206f270
Hash TypedVariant::AsUnsigned() const {
    return integral_scalar(*this) ? static_cast<Hash>(GetValue()) : 0;
}

// Linux XP2 RVA 0x28e3e40
const TypedVariantMap* TypedVariant::AsMap() const {
    return type == 10 ? entries.get() : nullptr;
}

// Linux XP2 RVA 0x206fd60
void TypedVariant::Set(Index value) {
    type = 2;
    modifiers = 0;
    SetValue(value);
}

// Linux XP2 RVA 0x24295b0
void TypedVariant::Clear() {
    type = modifiers = 0;
    ClearValue();
}

// Linux XP2 RVA 0x243c600
void TypedVariant::ClearValue() {
    bits = 0;
    flags = element_size = 0;
    entries.reset();
    bytes.clear();
}

// Narrow native writes preserve the rest of the union even when the last
// active member was the array pointer.
static std::uint64_t payload_word(const TypedVariant& value) {
    // Local string addresses must never become simulator scalar bits.
    if (!value.bytes.empty()) return 0;
    std::uint64_t word;
    std::memcpy(&word, &value.GetValue(), sizeof(word));
    return word;
}

// Linux XP2 RVA 0x206fd70
void TypedVariant::SetValue(Index value) {
    const auto high = payload_word(*this) & 0xffffffff00000000ULL;
    ClearValue();
    bits = high | Hash(value);
}

// Linux XP2 RVA 0x28ec5b0
void TypedVariant::SetValue(Hash value) {
    const auto high = payload_word(*this) & 0xffffffff00000000ULL;
    ClearValue();
    bits = high | value;
}

// Linux XP2 RVA 0x28ec590
void TypedVariant::Set(Hash value) {
    type = 3;
    modifiers = 0;
    SetValue(value);
}

// Linux XP2 RVA 0x28ec5c0
void TypedVariant::SetValue(float value) {
    const auto high = payload_word(*this) & 0xffffffff00000000ULL;
    ClearValue();
    bits = high | std::bit_cast<Hash>(value);
}

// Linux XP2 RVA 0x28ec5a0
void TypedVariant::Set(float value) {
    type = 4;
    modifiers = 0;
    SetValue(value);
}

// Linux XP2 RVA 0x2d40380
void TypedVariant::SetValue(bool value) {
    const auto high = payload_word(*this) & ~std::uint64_t{0xff};
    ClearValue();
    bits = high | value;
}

// Linux XP2 RVA 0x2d40370
void TypedVariant::Set(bool value) {
    type = 1;
    modifiers = 0;
    SetValue(value);
}

// Linux XP2 RVA 0x2d4cf20
void TypedVariant::SetValue(std::int64_t value) {
    ClearValue();
    flags = 0x80000000;
    bits = std::uint64_t(value);
}

// Linux XP2 RVA 0x2d4cee0
void TypedVariant::Set(std::int64_t value) {
    type = 20;
    modifiers = 0;
    SetValue(value);
}

// Linux XP2 RVA 0x2d4cf40
void TypedVariant::SetValue(std::uint64_t value) {
    ClearValue();
    flags = 0x80000000;
    bits = value;
}

// Linux XP2 RVA 0x2d4cef0
void TypedVariant::Set(std::uint64_t value) {
    type = 21;
    modifiers = 0;
    SetValue(value);
}

// Linux XP2 RVA 0x2702f20
Hash TypedVariant::ValueCount() const { return flags & 0xffffff; }

// Linux XP2 RVA 0x2702d30
Hash TypedVariant::GetElementCount() const { return ValueCount(); }

// Linux XP2 RVA 0x2b59b70
Hash TypedVariant::ValueSize() const { return element_size; }

// Linux XP2 RVA 0x2b59620
Hash TypedVariant::GetElementSize() const { return ValueSize(); }

// Linux XP2 RVA 0x2d4d020
void TypedVariant::SetFlags(Hash options) {
    flags |= options & 0xff000000;
}

// The simulator owns a copy of the buffer. Reject counts overlapping the flags.
// Linux XP2 RVA 0x2d4d000
void TypedVariant::SetValue(Hash width, Hash count, std::string data, Hash options) {
    if (count > 0xffffff || std::uint64_t(width) * count != data.size())
        throw std::invalid_argument("invalid property buffer");
    ClearValue();
    element_size = width;
    flags = count;
    bytes = std::move(data);
    m_pBuffer = bytes.empty() ? nullptr : bytes.data();
    SetFlags(options | 0x20000000);
}

void TypedVariant::SetBorrowedBuffer(const void* data, Hash width, Hash count) {
    ClearValue();
    if (!data && count) return;
    m_pBuffer = count ? const_cast<void*>(data) : nullptr;
    element_size = width;
    flags = count | 0x20000000;
}

// Linux XP2 RVA 0x2d4cf60
void TypedVariant::SetValue(const char* value, Hash options) {
    if (!value || (flags & 0x01000000) || !*value) return;
    const auto count = std::strlen(value) + 1;
    if (count > 0xffffff) throw std::invalid_argument("property string too long");
    try {
        SetValue(1, Hash(count), std::string(value, count), options | 0x01000000);
    } catch (const std::bad_alloc&) {
        // The native buffer allocation failed. Preserve the prior value.
    }
}

// Linux XP2 RVA 0x2d4cf00
void TypedVariant::Set(const char* value) {
    type = 5;
    modifiers = 0;
    SetValue(value, 0);
}

// Linux XP2 RVA 0x26adbe0
const char* TypedVariant::AsString() const {
    return type == 5 ? GetAs<char>() : nullptr;
}

// Linux XP2 RVA 0x206fd30
bool TypedVariant::HasFlag(std::uint32_t mask) const { return (flags & mask) != 0; }

// Linux XP2 RVA 0x206fd10
bool TypedVariant::IsArray() const { return HasFlag(0x20000000); }

// Linux XP2 RVA 0x206fd20
static VariantValueType value_type(std::uint16_t type) { return VariantValueType(type); }

// Linux XP2 RVA 0x2724950
VariantValueType TypedVariant::GetType() const { return value_type(type); }

// Linux XP2 RVA 0x263d350
TypedVariant::operator bool() const {
    if (IsArray()) return false;
    switch (type) {
    case 1: case 5: return std::uint8_t(bits) != 0;
    case 2: case 3: return std::uint32_t(bits) != 0;
    case 20: case 21: return bits != 0;
    default: return false;
    }
}

// Linux XP2 RVA 0x265b060
TypedVariant::operator float() const {
    if (IsArray()) return 0;
    switch (type) {
    case 4: return std::bit_cast<float>(Hash(bits));
    case 1: case 5: case 3: return float(Hash(bits));
    case 2: return float(Index(bits));
    case 21: return float(bits);
    case 20: return float(std::int64_t(bits));
    default: return 0;
    }
}

// Linux XP2 RVA 0x2bd0c90
TypedVariant::operator std::uint64_t() const {
    if (!integral_scalar(*this)) return 0;
    return type == 20 || type == 21 ? bits : Hash(bits);
}

// Linux XP2 RVA 0x2d67060
TypedVariant::operator std::int64_t() const {
    if (!integral_scalar(*this)) return 0;
    return type == 20 || type == 21 ? std::int64_t(bits) : Index(bits);
}

// Linux XP2 RVA 0x28e5d10
TypedVariantMap* TypedVariant::AsMap() {
    return type == 10 ? entries.get() : nullptr;
}

// Linux XP2 RVA 0x27bde50
Hash TypedVariantMap::GetType() const { return 2; }

bool TypedVariant::operator==(const TypedVariant& other) const {
    return type == other.type && flags == other.flags &&
           (IsArray() ? (!bytes.empty() || m_pBuffer == other.m_pBuffer) : bits == other.bits) &&
           modifiers == other.modifiers && element_size == other.element_size && bytes == other.bytes &&
           (entries == other.entries || (entries && other.entries && *entries == *other.entries));
}

// Linux Civ6 VA 0x395ddd0
// Nested maps and buffers belong to the destination.
static TypedVariant copy_variant(const TypedVariant& value) {
    TypedVariant copy;
    if (value.entries || (value.flags & 0x54000000u)) {
        copy = value;
        if (value.entries) {
            copy.entries = std::make_shared<TypedVariantMap>();
            copy.entries->Copy(*value.entries);
        }
    } else {
        copy.type = value.type;
        if (value.IsArray()) {
            const auto size = std::size_t(value.GetElementSize()) * value.GetElementCount();
            std::string data;
            if (size && !value.GetAs<void>()) throw std::invalid_argument("missing property buffer");
            if (size) data.assign(value.GetAs<char>(), size);
            copy.SetValue(value.GetElementSize(), value.GetElementCount(), std::move(data),
                          size ? 0x01000000u : 0u);
        } else {
            copy.bits = value.bits;
            copy.SetFlags(value.flags & 0x80000000u);
        }
    }
    return copy;
}

// Linux Civ6 VA 0x3960980
// Copy before replacing a possibly aliased source.
TypedVariant* TypedVariantMap::SetVariant(VariantKey key, const TypedVariant& value) {
    auto copy = copy_variant(value);
    auto& slot = values[key];
    slot = std::move(copy);
    SignalKeyValueChanged(key, &slot);
    return &slot;
}

// Linux Civ6 VA 0x39612d0
// Null key filter and append=false.
void TypedVariantMap::Copy(const TypedVariantMap& source) {
    values.clear();
    for (const auto& [key, value] : source) values[key] = copy_variant(value);
    manager = source.manager;
}

// Linux Civ6 VA 0x39616d0
void TypedVariantMap::Copy(const TypedVariantVectorMap& source) {
    values.clear();
    for (const auto& [key, value] : source) values[key] = copy_variant(value);
    manager = const_cast<TypedVariantVectorMap&>(source).GetManager();
}

// Linux Civ6 VA 0x3961af0
void TypedVariantMap::MoveFrom(TypedVariantMap& source) {
    values.clear();
    for (auto& [key, value] : source) values[key] = std::move(value);
    manager = source.manager;
}

// Linux Civ6 VA 0x39662d0
void TypedVariantVectorMap::Copy(const TypedVariantVectorMap& source) {
    entries.clear();
    for (const auto& [key, value] : source) entries.push_back({key, copy_variant(value)});
    manager = source.manager;
}

// Linux Civ6 VA 0x3966570
void TypedVariantVectorMap::Copy(const TypedVariantMap& source) {
    entries.clear();
    for (const auto& [key, value] : source) entries.push_back({key, copy_variant(value)});
}

// Linux Civ6 VA 0x3966870
void TypedVariantVectorMap::Copy(const TypedVariantKeyedContainer& source) {
    if (source.GetType() == 2) Copy(static_cast<const TypedVariantMap&>(source));
    else if (source.GetType() == 3) Copy(static_cast<const TypedVariantVectorMap&>(source));
}

// Linux XP2 RVA 0x2d4b280
TypedVariantMap& TypedVariantMap::operator=(const TypedVariantVectorMap& source) {
    Copy(source);
    return *this;
}

// Linux XP2 RVA 0x270bb50
TypedVariantMap& TypedVariantMap::operator=(const TypedVariantMap& source) {
    Copy(source);
    return *this;
}

// Linux XP2 RVA 0x2693db0
TypedVariantMap& TypedVariantMap::operator=(TypedVariantMap&& source) {
    MoveFrom(source);
    return *this;
}

// Linux XP2 RVA 0x2911080
TypedVariantVectorMap& TypedVariantVectorMap::operator=(const TypedVariantVectorMap& source) {
    Copy(source);
    return *this;
}

// Linux XP2 RVA 0x2d2e740
TypedVariantVectorMap& TypedVariantVectorMap::operator=(const TypedVariantKeyedContainer& source) {
    Copy(source);
    return *this;
}

// Linux Civ6 VA 0x39643e0
Hash TypedVariantVector::GetType() const { return 4; }

// Linux XP2 RVA 0x28e5df0
Hash TypedVariantVector::GetSize() const { return Hash(entries.size()); }

TypedVariantKeyedContainer::TypedVariantKeyedContainer()
    : manager(TypedVariantManager::GetDefault()) {}

TypedVariantKeyedContainer::TypedVariantKeyedContainer(TypedVariantManager* owner) : manager(owner) {}

TypedVariantMap::TypedVariantMap(TypedVariantManager* owner) : TypedVariantKeyedContainer(owner) {}

TypedVariantVectorMap::TypedVariantVectorMap(TypedVariantManager* owner) : TypedVariantKeyedContainer(owner) {}

// Linux XP2 RVA 0x27bde40
TypedVariantManager* TypedVariantKeyedContainer::GetManager() { return manager; }

// Linux XP2 RVA 0x27754c0
Hash TypedVariantMap::GetSize() const { return Hash(values.size()); }

// Linux XP2 RVA 0x27248d0
TypedVariantMap::Tree::const_iterator TypedVariantMap::Begin() const { return values.begin(); }

// Linux XP2 RVA 0x27248f0
TypedVariantMap::Tree::const_iterator TypedVariantMap::End() const { return values.end(); }

// Linux XP2 RVA 0x28e8db0
TypedVariantMap::Tree::const_iterator TypedVariantMap::begin() const { return values.begin(); }

// Linux XP2 RVA 0x28e8dc0
TypedVariantMap::Tree::const_iterator TypedVariantMap::end() const { return values.end(); }

// Linux XP2 RVA 0x291b290
Hash TypedVariantVectorMap::GetSize() const { return Hash(entries.size()); }

// The remaining lookup and write calls are in the Linux Civ6 host.
// Linux Civ6 VA 0x395f3b0 and 0x395f410
const TypedVariant* TypedVariantMap::FindVariant(VariantKey key) const {
    const auto it = values.find(key);
    return it == values.end() ? nullptr : &it->second;
}

TypedVariant* TypedVariantMap::FindVariant(VariantKey key) {
    return const_cast<TypedVariant*>(std::as_const(*this).FindVariant(key));
}

// Linux Civ6 VA 0x3964da0 and 0x3964e10
const TypedVariant* TypedVariantVectorMap::FindVariant(VariantKey key) const {
    for (const auto& entry : entries)
        if (entry.m_key == key) return &entry.m_kVariant;
    return nullptr;
}

TypedVariant* TypedVariantVectorMap::FindVariant(VariantKey key) {
    return const_cast<TypedVariant*>(std::as_const(*this).FindVariant(key));
}

// Linux Civ6 VA 0x395f480 and 0x3964e80
const TypedVariant& TypedVariantKeyedContainer::GetVariant(VariantKey key) const {
    static const TypedVariant empty;
    const auto* value = FindVariant(key);
    return value ? *value : empty;
}

// Civ6 VA 0x395f690..0x395fe0e and 0x3964f60..0x39654c5.
// Same-type writes always replace the payload, but only changes signal.
template<class T>
TypedVariant* TypedVariantKeyedContainer::set_scalar(VariantKey key, T value, VariantValueType type) {
    auto* slot = FindVariant(key);
    bool changed = true;
    if (!slot) slot = &insert(key);
    else if (slot->GetType() == type) {
        if constexpr (std::is_same_v<T, Index>) changed = slot->AsInt() != value;
        else if constexpr (std::is_same_v<T, Hash>) changed = slot->AsUnsigned() != value;
        else changed = T(*slot) != value;
    }
    slot->Set(value);
    if (changed) SignalKeyValueChanged(key, slot);
    return slot;
}

TypedVariant* TypedVariantKeyedContainer::SetVariant(VariantKey key, bool value) {
    return set_scalar(key, value, VariantValueType::dvt_Bool);
}

TypedVariant* TypedVariantKeyedContainer::SetVariant(VariantKey key, Index value) {
    return set_scalar(key, value, VariantValueType::dvt_Int32);
}

TypedVariant* TypedVariantKeyedContainer::SetVariant(VariantKey key, Hash value) {
    return set_scalar(key, value, VariantValueType::dvt_UInt32);
}

TypedVariant* TypedVariantKeyedContainer::SetVariant(VariantKey key, float value) {
    return set_scalar(key, value, VariantValueType::dvt_Float);
}

// Linux Civ6 VA 0x39673c0
// Nested keyed values use the simulator's ordered map storage.
TypedVariant::operator const TypedVariantKeyedContainer*() const {
    if (type == 22 && !entries) return static_cast<const TypedVariantVectorMap*>(*this);
    return type == 10 || type == 22 ? entries.get() : nullptr;
}

TypedVariant* TypedVariantKeyedContainer::SetOwnedBuffer(VariantKey key, VariantValueType type,
                                                         const void* data, Hash width, Hash count) {
    return SetVariant(key, type, data, width, count, 0x01000000);
}

// Linux Civ6 VA 0x39606b0 and 0x3965a70
// Only bit 24 selects allocation. Sufficient owned storage retains its shape.
TypedVariant* TypedVariantKeyedContainer::SetVariant(VariantKey key, VariantValueType type,
                                                     const void* data, Hash width, Hash count, Hash options) {
    if (count > 0xffffff) throw std::invalid_argument("invalid property buffer");
    auto* slot = FindVariant(key);
    const bool fresh = !slot;
    const auto size = std::size_t(width) * count;
    if (fresh) slot = &insert(key);
    slot->type = static_cast<std::uint16_t>(type);
    slot->modifiers = 0;
    if (!(options & 0x01000000)) {
        slot->SetBorrowedBuffer(data, width, size ? count : 0);
    } else if (!size) {
        slot->SetValue(fresh ? width : 0, 0, {}, 0);
    } else if (slot->HasFlag(0x01000000) && slot->bytes.size() >= size) {
        if (data) std::memmove(slot->bytes.data(), data, size);
    } else {
        try {
            std::string buffer(size, '\0');
            if (data) std::memcpy(buffer.data(), data, size);
            slot->SetValue(width, count, std::move(buffer), 0x01000000);
        } catch (const std::bad_alloc&) {
            if (!fresh) return nullptr;
        }
    }
    SignalKeyValueChanged(key, slot);
    return slot;
}

// Linux Civ6 VA 0x3960590 and 0x3965950
TypedVariant* TypedVariantKeyedContainer::SetVariant(VariantKey key, const char* value) {
    const auto count = value && *value ? std::strlen(value) + 1 : 0;
    if (count > 0xffffff) throw std::invalid_argument("property string too long");
    return SetOwnedBuffer(key, VariantValueType::dvt_char8, value, 1, Hash(count));
}

// Linux Civ6 VA 0x3960cc0
bool TypedVariantMap::RemoveVariant(VariantKey key) {
    const auto it = values.find(key);
    if (it == values.end()) return false;
    it->second.Clear();
    values.erase(it);
    SignalKeyValueChanged(key, nullptr);
    return true;
}

// Linux Civ6 VA 0x3965e70
bool TypedVariantVectorMap::RemoveVariant(VariantKey key) {
    for (auto it = entries.begin(); it != entries.end(); ++it) {
        if (it->m_key != key) continue;
        it->m_kVariant.Clear();
        entries.erase(it);
        SignalKeyValueChanged(key, nullptr);
        return true;
    }
    return false;
}

void VariantContainer::SignalKeyValueChanged(VariantKey, const TypedVariant*) {}

// Linux Civ6 VA 0x3960e90
TypedVariant& TypedVariantKeyedContainer::CreateVariant(VariantKey key) {
    if (auto* current = FindVariant(key)) return *current;
    return insert(key);
}

TypedVariant& TypedVariantMap::insert(VariantKey key) { return values[key]; }

bool TypedVariantMap::operator==(const TypedVariantMap& other) const { return values == other.values; }

TypedVariantMap::TypedVariantMap(std::initializer_list<Tree::value_type> entries) : values(entries) {}

TypedVariantMap::Tree::iterator TypedVariantMap::begin() { return values.begin(); }

TypedVariantMap::Tree::iterator TypedVariantMap::end() { return values.end(); }

TypedVariantMap::Tree::size_type TypedVariantMap::size() const { return values.size(); }

bool TypedVariantMap::empty() const { return values.empty(); }

bool TypedVariantMap::contains(VariantKey key) const { return values.find(key) != values.end(); }

TypedVariantMap::Tree::const_iterator TypedVariantMap::find(VariantKey key) const { return values.find(key); }

TypedVariantMap::Tree::iterator TypedVariantMap::find(VariantKey key) { return values.find(key); }

TypedVariant& TypedVariantMap::operator[](VariantKey key) { return values[key]; }

TypedVariant& TypedVariantMap::at(VariantKey key) { return values.at(key); }

const TypedVariant& TypedVariantMap::at(VariantKey key) const { return values.at(key); }

eastl::pair<TypedVariantMap::Tree::iterator, bool> TypedVariantMap::try_emplace(VariantKey key) { return values.try_emplace(key); }

TypedVariantMap::Tree::size_type TypedVariantMap::erase(VariantKey key) { return values.erase(key); }

void TypedVariantMap::clear() { values.clear(); }

TypedVariant& TypedVariantVectorMap::insert(VariantKey key) {
    entries.push_back({key, {}});
    return entries.back().m_kVariant;
}

std::uint32_t TypedVariantVectorMap::GetType() const { return 3; }

eastl::vector<KeyedTypedVariant>::const_iterator TypedVariantVectorMap::begin() const { return entries.begin(); }

eastl::vector<KeyedTypedVariant>::const_iterator TypedVariantVectorMap::end() const { return entries.end(); }

} // namespace Data
