#include "Platform/Memory.hpp"
#include "GameCore/AI/AddReligiousUnitEffect.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Unit.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bd9b0
GameCore::AI::GameEffectAnalysis::AnalysisData * AddReligiousUnitEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    UnitData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto type = processor.GetDefinitionIndex(
        "UnitType", Definitions::GetUnitDefinitions(), UINT32_MAX);
    if (type == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        457, 0x33, 0) UnitData;
    data->m_religiousUnit = UnitTypes(int(type));
    return data;
}

} // namespace GameCore::AI
