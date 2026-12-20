#pragma once

#include "XP2/Types.hpp"

#include <EASTL/map.h>
#include <EASTL/vector.h>
#include <concepts>
#include <string>
#include <vector>

bool IsNullOrEmpty(const char*);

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

enum class VariantModifierType : std::int16_t { dvt_NoModifiers = 0, dvt_Array = 1 };

struct VariantType {
    VariantValueType m_type = VariantValueType::dvt_None;
    VariantModifierType m_modifiers = VariantModifierType::dvt_NoModifiers;

    // Linux XP2 RVA 0x206fd40
    VariantType() = default;
};

template<unsigned MaxNameSize>
struct VariantKeyPair {
    VariantKey m_key{};
    char m_szKeyName[MaxNameSize]{};

    // Linux XP2 RVA 0x28ec3b0
    VariantKey GetKey() const { return m_key; }
};

template<unsigned ArraySize, unsigned MaxNameSize>
struct VariantKeyPairArray {
    using KeyPair = VariantKeyPair<MaxNameSize>;
    KeyPair m_keys[ArraySize]{};

    // Linux XP2 RVA 0x28ec3a0
    const KeyPair& operator[](unsigned index) const { return m_keys[index]; }
};

struct Variant;
class VariantMap;
class VariantVector;
class TypedVariantVector;

struct ArrayVariant {
    union {
        bool m_bValue;
        std::int32_t m_iValue;
        std::uint32_t m_uiValue;
        float m_fValue;
        std::int64_t m_ilValue;
        std::uint64_t m_uilValue;
        std::uint64_t bits = 0;
        void* m_pBuffer;
        char* m_pchBuffer;
        char16_t* m_pch16Buffer;
        Variant* m_pkVariantBuffer;
        VariantMap* m_pkVariantMap;
        TypedVariantMap* m_pkTypedVariantMap;
        VariantVector* m_pkVariantVector;
        TypedVariantVector* m_pkTypedVariantVector;
        TypedVariantVectorMap* m_pkTypedVariantVectorMap;
    };

    unsigned int element_size = 0;
    unsigned int flags = 0;

    // Linux XP2 RVA 0x206fd50
    ArrayVariant() = default;
    explicit operator unsigned() const;
    explicit operator int() const;
    explicit operator bool() const;
    explicit operator const char*() const;
};

// Typed variant and its ArrayVariant payload. Raw bytes include any terminator.
// The low 24 bits of flags hold the element count for array values.
struct TypedVariant : private ArrayVariant {
    using Hash = std::uint32_t;
    using Index = std::int32_t;
    std::uint16_t type = 0;
    using ArrayVariant::bits;
    using ArrayVariant::flags;
    using ArrayVariant::element_size;
    // Nested maps and ordered vector elements (dense zero-based indices for type 11).
    std::shared_ptr<TypedVariantMap> entries{};
    std::uint16_t modifiers = 0;
    std::string bytes{};

    TypedVariant();
    explicit TypedVariant(Index);
    explicit TypedVariant(Hash);
    // Raw simulator property records, including serialized arrays.
    TypedVariant(std::uint16_t tag, std::uint64_t word, Hash options = 0,
                 std::shared_ptr<TypedVariantMap> nested = {}, std::uint16_t mods = 0,
                 Hash width = 0, std::string data = {});
    TypedVariant(const TypedVariant&);
    TypedVariant(TypedVariant&&) noexcept;
    TypedVariant& operator=(const TypedVariant&);
    TypedVariant& operator=(TypedVariant&&) noexcept;

    [[nodiscard]] const ArrayVariant& GetValue() const;
    // Linux XP2 RVA 0x27ffcf0
    // Linux XP2 RVA 0x28e3d30
    // Linux XP2 RVA 0x28ec3c0
    // Linux XP2 RVA 0x2b59630
    // Linux XP2 RVA 0x2b59650
    // Linux XP2 RVA 0x2c6a540
    // Linux XP2 RVA 0x2702d10
    // Linux XP2 RVA 0x281c730
    template<class T> const T* GetAs() const {
        return IsArray() ? static_cast<const T*>(m_pBuffer) : nullptr;
    }
    // Linux XP2 RVA 0x2c72af0
    template<class T> T* GetAs() {
        return IsArray() ? static_cast<T*>(m_pBuffer) : nullptr;
    }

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
    void SetBorrowedBuffer(const void*, Hash width, Hash count);
    void SetFlags(Hash);
    [[nodiscard]] Hash ValueCount() const;
    [[nodiscard]] Hash ValueSize() const;

    [[nodiscard]] Index AsInt() const;
    [[nodiscard]] Hash AsUnsigned() const;
    explicit operator const char16_t*() const;
    explicit operator TypedVariantVector*();
    explicit operator const TypedVariantVector*() const;
    explicit operator TypedVariantVectorMap*();
    explicit operator const TypedVariantVectorMap*() const;
    // Restrict the recovered instantiation so generic buffer conversion cannot
    // bypass the tag checks on container and UTF-16 conversions.
    // Linux XP2 RVA 0x2c729e0
    template<class T> requires std::same_as<T, const char>
    explicit operator T*() { return GetAs<T>(); }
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
    virtual void SignalKeyValueChanged(VariantKey, const TypedVariant*);
};

class TypedVariantVector : public VariantContainer {
public:
    eastl::vector<TypedVariant> entries;
    std::uint32_t GetType() const override;
    std::uint32_t GetSize() const;
};

