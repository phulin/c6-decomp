#pragma once

#include "Data/TypedVariantKeyedContainer.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/VariantSerializationOptions.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include <EASTL/map.h>

namespace Serialization { class OStream; }

namespace Data {

class TypedVariantVectorMap;
enum class VariantValueType : short;

// Civ6 VA 0x395f070 constructs the base then calls the EASTL map
// constructor at 0x3961ff0. XP2 Data_Variant.h:1239,1305,1310 and
// the iterator and assignment DIEs supply the inline declarations.
// Virtual methods after RemoveVariant are still partial.
class TypedVariantMap : public TypedVariantKeyedContainer {
public:
    TypedVariantMap();
    TypedVariantMap(TypedVariantManager*);
    TypedVariantMap(const TypedVariantMap&);
    TypedVariantMap(TypedVariantMap&&);
    ~TypedVariantMap() override;
    // XP2 PLT 0x1eeaae0. Return type follows TypedVariant::Serialize.
    void Serialize(::Serialization::OStream&, VariantSerializationOptions) const;
    virtual void Clear(const ::Types::ArrayMap<unsigned, bool, 128, 1, 0, Platform::StaticHeapAllocator>* filter);
    // Imported at XP2 PLT 0x1e73580. Callers pass a null filter and false.
    void Copy(const TypedVariantMap& source,
              const ::Types::ArrayMap<unsigned, bool, 128, 1, 0, Platform::StaticHeapAllocator>* filter,
              bool flag);
    // XP2 declaration 0x27bde50
    VariantContainerTypes GetType() const override;
    void SetManager(VariantManager*) override;
    const TypedVariant* FindVariant(unsigned int) const override;
    TypedVariant* FindVariant(unsigned int) override;
    const TypedVariant& GetVariant(unsigned int) const override;
    const TypedVariant* GetVariantAtIndex(unsigned int, unsigned int*) const override;
    TypedVariant* GetVariantAtIndex(unsigned int, unsigned int*) override;
    TypedVariant* SetVariant(unsigned int, bool) override;
    TypedVariant* SetVariant(unsigned int, int) override;
    TypedVariant* SetVariant(unsigned int, unsigned int) override;
    TypedVariant* SetVariant(unsigned int, float) override;
    TypedVariant* SetVariant(unsigned int, long) override;
    TypedVariant* SetVariant(unsigned int, unsigned long) override;
    TypedVariant* SetVariant(unsigned int, char const*) override;
    TypedVariant* SetVariant(unsigned int, char16_t const*) override;
    TypedVariant* SetVariant(unsigned int, char16_t const*, unsigned int) override;
    TypedVariant* SetVariant(unsigned int, char const*, unsigned int) override;
    TypedVariant* SetVariant(unsigned int, unsigned char const*, unsigned int) override;
    TypedVariant* SetVariant(unsigned int, bool const*, unsigned int) override;
    TypedVariant* SetVariant(unsigned int, int const*, unsigned int) override;
    TypedVariant* SetVariant(unsigned int, unsigned int const*, unsigned int) override;
    TypedVariant* SetVariant(unsigned int, long const*, unsigned int) override;
    TypedVariant* SetVariant(unsigned int, unsigned long const*, unsigned int) override;
    TypedVariant* SetVariant(unsigned int, float const*, unsigned int) override;
    TypedVariant* SetVariant(unsigned int, VariantValueType, void const*, unsigned int, unsigned int, unsigned int) override;
    TypedVariant* SetVariant(unsigned int, TypedVariantMap*) override;
    TypedVariant* SetVariant(unsigned int, TypedVariantVector*) override;
    TypedVariant* SetVariant(unsigned int, TypedVariantVectorMap*) override;
    TypedVariant* SetVariant(unsigned int, VariantMap*) override;
    TypedVariant* SetVariant(unsigned int, TypedVariant const&) override;
    TypedVariant* SetVariant(unsigned int, TypedVariant&&) override;
    bool RemoveVariant(unsigned int) override;
    // XP2 declaration 0x24233a0
    // XP2 declaration 0x24233d0
    // XP2 declaration 0x28698c0
    // XP2 declaration 0x28698f0
    // XP2 declaration 0x28e3c40
    // XP2 declaration 0x28e3c90
    template<class T>
    TypedVariant* SetVariant(unsigned int key, const T& value, VariantValueType type, unsigned int flags);
    // XP2 declaration 0x2869920
    // XP2 declaration 0x2d818b0
    template<class T>
    TypedVariant* SetVariant(unsigned int key, const T* value, unsigned int count,
                             VariantValueType type, unsigned int flags);
    // XP2 declaration 0x270bb50
    virtual TypedVariantMap& operator=(const TypedVariantMap&);
    // XP2 declaration 0x2693db0
    virtual TypedVariantMap& operator=(TypedVariantMap&&);
    // XP2 declaration 0x2d4b280
    virtual TypedVariantMap& operator=(const TypedVariantVectorMap&);
    // XP2 declaration 0x27754c0
    virtual unsigned int GetSize() const;

    using const_iterator = eastl::map<unsigned int, TypedVariant>::const_iterator;
    // XP2 declaration 0x27248d0
    const_iterator Begin() const;
    // XP2 declaration 0x27248f0
    const_iterator End() const;
    // XP2 declaration 0x28e8db0
    const_iterator begin() const;
    // XP2 declaration 0x28e8dc0
    const_iterator end() const;

private:
    eastl::map<unsigned int, TypedVariant> variants; // 0x28, inferred name and access
};

static_assert(sizeof(TypedVariantMap) == 0x58);

} // namespace Data
