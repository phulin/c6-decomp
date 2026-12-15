#include "GameEffects/Requirements/CombatOtherPlayerIsHuman.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameEffects/ProposedCombat.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2377d10
const char* CombatOtherPlayerIsHuman::GetTypeName() { return "REQUIREMENT_COMBAT_OTHER_PLAYER_IS_HUMAN"; }

// Linux XP2 RVA 0x2377d20
void CombatOtherPlayerIsHuman::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2506920
CombatOtherPlayerIsHuman::CombatOtherPlayerIsHuman(Simulation::Modifiers::Events::PlotEvents& data)
    : data_(data) {}

// Linux XP2 RVA 0x2377d40
CombatOtherPlayerIsHuman::~CombatOtherPlayerIsHuman() = default;

// Linux XP2 RVA 0x2377d30
bool CombatOtherPlayerIsHuman::OnInitialize(const Simulation::Requirements::Parameters&) {
    return true;
}

// Linux XP2 RVA 0x2377d60
GameEffects::RequirementState CombatOtherPlayerIsHuman::Test() {
    const auto context = data_.Resolve(GetContext());
    const auto* view = context ? context->QueryInterface<IPlayerInterface>() : nullptr;
    const auto subject = data_.Resolve(GetSubject());
    auto* proposal = subject ? subject->QueryInterface<GameEffects::IProposedCombatInterface>() : nullptr;
    const auto* player = view ? view->GetPlayer() : nullptr;
    const auto* record = proposal ? proposal->GetCombat() : nullptr;
    if (!player || !record) return GameEffects::RequirementState::NotMet;
    const auto& combat = *record;
    if (!combat.HasPlayer(player->GetID())) return GameEffects::RequirementState::NotMet;
    const bool attacking = combat.PlayerIsAttacking(player->GetID());
    const auto district = attacking ? combat.defending_district_owner : combat.attacking_district_owner;
    const auto* unit = attacking ? combat.defender : combat.attacker;
    const auto other = district.value_or(unit ? unit->owner : -1);
    const auto& game = data_.Grants().game;
    if (std::uint32_t(other) > Simulation::Initialization::Initializer::scratch_id) return GameEffects::RequirementState::NotMet;
    const auto* opponent = game.GetPlayer(other);
    return opponent && opponent->IsValid(game.config) && game.IsHuman(other)
        ? GameEffects::RequirementState::Met : GameEffects::RequirementState::NotMet;
}

} // namespace GameEffects::Requirements
