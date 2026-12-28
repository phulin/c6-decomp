#include "GameEffects/Requirements/PlayerAlwaysAllowedCommemorationQuest.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Quest.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/IndexList.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Quests/Logic/ClearBarbarianCamp.inl"
#include "GameCore/Quests/Logic/ConvertCapitalToReligion.inl"
#include "GameCore/Quests/Logic/RecruitGreatPersonClass.inl"
#include "GameCore/Quests/Logic/SendTradeRoute.inl"
#include "GameCore/Quests/Logic/TrainUnitType.inl"
#include "GameCore/Quests/Logic/TriggerCivicBoost.inl"
#include "GameCore/Quests/Logic/TriggerTechBoost.inl"
#include "GameCore/Quests/Logic/ZoneDistrictType.inl"
#include "GameCore/Quests/Manager.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/PoolType.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/Instance.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/IGameInterface.hpp"
#include "au/GameEffects/Requirements/PlayerAlwaysAllowedCommemorationQuest.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b7170
const char * PlayerAlwaysAllowedCommemorationQuest::GetTypeName() { return "REQUIREMENT_PLAYER_ALWAYS_ALLOWED_COMMEMORATION_QUEST"; }

// Linux XP2 RVA 0x23b7180
void PlayerAlwaysAllowedCommemorationQuest::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b7240
// Linux XP2 RVA 0x23b72a0
PlayerAlwaysAllowedCommemorationQuest::~PlayerAlwaysAllowedCommemorationQuest() {
    m_OnCommemorationBegun.Unsubscribe();
}

// Linux XP2 RVA 0x23b7190
bool PlayerAlwaysAllowedCommemorationQuest::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnCommemorationBegun = signals.OnCommemorationBegun.Subscribe(
        // Linux XP2 RVA 0x24117d0
        [this](GameCore::CommemorationTypes eCommemoration, GameCore::PlayerTypes ePlayer) {
            OnCommemorationBegun(eCommemoration, ePlayer);
        });
    return true;
}

// Linux XP2 RVA 0x23b72c0
RequirementState PlayerAlwaysAllowedCommemorationQuest::Test() {
    const auto& object = GetContext();
    const auto* player = object->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* game = object->QueryInterface<IGameInterface>();
    if (!player || !game) return RequirementState::NotMet;
    if (game->GetGame()
        && GameCore::Game::Eras::Get().IsPlayerAlwaysAllowedCommemorationQuest(player->GetID())) {
        return RequirementState::Met;
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x23b7340
void PlayerAlwaysAllowedCommemorationQuest::OnCommemorationBegun(
    GameCore::CommemorationTypes, GameCore::PlayerTypes ePlayer) {
    const auto* player = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (player && player->GetID() == ePlayer) Invalidate();
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerAlwaysAllowedCommemorationQuest.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest>> autoregPlayerAlwaysAllowedCommemorationQuest;
}
