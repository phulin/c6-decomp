#pragma once

#include "Libraries.hpp"

#include "GameEffects/ArgumentFunction.hpp"
#include "GameEffects/ArgumentNumeric.hpp"
#include "GameEffects/ArgumentString.hpp"
#include "GameEffects/ModifierObjectReference.hpp"

namespace {

class ScaleByHandicapFunction : private GameEffects::ArgumentFunction {
public:
    // XP2 declaration 0x23f8c40
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x23f8c50
    virtual bool DependsOnOwner() const;
    // XP2 declaration 0x23f8c60
    virtual bool Apply(const GameEffects::ArgumentNumeric & base, const GameEffects::ArgumentString & extra, const GameEffects::ArgumentString & secondExtra, GameEffects::ArgumentNumeric & out_value, const GameEffects::ModifierObjectReference & owner) const;
};

} // namespace