class TypedVariantKeyedContainer : public VariantContainer {
protected:
    TypedVariantManager* manager;
    TypedVariantKeyedContainer();
    explicit TypedVariantKeyedContainer(TypedVariantManager*);

public:
    virtual TypedVariantManager* GetManager();
    virtual std::uint32_t GetSize() const = 0;
    virtual const TypedVariant* FindVariant(VariantKey) const = 0;
    virtual TypedVariant* FindVariant(VariantKey) = 0;
    const TypedVariant& GetVariant(VariantKey) const;
    // Civ6 VA 0x3960e90, dvt_None and no modifiers. Existing values survive
    // until the converter recognizes a replacement. No change signal here.
    TypedVariant& CreateVariant(VariantKey key);
    virtual TypedVariant* SetVariant(VariantKey, bool);
    virtual TypedVariant* SetVariant(VariantKey, std::int32_t);
    virtual TypedVariant* SetVariant(VariantKey, std::uint32_t);
    virtual TypedVariant* SetVariant(VariantKey, float);
    virtual TypedVariant* SetVariant(VariantKey, const char*);
    virtual bool RemoveVariant(VariantKey) = 0;
    virtual TypedVariant* SetVariant(VariantKey, VariantValueType, const void*,
                                     std::uint32_t width, std::uint32_t count, std::uint32_t options);
    TypedVariant* SetOwnedBuffer(VariantKey, VariantValueType, const void*,
                                 std::uint32_t width, std::uint32_t count);

private:
    virtual TypedVariant& insert(VariantKey) = 0;
    template<class T> TypedVariant* set_scalar(VariantKey, T, VariantValueType);
};

class TypedVariantMap : public TypedVariantKeyedContainer {
    using Tree = eastl::map<VariantKey, TypedVariant>;
    Tree values;
    TypedVariant& insert(VariantKey key) override;

public:
    TypedVariantMap() = default;
    explicit TypedVariantMap(TypedVariantManager*);
    TypedVariantMap(const TypedVariantMap&) = default;
    TypedVariantMap(TypedVariantMap&&) = default;
    TypedVariantMap& operator=(const TypedVariantMap&);
    TypedVariantMap& operator=(const TypedVariantVectorMap&);
    TypedVariantMap& operator=(TypedVariantMap&&);
    bool operator==(const TypedVariantMap& other) const;
    using TypedVariantKeyedContainer::SetVariant;
    TypedVariant* SetVariant(VariantKey, const TypedVariant&);
    // Linux XP2 RVA 0x28e3c40
    // Linux XP2 RVA 0x28e3c90
    // Linux XP2 RVA 0x24233a0
    // Linux XP2 RVA 0x24233d0
    // Linux XP2 RVA 0x28698c0
    // Linux XP2 RVA 0x28698f0
    template<class T>
    TypedVariant* SetVariant(VariantKey key, const T& value, VariantValueType type, unsigned options) {
        return SetVariant(key, type, &value, sizeof(T), 1, options);
    }
    // Linux XP2 RVA 0x2d818b0
    // Linux XP2 RVA 0x2869920
    template<class T>
    TypedVariant* SetVariant(VariantKey key, const T* data, unsigned count, VariantValueType type, unsigned options) {
        return SetVariant(key, type, data, sizeof(T), count, options);
    }
    // Unfiltered replacement only.
    virtual void Copy(const TypedVariantMap&);
    virtual void Copy(const TypedVariantVectorMap&);
    virtual void MoveFrom(TypedVariantMap&);
    TypedVariantMap(std::initializer_list<Tree::value_type> entries);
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
    Tree::iterator begin();
    Tree::iterator end();
    Tree::size_type size() const;
    bool empty() const;
    bool contains(VariantKey key) const;
    Tree::const_iterator find(VariantKey key) const;
    Tree::iterator find(VariantKey key);
    TypedVariant& operator[](VariantKey key);
    TypedVariant& at(VariantKey key);
    const TypedVariant& at(VariantKey key) const;
    eastl::pair<Tree::iterator, bool> try_emplace(VariantKey key);
    Tree::size_type erase(VariantKey key);
    void clear();
};

struct KeyedTypedVariant {
    VariantKey m_key;
    TypedVariant m_kVariant;
};

class TypedVariantVectorMap : public TypedVariantKeyedContainer {
    eastl::vector<KeyedTypedVariant> entries;
    TypedVariant& insert(VariantKey key) override;

public:
    TypedVariantVectorMap() = default;
    explicit TypedVariantVectorMap(TypedVariantManager*);
    TypedVariantVectorMap(const TypedVariantVectorMap&) = default;
    TypedVariantVectorMap& operator=(const TypedVariantVectorMap&);
    TypedVariantVectorMap& operator=(const TypedVariantKeyedContainer&);
    virtual void Copy(const TypedVariantVectorMap&);
    virtual void Copy(const TypedVariantMap&);
    virtual void Copy(const TypedVariantKeyedContainer&);
    using TypedVariantKeyedContainer::SetVariant;
    // Linux XP2 RVA 0x291a370
    template<class T>
    TypedVariant* SetVariant(VariantKey key, const T& value, VariantValueType type, unsigned options) {
        return SetVariant(key, type, &value, sizeof(T), 1, options);
    }
    std::uint32_t GetType() const override;
    std::uint32_t GetSize() const override;
    const TypedVariant* FindVariant(VariantKey) const override;
    TypedVariant* FindVariant(VariantKey) override;
    bool RemoveVariant(VariantKey) override;
    eastl::vector<KeyedTypedVariant>::const_iterator begin() const;
    eastl::vector<KeyedTypedVariant>::const_iterator end() const;
};

} // namespace Data
