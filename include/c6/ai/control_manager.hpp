#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::Control::UnitEvaluator
namespace GameCore::AI::Control {
class UnitEvaluator {
public:
    // XP2 declaration 0x213d500
    UnitEvaluator();
    // No separate body
    virtual bool ChooseUnitsFrom(Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> > &) = 0;  // virtual slot 0
    // XP2 declaration 0x213d5d0
    virtual bool IsDoneRecruiting() const;  // virtual slot 1
};
}
#endif // XP2 scaffold
