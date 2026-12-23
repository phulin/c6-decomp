#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustBlockUnitEntryEffect.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Unit.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c3d80
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustBlockUnitEntryEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    BlockUnitEntryData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto type = processor.GetDefinitionIndex("UnitType", Definitions::GetUnitDefinitions(), UINT32_MAX);
    if (type == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        2251, 0x33, 0) BlockUnitEntryData;
    data->m_unit = UnitTypes(type);
    return data;
}

} // namespace GameCore::AI
