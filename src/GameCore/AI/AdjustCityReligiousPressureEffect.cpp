#include "GameCore/AI/AdjustCityReligiousPressureEffect.hpp"

#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/Religious.hpp"
#include "GameCore/AI/ReligiousManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c2280
GameEffectAnalysis::AnalysisData* AdjustCityReligiousPressureEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    if (!amount) return nullptr;
    auto data = std::make_unique<CityReligionData>();
    data->m_amount = float(amount) * 0.01f;
    return data.release();
}

// Linux XP2 RVA 0x20c23c0
bool AdjustCityReligiousPressureEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.City || !analysis.Player) return true;
    const auto* game = Context::Globals::GetGame();
    if (!game || !game->global_ai || game->global_ai->GetReligiousManager().empty()) return false;
    const auto favored = analysis.Player->GetReligiousAI().GetFavoredReligion();
    if (favored == ReligionTypes{-1}) return true;
    const auto& religion = analysis.City->GetReligion();
    if (religion.GetMajorityReligion() != int(favored)) return true;
    const auto* world = analysis.City->GetDistricts().world;
    if (!world) return false;
    const auto pressure = FixedPoint::FromRaw(religion.GetPressureFromCity(world->religions));
    const auto amount = static_cast<const CityReligionData*>(baseData)->m_amount;
    Simulation::YieldAnalysis::Accumulate(analysis, (amount * pressure).AsInt());
    return true;
}

// Linux XP2 RVA 0x20dde90
AdjustCityReligiousPressureEffect::CityReligionData::CityReligionData() = default;

// Linux XP2 RVA 0x20e1150
AdjustCityReligiousPressureEffect::CityReligionData::~CityReligionData() = default;

} // namespace GameCore::AI
