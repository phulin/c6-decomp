#pragma once

#include "Libraries.hpp"

#include "GameEffects/ArgumentFunction.hpp"
#include "GameEffects/ArgumentNumeric.hpp"
#include "GameEffects/ArgumentString.hpp"
#include "GameEffects/ModifierObjectReference.hpp"

namespace {

class LinearScaleFromDefaultHandicap : private GameEffects::ArgumentFunction {
public:
    // XP2 declaration 0x23f8d20
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x23f8d30
    virtual bool DependsOnOwner() const;
    // XP2 declaration 0x23f8d40
    virtual bool Apply(const GameEffects::ArgumentNumeric & base, const GameEffects::ArgumentString & extra, const GameEffects::ArgumentString & secondExtra, GameEffects::ArgumentNumeric & out_value, const GameEffects::ModifierObjectReference & owner) const;
};

} // namespace
