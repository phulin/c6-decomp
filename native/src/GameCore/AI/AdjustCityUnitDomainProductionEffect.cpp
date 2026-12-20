#include "GameCore/AI/AdjustCityUnitDomainProductionEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bf690
GameEffectAnalysis::AnalysisData* AdjustCityUnitDomainProductionEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto domain = processor.GetStringValue("UnitDomain", "NO_DOMAIN");
    if (!amount) return nullptr;
    auto data = std::make_unique<CityUnitsDomainData>();
    data->m_amount = amount;
    data->m_domain = DomainTypes{Definition::Utility::NameToDomainType(Utilities::MakeHash(domain.c_str()))};
    return data.release();
}

} // namespace GameCore::AI
