#pragma once

#include "Data/TypedVariantKeyedContainer.hpp"
#include "Data/TypedVariant.hpp"
#include <EASTL/map.h>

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
    VariantContainerTypes GetType() const override;
    void SetManager(VariantManager*) override;
    virtual const TypedVariant* FindVariant(unsigned int) const;
    virtual TypedVariant* FindVariant(unsigned int);
    template<class T>
    TypedVariant* SetVariant(unsigned int key, const T& value, VariantValueType type, unsigned int flags);
    template<class T>
    TypedVariant* SetVariant(unsigned int key, const T* value, unsigned int count,
                             VariantValueType type, unsigned int flags);
    virtual TypedVariantMap& operator=(const TypedVariantMap&);
    virtual TypedVariantMap& operator=(TypedVariantMap&&);
    virtual TypedVariantMap& operator=(const TypedVariantVectorMap&);
    virtual unsigned int GetSize() const;

    using const_iterator = eastl::map<unsigned int, TypedVariant>::const_iterator;
    const_iterator Begin() const;
    const_iterator End() const;
    const_iterator begin() const;
    const_iterator end() const;

private:
    eastl::map<unsigned int, TypedVariant> variants; // 0x28, inferred name and access
};

static_assert(sizeof(TypedVariantMap) == 0x58);

} // namespace Data
