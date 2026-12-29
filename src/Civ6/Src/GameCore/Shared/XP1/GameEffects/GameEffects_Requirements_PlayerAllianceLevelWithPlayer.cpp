#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerAllianceLevelWithPlayer.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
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
    auto& signals = parameters.GameEffects.GetSignals();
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerAllianceLevelWithPlayer>> autoregPlayerAllianceLevelWithPlayer;
}
