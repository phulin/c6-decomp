#include "GameEffects/Requirements/PlayerDealEnacted.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "au/GameEffects/Requirements/PlayerDealEnacted.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237d0e0
void PlayerDealEnacted::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x237d220
GameEffects::RequirementState PlayerDealEnacted::Test() { return GameEffects::RequirementState::Met; }

// Linux XP2 RVA 0x237d1a0
// Linux XP2 RVA 0x237d200
PlayerDealEnacted::~PlayerDealEnacted() {
    m_OnPlayerTurnStartHandle.Unsubscribe();
}

// Linux XP2 RVA 0x237d0d0
const char* PlayerDealEnacted::GetTypeName() {
    return "REQUIREMENT_PLAYER_DEAL_ENACTED";
}

// Linux XP2 RVA 0x237d0f0
bool PlayerDealEnacted::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnPlayerTurnStartHandle = signals.OnDealEnacted.Subscribe(
        // Linux XP2 RVA 0x2400430
        [this](GameCore::PlayerTypes a, GameCore::PlayerTypes b, const GameCore::Diplomacy::Deal::Instance& deal) {
            OnDealEnacted(a, b, deal);
        });
    return true;
}

// Linux XP2 RVA 0x237d230
void PlayerDealEnacted::OnDealEnacted(
    GameCore::PlayerTypes a,
    GameCore::PlayerTypes b,
    const GameCore::Diplomacy::Deal::Instance &) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const int contextId = context ? static_cast<int>(context->GetID()) : -1;
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const int subjectId = subject ? static_cast<int>(subject->GetID()) : -1;
    if (contextId != subjectId
        && (contextId == static_cast<int>(a) || contextId == static_cast<int>(b))
        && (subjectId == static_cast<int>(a) || subjectId == static_cast<int>(b)))
        Invalidate();
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerDealEnacted.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerDealEnacted>> autoregPlayerDealEnacted;
}
