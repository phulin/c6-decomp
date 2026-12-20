#include "GameCore/City/Manager.hpp"

#include "DefinitionContext.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"

#include <stdexcept>

void TestOriginalAICities(Simulation::Initialization::Initializer& game, GameCore::City::Instance& captured,
                          GameCore::City::Instance& local) {
    using GameCore::City::Manager;
    using GameCore::Context::Globals;
    auto* previous = Globals::GetContext();
    Simulation::Test::DefinitionContext context(game);
    game.lists.alive = {0};
    for (const auto id : {0, 1}) {
        game.players[id].id = id;
        game.turn_state(id).valid = true;
    }
    auto& receiver = game.config.slots[0];
    auto& founder = game.config.slots[1];
    receiver.status = 3;
    founder.SetAsAI();
    const auto expect = [](unsigned all, unsigned never, const char* message) {
        if (Manager::GetNumOriginalAICities(false) != all || Manager::GetNumOriginalAICities(true) != never)
            throw std::runtime_error(message);
    };
    expect(1, 1, "dead AI founder still counts under a living human");
    founder.nickname = "Former human";
    expect(1, 0, "nickname excludes only never-human count");
    captured.queue.effects.delayed_death = true;
    expect(0, 0, "dying transferred city excluded under human control");
    captured.queue.effects.delayed_death = false;
    receiver.SetAsAI();
    expect(2, 1, "current control of original owners");
    founder.level = Simulation::Initialization::barbarian;
    expect(1, 1, "non-major founder excluded");
    local.queue.effects.delayed_death = true;
    expect(0, 0, "delayed death excluded before roster removal");
    local.queue.effects.delayed_death = false;
    local.identity.original_owner = -1;
    expect(0, 0, "missing original owner");
    local.identity.original_owner = 0;
    game.lists.alive.clear();
    expect(0, 0, "only living holders count");
    Globals::ms_pkCurrentContext = previous;
}
