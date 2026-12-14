#include "GameEffects/Effects/AdjustPlayerImmediateTradingPost.hpp"

#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Trade.hpp"
#include "FixedPointT.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a78d0
const char* AdjustPlayerImmediateTradingPost::GetTypeName() { return "EFFECT_ADJUST_PLAYER_IMMEDIATE_TRADING_POST"; }

// Linux XP2 RVA 0x23a78e0
void AdjustPlayerImmediateTradingPost::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x258ec10
AdjustPlayerImmediateTradingPost::AdjustPlayerImmediateTradingPost(Simulation::Modifiers::WorldBindings& bindings) : Simulation::Modifiers::PlayerEffectAdapter(bindings) {}

// Linux XP2 RVA 0x24362d0
AdjustPlayerImmediateTradingPost::~AdjustPlayerImmediateTradingPost() = default;

// Linux XP2 RVA 0x23a78f0
bool AdjustPlayerImmediateTradingPost::Initialize(const Simulation::Modifiers::Definition& definition) {
    GameEffects::ArgumentProcessor arguments(definition, context);
    arguments.functions = data_.functions;
    m_iImmediateTradingPost = FixedPointT<8>::AsInt(arguments.GetNumericValue("ImmediateTradingPost", 0));
    return true;
}

// Linux XP2 RVA 0x23a7970
bool AdjustPlayerImmediateTradingPost::Apply(const Player& object) {
    auto* player = data_.EditSubject(object);
    auto* state = player ? player->EditTrade() : nullptr;
    if (!state) return false;
    state->ChangeImmediateTradingPost(m_iImmediateTradingPost);
    return true;
}

// Linux XP2 RVA 0x23a7990
bool AdjustPlayerImmediateTradingPost::Remove(const Player& object) {
    auto* player = data_.EditSubject(object);
    auto* state = player ? player->EditTrade() : nullptr;
    if (!state) return false;
    state->ChangeImmediateTradingPost(-m_iImmediateTradingPost);
    return true;
}

} // namespace GameEffects::Effects
