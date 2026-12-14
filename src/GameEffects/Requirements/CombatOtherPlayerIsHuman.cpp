#include "GameEffects/Requirements/CombatOtherPlayerIsHuman.hpp"
#include "c6/religion/combat_strength.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2377d10
const char* CombatOtherPlayerIsHuman::GetTypeName() { return "REQUIREMENT_COMBAT_OTHER_PLAYER_IS_HUMAN"; }

// Linux XP2 RVA 0x2377d20
void CombatOtherPlayerIsHuman::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2506920
CombatOtherPlayerIsHuman::CombatOtherPlayerIsHuman(c6::modifiers::events::PlotEvents& data)
    : data_(data) {}

// Linux XP2 RVA 0x2377d40
CombatOtherPlayerIsHuman::~CombatOtherPlayerIsHuman() = default;

// Linux XP2 RVA 0x2377d30
bool CombatOtherPlayerIsHuman::OnInitialize(const c6::requirements::Parameters&) {
    return true;
}

// Linux XP2 RVA 0x2377d60
c6::requirements::State CombatOtherPlayerIsHuman::Test() {
    using c6::requirements::NotMet;
    auto* view = dynamic_cast<c6::modifiers::events::PlayerInterface*>(data_.Resolve(GetContext()).get());
    auto* proposal = dynamic_cast<c6::combat::ProposedCombatInterface*>(data_.Resolve(GetSubject()).get());
    const auto* player = view ? view->GetPlayer() : nullptr;
    if (!player || !proposal) return NotMet;
    const auto& combat = proposal->GetCombat();
    if (!combat.HasPlayer(player->GetID())) return NotMet;
    const bool attacking = combat.PlayerIsAttacking(player->GetID());
    const auto district = attacking ? combat.defending_district_owner : combat.attacking_district_owner;
    const auto* unit = attacking ? combat.defender : combat.attacker;
    const auto other = district.value_or(unit ? unit->owner : -1);
    const auto& game = data_.Grants().game;
    if (std::uint32_t(other) > c6::initialization::Initializer::scratch_id) return NotMet;
    const auto* opponent = game.GetPlayer(other);
    return opponent && opponent->IsValid(game.config) && game.IsHuman(other)
        ? c6::requirements::Met : NotMet;
}

} // namespace GameEffects::Requirements
