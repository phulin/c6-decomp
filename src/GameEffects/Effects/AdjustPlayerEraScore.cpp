#include "GameEffects/Effects/AdjustPlayerEraScore.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/WorldTurn.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include <stdexcept>

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a5c80
const char* AdjustPlayerEraScore::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ERA_SCORE_PER_PRIDE_MOMENT"; }

// Linux XP2 RVA 0x23a5c90
void AdjustPlayerEraScore::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2586ad0
AdjustPlayerEraScore::AdjustPlayerEraScore(Simulation::Modifiers::WorldBindings& bindings) : Simulation::Modifiers::PlayerEffectAdapter(bindings) {}

// Linux XP2 RVA 0x2435fd0
AdjustPlayerEraScore::~AdjustPlayerEraScore() = default;

namespace {
Simulation::Score::Eras& EditScores(Simulation::Modifiers::WorldBindings& bindings) {
    auto* game = bindings.terrain.world.build.game.grants.game.components;
    auto* eras = game ? Simulation::Components::ErasComponent::Edit(*game) : nullptr;
    if (!eras) throw std::logic_error("unbound game eras");
    return eras->scores;
}
} // namespace

// Linux XP2 RVA 0x23a5ca0
bool AdjustPlayerEraScore::Initialize(const Simulation::Modifiers::Definition& definition) {
    GameEffects::ArgumentProcessor args(definition, context);
    args.functions = data_.functions;
    m_iAmount = args.GetNumericValue("Amount", 0) >> 8;
    m_iMinScore = args.GetNumericValue("MinScore", 1 << 8) >> 8;
    return true;
}

// Linux XP2 RVA 0x23a5d70
bool AdjustPlayerEraScore::Apply(const Player& object) {
    EditScores(data_).ChangeExtraScorePerPrideMoment(object.GetID(), m_iAmount);
    EditScores(data_).SetMinScoreForExtraEraScore(object.GetID(), m_iMinScore);
    return true;
}

// Linux XP2 RVA 0x23a5dc0
bool AdjustPlayerEraScore::Remove(const Player& object) {
    EditScores(data_).ChangeExtraScorePerPrideMoment(object.GetID(), static_cast<int>(0u - static_cast<unsigned>(m_iAmount)));
    EditScores(data_).SetMinScoreForExtraEraScore(object.GetID(), 1);
    return true;
}

} // namespace GameEffects::Effects
