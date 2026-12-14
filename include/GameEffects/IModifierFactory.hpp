#pragma once

#include "XP2/Types.hpp"

namespace GameEffects {

class IModifierFactory {
public:
    IModifierFactory();
    virtual ~IModifierFactory();
    virtual CollectionTypeId GetCollectionTypeId() const = 0;
    virtual EffectTypeId GetEffectTypeId() const = 0;
};

} // namespace GameEffects
