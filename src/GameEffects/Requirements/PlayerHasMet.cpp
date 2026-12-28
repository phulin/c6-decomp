#include "GameEffects/Requirements/PlayerHasMet.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameEffects/Requirements/PlayerHasMet.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2383580
const char * PlayerHasMet::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_MET"; }

// Linux XP2 RVA 0x2383590
void PlayerHasMet::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2383650
// Linux XP2 RVA 0x23836b0
PlayerHasMet::~PlayerHasMet() {
    m_OnHasMetEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23835a0
bool PlayerHasMet::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnHasMetEventHandle = signals.OnPlayersMet.Subscribe(
        // Linux XP2 RVA 0x2403330
        [this](GameCore::Player::Instance* a, GameCore::Player::Instance* b) {
            OnPlayersMet(a, b);
        });
    return true;
}

// Linux XP2 RVA 0x23836d0
RequirementState PlayerHasMet::Test() {
    auto* owner = GetContext()->QueryInterface<IPlayerInterface>();
    auto* target = GetSubject()->QueryInterface<IPlayerInterface>();
    if (owner && target) {
        if (owner->GetPlayer()->GetDiplomacy().HasMet(target->GetPlayerId()))
            return RequirementState::AlwaysMet;
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x2383750
void PlayerHasMet::OnPlayersMet(GameEffects::PlayerReference a, GameEffects::PlayerReference b) {
    const auto* owner = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if ((owner == a && subject == b) || (owner == b && subject == a))
        Invalidate();
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerHasMet.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasMet>> autoregPlayerHasMet;
}
