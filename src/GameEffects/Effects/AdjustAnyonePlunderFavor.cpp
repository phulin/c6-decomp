#include "GameEffects/Effects/AdjustAnyonePlunderFavor.hpp"

#include "GameCore/Game/Initialization.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Player/Trade.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cdb00
const char* AdjustAnyonePlunderFavor::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ANYONE_PLUNDER_FAVOR"; }

// Linux XP2 RVA 0x23cdb10
void AdjustAnyonePlunderFavor::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23cdb20
bool AdjustAnyonePlunderFavor::Initialize(const c6::modifiers::Definition& definition) {
    c6::modifiers::ArgumentProcessor args(definition, context);
    args.functions = data_.functions;
    m_iAmount = c6::FixedPointT<8>::AsInt(args.GetNumericValue("Amount", 256));
    return true;
}

// Linux XP2 RVA 0x23cdbb0
bool AdjustAnyonePlunderFavor::Apply(const Player& subject) {
    auto* player = data_.EditSubject(subject);
    auto* trade = player ? player->EditTrade() : nullptr;
    if (!trade) return false;
    trade->ChangeAnyonePlunderFavor(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23cdbd0
bool AdjustAnyonePlunderFavor::Remove(const Player& subject) {
    auto* player = data_.EditSubject(subject);
    auto* trade = player ? player->EditTrade() : nullptr;
    if (!trade) return false;
    trade->ChangeAnyonePlunderFavor(int(0u - m_iAmount));
    return false;
}

// Linux XP2 RVA 0x2437450
AdjustAnyonePlunderFavor::~AdjustAnyonePlunderFavor() = default;

// Linux XP2 RVA 0x25e5990
AdjustAnyonePlunderFavor::AdjustAnyonePlunderFavor(c6::modifiers::WorldBindings& bindings)
    : PlayerEffect(bindings) {}

} // namespace GameEffects::Effects
