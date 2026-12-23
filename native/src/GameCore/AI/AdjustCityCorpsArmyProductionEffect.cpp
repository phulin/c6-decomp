#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustCityCorpsArmyProductionEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c0130
GameEffectAnalysis::AnalysisData* AdjustCityCorpsArmyProductionEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        1143, 0x33, 0) CorpsDiscountData;
    data->m_amount = float(amount) * 0.01f;
    const auto domain = processor.GetStringValue("UnitDomain", "NO_DOMAIN");
    data->m_domain = DomainTypes(Definition::Utility::NameToDomainType(Utilities::MakeHash(domain.c_str())));
    return data;
}

} // namespace GameCore::AI
