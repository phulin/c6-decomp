#include "GameEffects/Effects/AdjustPlayerBanPolicy.hpp"

#include "c6/initialization/initialization.hpp"
#include "GameCore/Definition/policy.hpp"
#include "c6/quests/upkeep.hpp"
#include "c6/city_transfer/city_transfer.hpp"

namespace GameEffects::Effects {

namespace {
bool set_ban(c6::initialization::Player* player, int policy, bool banned) {
    if (!player) return false;
    if (auto* upkeep = player->active_upkeep(); upkeep && upkeep->culture_turn.policies) {
        auto& turn = upkeep->culture_turn;
        turn.policies->SetPolicyBanned(policy, banned, turn.policy_signal);
        return true;
    }
    auto* state = player->roster ? &player->roster->grants : nullptr;
    if (!state && player->game && player->game->grants) {
        auto& players = player->game->grants->players;
        if (auto it = players.find(player->GetID()); it != players.end()) state = &it->second;
    }
    if (!state || &state->culture != player->EditCulture()) return false;
    state->policies.SetPolicyBanned(policy, banned, state->policy_observer);
    return true;
}
} // namespace

// Linux XP2 RVA 0x23d2a20
const char* AdjustPlayerBanPolicy::GetTypeName() { return "EFFECT_ADJUST_PLAYER_BAN_POLICY"; }

// Linux XP2 RVA 0x23d2a30
void AdjustPlayerBanPolicy::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d2a40
bool AdjustPlayerBanPolicy::Initialize(const c6::modifiers::Definition& definition) {
    c6::modifiers::ArgumentProcessor args(definition, context);
    args.functions = data_.functions;
    m_ePolicy = GameCore::PolicyTypes(args.GetDefinitionIndex("PolicyType", data_.policies, UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23d2ab0
bool AdjustPlayerBanPolicy::Apply(const Player& subject) {
    return set_ban(data_.EditSubject(subject), int(m_ePolicy), true);
}

// Linux XP2 RVA 0x23d2ad0
bool AdjustPlayerBanPolicy::Remove(const Player& subject) {
    return set_ban(data_.EditSubject(subject), int(m_ePolicy), false);
}

// Linux XP2 RVA 0x23d2af0
bool AdjustPlayerBanPolicy::SupportsRemove() const {
    return true;
}

// Linux XP2 RVA 0x2437ca0
AdjustPlayerBanPolicy::~AdjustPlayerBanPolicy() = default;

// Linux XP2 RVA 0x25fb990
AdjustPlayerBanPolicy::AdjustPlayerBanPolicy(c6::modifiers::WorldBindings& bindings)
    : PlayerEffect(bindings) {}

} // namespace GameEffects::Effects
