#pragma once

#include "GameEffects/IModifierObject.hpp"

namespace GameEffects {

class IImprovementInterface : public IModifierObjectInterface {
public:
    // XP2 declaration 0x242fe20
    IImprovementInterface();
    virtual GameCore::ImprovementTypes GetImprovement() const = 0;
};

} // namespace GameEffects
