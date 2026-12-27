#pragma once

#include "Libraries.hpp"

#include "GameCore/AI/AiMapChanges.hpp"
#include "GameEffects/ArgumentList.hpp"
#include "GameEffects/Arguments.hpp"

#include "GameCore/AI/AiMapChanges.hpp"
#include "GameEffects/ArgumentList.hpp"
#include "GameEffects/Arguments.hpp"

namespace GameCore::AI {

struct GameModifierAnalysis;

// XP2 GameEffects.h. All 66 derived records agree on slots 0 and 1.
// The outer DIE supplies DataPtr and slot 2. Derived classes name
// both nested types, so the default private access on the incomplete
// DIE is unreliable. Public access and pure status follow the existing
// GameRequirementAnalysis reconstruction.
class GameRequirementAnalysis {
public:
    struct AnalysisData {
        // XP2 declaration 0x20f38b0
        AnalysisData() = default;
        // XP2 declaration 0x20f38e0
        // XP2 declaration 0x20f39b0
        virtual ~AnalysisData();
    };
    using DataPtr = const AnalysisData*;

    virtual DataPtr InitializeData(const GameEffects::Arguments& arguments,
                                   const GameEffects::ArgumentList& newArguments) const = 0;
    virtual bool MeetsRequirement(GameModifierAnalysis& analysis, DataPtr data,
                                  AiMapChanges& changes) const = 0;
    // XP2 declaration 0x20f3800
    virtual DataPtr clone(DataPtr data) const;
};

static_assert(sizeof(GameRequirementAnalysis::AnalysisData) == 8);

} // namespace GameCore::AI

