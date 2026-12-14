#pragma once

#include "XP2/Types.hpp"

#include <string>

namespace GameEffects {

class IModifierEffect {
public:
    IModifierEffect();
    virtual bool Initialize(const EffectParameters&) = 0;
    virtual void AttachModifier(int) = 0;
    virtual void DetachModifier(int) = 0;
    virtual void BeforeUpdate(int) = 0;
    virtual void AfterUpdate(int) = 0;
    virtual bool Apply(const ModifierObjectReference&, int) = 0;
    virtual bool Remove(const ModifierObjectReference&, int) = 0;
    virtual bool SupportsRemove() const = 0;
    virtual void PushTextArguments(LocalizedString&, int, ModifierObjectReference) const = 0;
    virtual bool GetMetaDataValue(const std::string&, ModifierObjectReference, int, GameCore::FixedPoint&) const = 0;
    virtual bool GetMetaDataValue(const std::string&, ModifierObjectReference, int, std::string&) const = 0;
};

} // namespace GameEffects
