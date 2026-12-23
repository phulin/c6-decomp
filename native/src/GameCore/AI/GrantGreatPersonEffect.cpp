#include "Platform/Memory.hpp"
#include "GameCore/AI/GrantGreatPersonEffect.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/GreatPersonClass.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d4fd0
GameCore::AI::GameEffectAnalysis::AnalysisData * GrantGreatPersonEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    GrantGreatPersonData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto type = processor.GetDefinitionIndex(
        "GreatPersonClassType", Definitions::GetGreatPersonClassDefinitions(), UINT32_MAX);
    if (type == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        6836, 0x33, 0) GrantGreatPersonData;
    data->m_gpClass = GreatPersonClassTypes(int(type));
    return data;
}

} // namespace GameCore::AI
