#include "GameEffects/Requirements/PlayerDealEnacted.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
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
    m_OnPlayerTurnStartHandle = parameters.GameEffects.GetSignals().OnDealEnacted.Subscribe(
        // Linux XP2 RVA 0x2400430
        [this](GameCore::PlayerTypes a, GameCore::PlayerTypes b, const GameCore::Diplomacy::Deal::Instance& deal) {
            OnDealEnacted(a, b, deal);
        });
    return true;
}

} // namespace GameEffects::Requirements
