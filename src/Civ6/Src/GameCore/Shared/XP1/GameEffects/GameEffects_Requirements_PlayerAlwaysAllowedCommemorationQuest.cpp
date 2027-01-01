#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerAlwaysAllowedCommemorationQuest.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Quest.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"

#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"

#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_ClearBarbarianCamp.h"

#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_ConvertCapitalToReligion.h"

#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_RecruitGreatPersonClass.h"

#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_SendTradeRoute.h"

#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_TrainUnitType.h"

#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_TriggerCivicBoost.h"

#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_TriggerTechBoost.h"

#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_ZoneDistrictType.h"

#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"

#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b7170
const char * PlayerAlwaysAllowedCommemorationQuest::GetTypeName() { return "REQUIREMENT_PLAYER_ALWAYS_ALLOWED_COMMEMORATION_QUEST"; }

// Linux XP2 RVA 0x23b7180
void PlayerAlwaysAllowedCommemorationQuest::GetTypeInfo(GameEffects::TypeInfo &) {}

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

// Linux XP2 RVA 0x23b7240
// Linux XP2 RVA 0x23b72a0
PlayerAlwaysAllowedCommemorationQuest::~PlayerAlwaysAllowedCommemorationQuest() {
    m_OnCommemorationBegun.Unsubscribe();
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

namespace {

GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerAlwaysAllowedCommemorationQuest>> autoregPlayerAlwaysAllowedCommemorationQuest;

} // namespace
