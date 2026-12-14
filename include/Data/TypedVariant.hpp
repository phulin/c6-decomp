#pragma once

#include "XP2/Types.hpp"

#include <EASTL/map.h>
#include <EASTL/vector.h>
#include <string>
#include <vector>

namespace Data {

enum class VariantValueType : std::int16_t {
    dvt_None = 0,
    dvt_Bool = 1,
    dvt_Int32 = 2,
    dvt_UInt32 = 3,
    dvt_Float = 4,
    dvt_char8 = 5,
    dvt_char16 = 6,
    dvt_GUID = 7,
    dvt_VariantMap = 8,
    dvt_VariantVector = 9,
    dvt_TypedVariantMap = 10,
    dvt_TypedVariantVector = 11,
    dvt_Coord2DInt16 = 12,
    dvt_Coord2DInt32 = 13,
    dvt_Coord2DFloat = 14,
    dvt_Coord3DInt16 = 15,
    dvt_Coord3DInt32 = 16,
    dvt_Coord3DFloat = 17,
    dvt_PairInt16 = 18,
    dvt_PairInt32 = 19,
    dvt_Int64 = 20,
    dvt_UInt64 = 21,
    dvt_TypedVariantVectorMap = 22,
    dvt_DDSImage = 23,
    dvt_ZLibDDSImage = 24,
    dvt_MaxBaseTypes = 25,
    dvt_UserType = 1024,
};

// Typed variant and its ArrayVariant payload. Raw bytes include any terminator.
// The low 24 bits of flags hold the element count for array values.
struct TypedVariant {
    using Hash = std::uint32_t;
    using Index = std::int32_t;
    std::uint16_t type = 0;
    std::uint64_t bits = 0;
    Hash flags = 0;
    // Nested maps and ordered vector elements (dense zero-based indices for type 11).
    std::shared_ptr<TypedVariantMap> entries{};
    std::uint16_t modifiers = 0;
    Hash element_size = 0;
    std::string bytes{};

    bool operator==(const TypedVariant&) const;
    [[nodiscard]] const char* AsString() const;
    [[nodiscard]] Hash GetElementCount() const;
    [[nodiscard]] Hash GetElementSize() const;
    void Set(bool);
    void Set(Hash);
    void Set(float);
    void Set(std::int64_t);
    void Set(std::uint64_t);
    void Set(const char*);

    // Payload operations leave the type and modifiers alone.
    void ClearValue();
    void SetValue(bool);
    void SetValue(Index);
    void SetValue(Hash);
    void SetValue(float);
    void SetValue(std::int64_t);
    void SetValue(std::uint64_t);
    void SetValue(const char*, Hash options);
    void SetValue(Hash width, Hash count, std::string data, Hash options);
    void SetFlags(Hash);
    [[nodiscard]] Hash ValueCount() const;
    [[nodiscard]] Hash ValueSize() const;

