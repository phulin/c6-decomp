#pragma once

#if 0 // XP2 scaffold
// GameEffects::ArgumentFunction
namespace GameEffects {
class ArgumentFunction {
public:
    // XP2 declaration 0x2325c10
    ArgumentFunction();
    // XP2 declaration 0x2325cd0
    // XP2 declaration 0x233df80
    virtual ~ArgumentFunction();  // virtual slot 0
    // No separate body
    virtual const char * GetTypeName() const = 0;  // virtual slot 2
    // No separate body
    virtual bool DependsOnOwner() const = 0;  // virtual slot 3
    // No separate body
    virtual bool Apply(const GameEffects::ArgumentNumeric &, const GameEffects::ArgumentString &, const GameEffects::ArgumentString &, GameEffects::ArgumentNumeric &, const GameEffects::ModifierObjectReference &) const = 0;  // virtual slot 4
    // XP2 declaration 0x2325ce0  stock effect-adapter
    static std::__1::vector<GameEffects::ArgumentFunction *, GameEffects::Memory::Allocator<GameEffects::ArgumentFunction *> > & GetFunctions();
private:
    // XP2 declaration 0x2325c30
    static void Add(GameEffects::ArgumentFunction * t);
    // XP2 declaration 0x2325c80
    static void Remove(GameEffects::ArgumentFunction * t);
};
}
#endif // XP2 scaffold
