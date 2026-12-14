#pragma once

#include "XP2/Types.hpp"

namespace GameEffects {

class IModifierCollectionFactory {
public:
    IModifierCollectionFactory();
    virtual ~IModifierCollectionFactory();
    virtual CollectionTypeId GetTypeId() const = 0;
    virtual const char* GetTypeName() const = 0;
    virtual void GetTypeInfo(TypeInfo&) const = 0;
    virtual ModifierCollectionReference Create(const CollectionParameters&) = 0;
};

} // namespace GameEffects
