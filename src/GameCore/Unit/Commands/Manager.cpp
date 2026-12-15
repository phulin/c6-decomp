#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Unit/Commands/Handlers.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "Simulation/Components/Game.hpp"

#include <stdexcept>
#include <utility>

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d7bfb0
Manager::Manager() = default;

// Linux XP2 RVA 0x2d8b5d0
void Manager::Reset() {}

// Linux XP2 RVA 0x2d8b3c0
const Manager* Manager::Get(const Simulation::Components::Game& game) {
    return dynamic_cast<const Manager*>(game.GetComponentByIndex(game.unit_commands_index));
}

// Linux XP2 RVA 0x2d8b3e0
Manager* Manager::Edit(Simulation::Components::Game& game) {
    return dynamic_cast<Manager*>(game.EditComponentByIndex(game.unit_commands_index));
}

// Linux XP2 RVA 0x2d8b400
void Manager::RegisterComponent(Simulation::Components::Game& game, const char* name, GameCore::Game::CreateComponentFunc create) {
    game.unit_commands_index = game.RegisterComponent(name, std::move(create));
    game.unit_commands_hash = GameCore::Utilities::MakeHash(name);
}

// Linux XP2 RVA 0x2d8b480
std::unique_ptr<Manager> Manager::CreateComponent() {
    return std::make_unique<Manager>();
}

// Linux XP2 RVA 0x2d8b510
// Linux XP2 RVA 0x2d8b570
Manager::~Manager() { Uninitialize(); }

// Linux XP2 RVA 0x2d8b590
void Manager::Initialize(GameCore::Game::IInstance*) {
    Uninitialize();
    handlers.reserve(16);
    RegisterCommands();
}

// Linux XP2 RVA 0x2d8b5e0
void Manager::RegisterCommands() {}

// Linux XP2 RVA 0x2d8bc30
void Manager::Register(std::unique_ptr<BaseHandler> handler) {
    if (!handler) throw std::invalid_argument("missing unit command handler");
    for (std::size_t i = 0; i < handlers.size(); ++i) {
        if (handlers[i]->GetHash() != handler->GetHash()) continue;
        handlers[i].reset();
        handlers[i] = std::move(handler);
        handlers[i]->Register(static_cast<Simulation::UnitCommands::Int>(i));
        return;
    }
    const auto id = static_cast<Simulation::UnitCommands::Int>(handlers.size());
    handler->Register(id);
    handlers.push_back(std::move(handler));
    ids[handlers.back()->GetHash()] = id;
}

// Linux XP2 RVA 0x2d8b650
BaseHandler* Manager::GetHandler(Simulation::UnitCommands::Int id) {
    return static_cast<Simulation::UnitCommands::Hash>(id) < handlers.size() ? handlers[id].get() : nullptr;
}

// Linux XP2 RVA 0x2d8b680
const BaseHandler* Manager::GetHandler(Simulation::UnitCommands::Int id) const {
    return static_cast<Simulation::UnitCommands::Hash>(id) < handlers.size() ? handlers[id].get() : nullptr;
}

// Linux XP2 RVA 0x2d8b710
Simulation::UnitCommands::Int Manager::GetHandlerIDFromHash(Simulation::UnitCommands::Hash hash) const {
    const auto found = ids.find(hash);
    return found == ids.end() ? -1 : found->second;
}

// Linux XP2 RVA 0x2d8b6b0
BaseHandler* Manager::GetHandlerFromHash(Simulation::UnitCommands::Hash hash) {
    const auto id = GetHandlerIDFromHash(hash);
    return id == -1 ? nullptr : GetHandler(id);
}

// Linux XP2 RVA 0x2d8b6e0
const BaseHandler* Manager::GetHandlerFromHash(Simulation::UnitCommands::Hash hash) const {
    const auto id = GetHandlerIDFromHash(hash);
    return id == -1 ? nullptr : GetHandler(id);
}

// Linux XP2 RVA 0x2d8b5f0
void Manager::UnregisterCommands() {
    for (auto& handler : handlers) handler.reset();
    handlers.clear();
    ids.clear();
}

// Linux XP2 RVA 0x2d8b5c0
void Manager::Uninitialize() { UnregisterCommands(); }

// Linux XP2 RVA 0x2d8ba30
bool Manager::MakeRequest(Simulation::UnitCommands::Hash hash, const Simulation::UnitCommands::Values& values, Request& out) const {
    out.runtime_id = GetHandlerIDFromHash(hash);
    if (out.runtime_id == -1) return false;
    const auto* handler = GetHandler(out.runtime_id);
    return handler && handler->MakeRequest(values, out);
}

// Linux XP2 RVA 0x2d8ba80
bool Manager::MakeParameters(Request& out) const {
    if (out.runtime_id == -1) return false;
    const auto* handler = GetHandler(out.runtime_id);
    if (!handler) return false;
    out.parameters = handler->MakeParameters();
    return true;
}

} // namespace GameCore::Unit::Commands
