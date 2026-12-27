#include "GameEffects/Requirements/PlayerAllianceLevelWithPlayer.hpp"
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
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/IEmergencyInterface.hpp"
#include "GameCore/Emergency/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "au/GameEffects/Requirements/PlayerAllianceLevelWithPlayer.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b6ee0
const char * PlayerAllianceLevelWithPlayer::GetTypeName() { return "REQUIREMENT_PLAYER_IS_AT_LEAST_ALLIANCE_LEVEL_WITH_EMERGENCY_PLAYER"; }

// Linux XP2 RVA 0x23b6ef0
void PlayerAllianceLevelWithPlayer::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b6f00
bool PlayerAllianceLevelWithPlayer::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Level", 0).AsInt();
    auto & signals = parameters.GameEffects.GetSignals();
    m_OnAllianceLevelIncreasedHandle = signals.OnAllianceLeveled.Subscribe(
        // Linux XP2 RVA 0x24116d0
        [this](GameCore::Player::Instance & player, GameCore::Player::Instance & otherPlayer, int newLevel) {
            OnAllianceLevelIncreased(player.GetID(), otherPlayer.GetID(), newLevel);
        });
    return true;
}

// Linux XP2 RVA 0x23b6e60
// Linux XP2 RVA 0x23b6ec0
PlayerAllianceLevelWithPlayer::~PlayerAllianceLevelWithPlayer() {
    m_OnAllianceLevelIncreasedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23b7030
RequirementState PlayerAllianceLevelWithPlayer::Test() {
    auto& manager = GameCore::Emergency::Manager::Edit();
    const auto* context = GetContext()->QueryInterface<IEmergencyInterface>();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>();
    if (!context || !subject) return RequirementState::NotMet;
    const auto* emergency = manager.EditEmergency(context->GetEmergency());
    const auto* player = subject->GetPlayer();
    for (auto it = emergency->GetData(GameCore::Emergency::Instance::PLAYER_TYPES);
         it != emergency->GetDataEnd(); ++it) {
        if (player->GetDiplomacy().GetAllianceLevelWithPlayer(static_cast<GameCore::PlayerTypes>(*it)) >= m_Amount)
            return RequirementState::Met;
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x23b7100
void PlayerAllianceLevelWithPlayer::OnAllianceLevelIncreased(
    GameCore::PlayerTypes player, GameCore::PlayerTypes otherplayer, int) {
    const auto * context = GetContext()->QueryInterface<IPlayerInterface>();
    const auto * subject = GetSubject()->QueryInterface<IPlayerInterface>();
    if (subject->GetPlayerId() == otherplayer && context->GetPlayerId() == player)
        Invalidate();
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerAllianceLevelWithPlayer.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerAllianceLevelWithPlayer>> autoregPlayerAllianceLevelWithPlayer;
}
