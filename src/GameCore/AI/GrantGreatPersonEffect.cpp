#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/GrantGreatPersonEffect.hpp"

#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d4fd0
GameEffectAnalysis::AnalysisData* GrantGreatPersonEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto type = processor.GetDefinitionIndex(
        "GreatPersonClassType", Definitions::GetGreatPersonClassDefinitions(), UINT32_MAX);
    if (type == UINT32_MAX) return nullptr;
    auto data = std::make_unique<GrantGreatPersonData>();
    data->m_gpClass = GreatPersonClassTypes(int(type));
    return data.release();
}

// Linux XP2 RVA 0x20d50a0
bool GrantGreatPersonEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    const auto type = static_cast<const GrantGreatPersonData*>(baseData)->m_gpClass;
    const auto* row = Definitions::GetGreatPersonClassDefinitions().At(unsigned(type));
    const auto yield = PseudoYieldTypes(int(row->GetCollectionIndex()));
    FixedPoint cost{0};
    if (analysis.Player) {
        const auto* game = analysis.Player->game;
        if (!game || !game->components) return false;
        const auto* people = Game::GreatPeople::Get(*game->components);
        if (!people) return false;
        const int person = people->GetAvailablePersonByClass(int(type));
        if (person != -1) {
            const auto* points = analysis.Player->GetGreatPeoplePoints();
            if (!points) return false;
            if (people->CanEverEarnIndividual(*points, person)) cost = people->GetRecruitCost(*points, person);
        }
    }
    // XP2 passes the class index itself here, unlike the points analyzer.
    const auto amount = ValueManager::NormalizePseudoYields(cost, yield, analysis.Player, PlayerTypes{-1});
    const auto value = ValueManager::DiscountFixedAmount(amount, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20e0030
GrantGreatPersonEffect::GrantGreatPersonData::GrantGreatPersonData() = default;

// Linux XP2 RVA 0x20e2100
GrantGreatPersonEffect::GrantGreatPersonData::~GrantGreatPersonData() = default;

} // namespace GameCore::AI
