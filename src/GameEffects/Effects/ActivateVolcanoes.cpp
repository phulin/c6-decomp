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
bool ActivateVolcanoes::Initialize(const Simulation::Modifiers::Definition& definition) {
    GameEffects::ArgumentProcessor args(definition, context);
    args.functions = data_.functions;
    m_Percentage = FixedPointT<8>::AsInt(args.GetNumericValue("PercentageActive", 100 * 256));
    return true;
}

// Linux XP2 RVA 0x23cc730
bool ActivateVolcanoes::Apply(Game&) {
    auto& game = data_.terrain.world.build.game.grants.game;
    auto* events = game.components ? GameCore::Game::RandomEvents::Edit(*game.components) : nullptr;
    if (!events) return false;
    if (!data_.world_effects) return false;
    auto& volcanoes = events->world.volcanoes;
    const auto count = volcanoes.GetNumNormalVolcanoes(false);
    const int target = int(std::uint32_t(count) * m_Percentage) / 100;
    const int active = volcanoes.GetNumActiveVolcanoes();
    for (int i = active; i < target; ++i)
        volcanoes.SetVolcanoActive(false, game.GetCurrentGameTurn(), game.gameplay, *data_.world_effects);
    for (int i = active; i > target; --i)
        volcanoes.SetVolcanoInactive(false, game.gameplay, *data_.world_effects);
    return true;
}

// Linux XP2 RVA 0x23cc7d0
bool ActivateVolcanoes::Remove(Game&) { return false; }

// Linux XP2 RVA 0x2437250
ActivateVolcanoes::~ActivateVolcanoes() = default;

// Linux XP2 RVA 0x25e13a0
ActivateVolcanoes::ActivateVolcanoes(Simulation::Modifiers::WorldBindings& bindings) : GameEffects::Effects::GameEffect(bindings) {}

} // namespace GameEffects::Effects
