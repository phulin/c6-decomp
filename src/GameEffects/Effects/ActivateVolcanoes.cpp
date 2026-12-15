#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Instance/Initialization.hpp"
#include "GameCore/Game/RandomEvents/Damage.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameEffects/Effects/ActivateVolcanoes.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cc680
const char* ActivateVolcanoes::GetTypeName() { return "EFFECT_ACTIVATE_VOLCANOES"; }

// Linux XP2 RVA 0x23cc690
void ActivateVolcanoes::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23cc6a0
bool ActivateVolcanoes::Initialize(const EffectParameters& parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_Percentage = FixedPointT<8>::AsInt(args.GetNumericValue("PercentageActive", 100 * 256));
    return true;
}

// Linux XP2 RVA 0x23cc730
bool ActivateVolcanoes::Apply(GameReference object) {
    auto* events = object->components ? GameCore::Game::RandomEvents::Edit(*object->components) : nullptr;
    if (!events) return false;
    auto& game = events->builder.game.grants.game;
    Simulation::Initialization::WorldEffects reports{game};
    auto* state = Simulation::Initialization::OwnedState(game);
    auto& effects = state ? state->world_effects : reports;
    auto& volcanoes = events->world.volcanoes;
    const auto count = volcanoes.GetNumNormalVolcanoes(false);
    const int target = int(std::uint32_t(count) * m_Percentage) / 100;
    const int active = volcanoes.GetNumActiveVolcanoes();
    for (int i = active; i < target; ++i)
        volcanoes.SetVolcanoActive(false, game.GetCurrentGameTurn(), game.gameplay, effects);
    for (int i = active; i > target; --i)
        volcanoes.SetVolcanoInactive(false, game.gameplay, effects);
    return true;
}

// Linux XP2 RVA 0x23cc7d0
bool ActivateVolcanoes::Remove(GameReference) { return false; }

// Linux XP2 RVA 0x2437250
ActivateVolcanoes::~ActivateVolcanoes() = default;

// Linux XP2 RVA 0x25e13a0
ActivateVolcanoes::ActivateVolcanoes() = default;

} // namespace GameEffects::Effects
