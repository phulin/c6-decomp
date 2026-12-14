#include "GameEffects/Effects/AdjustPlayerNoOccupationPenalties.hpp"

#include "c6/initialization/initialization.hpp"
#include "c6/city_transfer/city_transfer.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234f500
const char* AdjustPlayerNoOccupationPenalties::GetTypeName() { return "EFFECT_ADJUST_PLAYER_NO_OCCUPATION_PENALTIES"; }

// Linux XP2 RVA 0x234f510
void AdjustPlayerNoOccupationPenalties::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234f520
bool AdjustPlayerNoOccupationPenalties::Initialize(const c6::modifiers::Definition& definition) {
    c6::modifiers::ArgumentProcessor args(definition, context);
    args.functions = data_.functions;
    m_bNoPenalties = args.GetBooleanValue("NoPenalties", true);
    return true;
}

// Linux XP2 RVA 0x234f590
bool AdjustPlayerNoOccupationPenalties::Apply(const Player& subject) {
    auto* player = data_.EditSubject(subject);
    if (!player || !player->roster) return false;
    auto& diplomacy = player->roster->player.world.diplomacy.at(player->GetID());
    diplomacy.SetNoOccupationPenalties(m_bNoPenalties);
    return true;
}

// Linux XP2 RVA 0x234f5b0
bool AdjustPlayerNoOccupationPenalties::Remove(const Player& subject) {
    auto* player = data_.EditSubject(subject);
    if (!player || !player->roster) return false;
    auto& diplomacy = player->roster->player.world.diplomacy.at(player->GetID());
    diplomacy.SetNoOccupationPenalties(!m_bNoPenalties);
    return true;
}

// Linux XP2 RVA 0x2432210
AdjustPlayerNoOccupationPenalties::~AdjustPlayerNoOccupationPenalties() = default;

// Linux XP2 RVA 0x2498da0
AdjustPlayerNoOccupationPenalties::AdjustPlayerNoOccupationPenalties(c6::modifiers::WorldBindings& bindings)
    : PlayerEffect(bindings) {}

} // namespace GameEffects::Effects
