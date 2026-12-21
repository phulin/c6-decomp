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
// Only a subset of keyed methods is recovered, so the later virtuals
// below do not have their native slot numbers.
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
    virtual const TypedVariant* FindVariant(unsigned int) const;
    virtual TypedVariant* FindVariant(unsigned int);
    // XP2 PLT 0x1e81e60. GetVariant returns a reference even on a miss.
    virtual const TypedVariant& GetVariant(unsigned int) const;
    // Imported Civ6 overloads. The result type follows the XP2 setters below.
    virtual TypedVariant* SetVariant(unsigned int key, bool);
    virtual TypedVariant* SetVariant(unsigned int key, int);
    virtual TypedVariant* SetVariant(unsigned int key, unsigned int);
    TypedVariant* SetVariant(unsigned int key, float);
    virtual TypedVariant* SetVariant(unsigned int key, const char*);
    TypedVariant* SetVariant(unsigned int key, const TypedVariant&);
    TypedVariant* SetVariant(unsigned int key, TypedVariant&&);
    // Inferred from the calls at 0x28ea37a (+0x118) and 0x28eae80 (+0x148).
    virtual TypedVariant* SetVariant(unsigned int key, TypedVariantMap*);
    virtual bool RemoveVariant(unsigned int key);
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
