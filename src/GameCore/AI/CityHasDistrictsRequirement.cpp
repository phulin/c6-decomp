#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/AI/CityHasDistrictsRequirement.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameEffects/LexicalConversion/Functions.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20eea10
GameRequirementAnalysis::DataPtr CityHasDistrictsRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    const auto found = arguments.find("Amount");
    if (found == arguments.end()) return nullptr;
    auto data = std::make_unique<NumDistrictsData>();
    GameEffects::LexicalConversion::Convert(found->second, data->m_numDistricts);
    return data.release();
}

// Linux XP2 RVA 0x20eeae0
bool CityHasDistrictsRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr data, AiMapChanges&) const {
    if (!data || !analysis.City) return false;
    const auto* districts = analysis.City->GetDistricts().production;
    return districts && districts->GetNumDistricts(true, true, false, true, false) >=
                        static_cast<const NumDistrictsData*>(data)->m_numDistricts;
}

// Linux XP2 RVA 0x20eeb30
GameRequirementAnalysis::DataPtr CityHasDistrictsRequirement::clone(DataPtr data) const {
    auto* copy = new NumDistrictsData;
    copy->m_numDistricts = static_cast<const NumDistrictsData*>(data)->m_numDistricts;
    return copy;
}

// Linux XP2 RVA 0x20f32c0
CityHasDistrictsRequirement::NumDistrictsData::NumDistrictsData() = default;

// Linux XP2 RVA 0x20f39e0
CityHasDistrictsRequirement::NumDistrictsData::~NumDistrictsData() = default;

} // namespace GameCore::AI
