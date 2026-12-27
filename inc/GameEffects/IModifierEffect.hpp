#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }

#include "GameCore/FixedPoint.hpp"
#include "GameEffects/LocalizedString.hpp"
#include "GameEffects/ModifierObjectReference.hpp"

namespace GameEffects {

class IModifierEffect {
public:
    virtual bool Initialize(const GameEffects::EffectParameters &) = 0;
    virtual void AttachModifier(int) = 0;
    virtual void DetachModifier(int) = 0;
    virtual void BeforeUpdate(int) = 0;
    virtual void AfterUpdate(int) = 0;
    virtual bool Apply(const GameEffects::ModifierObjectReference &, int) = 0;
    virtual bool Remove(const GameEffects::ModifierObjectReference &, int) = 0;
    virtual bool SupportsRemove() const = 0;
    virtual void PushTextArguments(GameEffects::LocalizedString &, int, GameEffects::ModifierObjectReference) const = 0;
    virtual bool GetMetaDataValue(const std::string &, GameEffects::ModifierObjectReference, int, GameCore::FixedPoint &) const = 0;
    virtual bool GetMetaDataValue(const std::string &, GameEffects::ModifierObjectReference, int, std::string &) const = 0;
};

} // namespace GameEffects
