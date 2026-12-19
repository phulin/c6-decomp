#include "GameCore/City/Operations/Manager.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance/Initialization.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "Serialization/GameStream.hpp"
#include "Simulation/Components/Game.hpp"
#include "XP2/Types.hpp"

namespace GameCore::City::Operations {

namespace detail {

void StartBaseHandler(const BaseHandler& handler, GameCore::City::Instance* pkCity) {
    if (!pkCity) return;
    std::int32_t local_player = -1;
    if (const auto* active = GameCore::Context::Globals::GetGame()) {
        if (active->components && active->components->state) {
            local_player = active->components->state->game.GetLocalPlayer();
        } else if (const auto* context = GameCore::Context::Globals::GetContext()) {
            if (context->GetStream().game.components == active->components) {
                local_player = context->GetStream().game.GetLocalPlayer();
            }
        }
    } else if (const auto* context = GameCore::Context::Globals::GetContext()) {
        local_player = context->GetStream().game.GetLocalPlayer();
    }
    if (pkCity->GetOwner() == local_player) {
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0xee1daddc), pkCity->GetComponentID(),
            static_cast<int>(handler.GetHash()), 0);
    }
}

} // namespace detail

// XP2 pending 0x28216a0
void BaseHandler::DeleteAbstract() {
    /* XP2 assembly
    0x28216a0: ud2
    */
    ::xp2::unimplemented(0x28216a0);
}

} // namespace GameCore::City::Operations
