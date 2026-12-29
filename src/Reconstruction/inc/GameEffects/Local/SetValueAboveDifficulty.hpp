#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace {

class SetValueAboveDifficulty : private GameEffects::ArgumentFunction {
public:
    // XP2 declaration 0x23f8e90
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x23f8ea0
    virtual bool DependsOnOwner() const;
    // XP2 declaration 0x23f8eb0
    virtual bool Apply(const GameEffects::ArgumentNumeric & base, const GameEffects::ArgumentString & extra, const GameEffects::ArgumentString & secondExtra, GameEffects::ArgumentNumeric & out_value, const GameEffects::ModifierObjectReference & owner) const;
};

} // namespace
