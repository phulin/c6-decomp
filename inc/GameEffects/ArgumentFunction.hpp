#pragma once

#include "Libraries.hpp"

#include "GameEffects/ArgumentNumeric.hpp"
#include "GameEffects/ArgumentString.hpp"
#include "GameEffects/Memory/Allocator.hpp"
#include "GameEffects/ModifierObjectReference.hpp"

namespace GameEffects {

class ArgumentFunction {
public:
    // XP2 declaration 0x2325c10
    ArgumentFunction();
    // XP2 declaration 0x2325cd0
    // XP2 declaration 0x233df80
    virtual ~ArgumentFunction();
    virtual const char * GetTypeName() const = 0;
    virtual bool DependsOnOwner() const = 0;
    virtual bool Apply(const GameEffects::ArgumentNumeric &, const GameEffects::ArgumentString &, const GameEffects::ArgumentString &, GameEffects::ArgumentNumeric &, const GameEffects::ModifierObjectReference &) const = 0;
    // XP2 declaration 0x2325ce0
    static std::vector<GameEffects::ArgumentFunction *, GameEffects::Memory::Allocator<GameEffects::ArgumentFunction *> > & GetFunctions();
private:
    // XP2 declaration 0x2325c30
    static void Add(GameEffects::ArgumentFunction * t);
    // XP2 declaration 0x2325c80
    static void Remove(GameEffects::ArgumentFunction * t);
};

} // namespace GameEffects
