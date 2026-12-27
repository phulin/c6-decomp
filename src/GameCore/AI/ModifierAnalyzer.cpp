#include "GameCore/AI/ModifierAnalyzer.hpp"
#include "GameCore/AI/GameCollectionAnalysis.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "au/GameCore/AI/ModifierAnalyzer.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20e7c90
ModifierAnalyzer::~ModifierAnalyzer() {
    delete EffectAnalyzerData;
    EffectAnalyzerData = nullptr;
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x20e7c70
ModifierAnalyzer::ModifierAnalyzer()
    : EffectAnalyzer(nullptr), CollectionAnalyzer(nullptr), SubjectRequirementHash(0),
      ModifierId(), EffectAnalyzerData(nullptr) {}

} // namespace GameCore::AI
