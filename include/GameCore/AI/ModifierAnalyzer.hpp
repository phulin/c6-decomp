#pragma once

#include "XP2/Types.hpp"
#include "Types/Vector.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"

namespace GameCore::AI {

class ModifierAnalyzer {
public:
    ModifierAnalyzer(const GameCore::AI::ModifierAnalyzer &);
    ModifierAnalyzer();
    ~ModifierAnalyzer();
    ModifierAnalyzer& operator=(const ModifierAnalyzer&) = delete;

    GameCore::AI::GameEffectAnalysis * EffectAnalyzer{};  // 0x0
    GameCore::AI::GameCollectionAnalysis * CollectionAnalyzer{};  // 0x8
    unsigned int SubjectRequirementHash{};  // 0x10
    GameEffects::ModifierId ModifierId;  // 0x18
    GameEffectAnalysis::AnalysisData * EffectAnalyzerData{};  // 0x30
};

using TreeModifierList = ::Types::Vector<ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0>>;
using TreeModifierLists = ::Types::Vector<TreeModifierList, ::Types::LinearAlloc::Default<1, 0>>;

} // namespace GameCore::AI

namespace Simulation::AICities {
void AppendTreeModifiers(GameCore::AI::TreeModifierLists& lists, const char* query, const char* type, const char* level = nullptr);
}
