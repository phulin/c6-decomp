#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "Simulation/Requirements/Factory.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Requirements/PlayerTypeMatches.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2389490
bool PlayerTypeMatches::OnInitialize(const RequirementParameters& p) {
    using GameCore::Context::Globals;
    if (!Globals::GetContext() || !Globals::GetDefinitions()) return false;
    const ArgumentProcessor args(p);
    const auto civilization = args.GetDefinitionHash("CivilizationType", GameCore::Definitions::GetCivilizationDefinitions(), 0);
    const auto leader = args.GetDefinitionHash("LeaderType", GameCore::Definitions::GetLeaderDefinitions(), 0);
    const auto* view = p.Subject ? p.Subject->QueryInterface<IPlayerInterface>() : nullptr;
    if (!view) return false;
    const auto* player = view->GetPlayer();
    const auto* context = dynamic_cast<const Simulation::Modifiers::Events::GameContext*>(view);
    const auto* game = context ? context->GetInitializer() : nullptr;
    bool matches = player != nullptr;
    if (matches && civilization)
        matches = game && game->GetConfiguration(player->GetID()).GetCivilizationTypeID() == civilization;
    if (matches && leader)
        matches = game && game->GetConfiguration(player->GetID()).GetLeaderTypeID() == leader;
    SetState(matches ? RequirementState::AlwaysMet : RequirementState::NeverMet);
    return true;
}

// Linux XP2 RVA 0x2389470
const char* PlayerTypeMatches::GetTypeName() { return "REQUIREMENT_PLAYER_TYPE_MATCHES"; }

// Linux XP2 RVA 0x2389480
void PlayerTypeMatches::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2538220
PlayerTypeMatches::PlayerTypeMatches() = default;

} // namespace GameEffects::Requirements