    [[nodiscard]] Index AsInt() const;
    [[nodiscard]] Hash AsUnsigned() const;
    explicit operator const TypedVariantKeyedContainer*() const;
    [[nodiscard]] const TypedVariantMap* AsMap() const;
    void Set(Index value);
    void Clear();
    [[nodiscard]] bool HasFlag(Hash mask) const;
    [[nodiscard]] bool IsArray() const;
    [[nodiscard]] VariantValueType GetType() const;
    explicit operator bool() const;
    explicit operator float() const;
    explicit operator std::int64_t() const;
    explicit operator std::uint64_t() const;
    [[nodiscard]] TypedVariantMap* AsMap();
};

// Only the scalar, string and lookup surface used by simulation is recovered.
// The host supplies change handlers. A container with none has no side effects.
class VariantContainer {
public:
    virtual ~VariantContainer() = default;
    virtual std::uint32_t GetType() const = 0;
    virtual void SignalKeyValueChanged(VariantKey, const TypedVariant*) {}
};

class TypedVariantKeyedContainer : public VariantContainer {
public:
    virtual std::uint32_t GetSize() const = 0;
    virtual const TypedVariant* FindVariant(VariantKey) const = 0;
    virtual TypedVariant* FindVariant(VariantKey) = 0;
    const TypedVariant& GetVariant(VariantKey) const;
    // Civ6 0x3960e90, dvt_None and no modifiers. Existing values survive
    // until the converter recognizes a replacement. No change signal here.
    TypedVariant& CreateVariant(VariantKey key) {
        if (auto* current = FindVariant(key)) return *current;
        return insert(key);
    }
    virtual TypedVariant* SetVariant(VariantKey, bool);
    virtual TypedVariant* SetVariant(VariantKey, std::int32_t);
    virtual TypedVariant* SetVariant(VariantKey, std::uint32_t);
    virtual TypedVariant* SetVariant(VariantKey, float);
    virtual TypedVariant* SetVariant(VariantKey, const char*);
    virtual bool RemoveVariant(VariantKey) = 0;
    TypedVariant* SetOwnedBuffer(VariantKey, VariantValueType, const void*,
                                 std::uint32_t width, std::uint32_t count);

private:
    virtual TypedVariant& insert(VariantKey) = 0;
    template<class T> TypedVariant* set_scalar(VariantKey, T, VariantValueType);
};

class TypedVariantMap : public TypedVariantKeyedContainer {
    using Tree = eastl::map<VariantKey, TypedVariant>;
    Tree values;
    TypedVariant& insert(VariantKey key) override { return values[key]; }

public:
    TypedVariantMap() = default;
    bool operator==(const TypedVariantMap& other) const { return values == other.values; }
    using TypedVariantKeyedContainer::SetVariant;
    TypedVariant* SetVariant(VariantKey, const TypedVariant&);
    // Unfiltered replacement used by the XP2 unit event cache.
    void Copy(const TypedVariantMap& source);
    TypedVariantMap(std::initializer_list<Tree::value_type> entries) : values(entries) {}
    std::uint32_t GetType() const override;
    std::uint32_t GetSize() const override;
    const TypedVariant* FindVariant(VariantKey) const override;
    TypedVariant* FindVariant(VariantKey) override;
    bool RemoveVariant(VariantKey) override;
    Tree::const_iterator Begin() const;
    Tree::const_iterator End() const;
    Tree::const_iterator begin() const;
    Tree::const_iterator end() const;

    // Existing simulator code also edits the ordered entries directly.
    auto begin() { return values.begin(); }
    auto end() { return values.end(); }
    auto size() const { return values.size(); }
    bool empty() const { return values.empty(); }
    bool contains(VariantKey key) const { return values.find(key) != values.end(); }
    auto find(VariantKey key) const { return values.find(key); }
    auto find(VariantKey key) { return values.find(key); }
    auto& operator[](VariantKey key) { return values[key]; }
    auto& at(VariantKey key) { return values.at(key); }
    const auto& at(VariantKey key) const { return values.at(key); }
    auto try_emplace(VariantKey key) { return values.try_emplace(key); }
    auto erase(VariantKey key) { return values.erase(key); }
    void clear() { values.clear(); }
};

struct KeyedTypedVariant {
    VariantKey m_key;
    TypedVariant m_kVariant;
};

class TypedVariantVectorMap : public TypedVariantKeyedContainer {
    eastl::vector<KeyedTypedVariant> entries;
    TypedVariant& insert(VariantKey key) override {
        entries.push_back({key, {}});
        return entries.back().m_kVariant;
    }

public:
    std::uint32_t GetType() const override { return 3; }
    std::uint32_t GetSize() const override;
    const TypedVariant* FindVariant(VariantKey) const override;
    TypedVariant* FindVariant(VariantKey) override;
    bool RemoveVariant(VariantKey) override;
    auto begin() const { return entries.begin(); }
    auto end() const { return entries.end(); }
};

} // namespace Data
