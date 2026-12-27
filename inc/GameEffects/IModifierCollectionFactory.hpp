#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct CollectionParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/CollectionTypeId.hpp"
#include "GameEffects/ModifierCollectionReference.hpp"

namespace GameEffects {

class IModifierCollectionFactory {
public:
    // XP2 declaration 0x243e340
    // XP2 declaration 0x243e350
    virtual ~IModifierCollectionFactory() = default;
    virtual GameEffects::CollectionTypeId GetTypeId() const = 0;
    virtual const char * GetTypeName() const = 0;
    virtual void GetTypeInfo(GameEffects::TypeInfo &) const = 0;
    virtual GameEffects::ModifierCollectionReference Create(const GameEffects::CollectionParameters &) = 0;
};

} // namespace GameEffects
