#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Quests.h"
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_BaseQuest.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Quest.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_QuestData.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c94c80
// Linux XP2 RVA 0x2c94cf0
BaseQuest::~BaseQuest() {
    m_OnWarDeclaredHandle.Unsubscribe();
    m_OnPlayerDestroyedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2c94d00
QuestTypes BaseQuest::GetType() const {
    const auto* info = Definitions::GetQuestDefinitions().Find(Utilities::MakeHash(GetTypeName()));
    return info ? QuestTypes(info->GetCollectionIndex()) : QuestTypes::NO_QUEST;
}

// Linux XP2 RVA 0x2c94d50
void BaseQuest::GetName(const QuestData&, String::Basic& text) const {
    text = "";
    const auto* quest = Definitions::GetQuestDefinitions().Find(
        Utilities::MakeHash(GetTypeName()));
    if (quest) text = Localization::Lookup(quest->GetName()).toUTF8();
}

// Linux XP2 RVA 0x2c94df0
void BaseQuest::GetDescription(const QuestData&, String::Basic& text) const {
    text = "";
    const auto* quest = Definitions::GetQuestDefinitions().Find(
        Utilities::MakeHash(GetTypeName()));
    if (quest) text = Localization::Lookup(quest->GetDescription()).toUTF8();
}

// Linux XP2 RVA 0x2c94e90
void BaseQuest::GetReward(const QuestData&, String::Basic& text) const {
    text = "";
    const auto* quest = Definitions::GetQuestDefinitions().Find(
        Utilities::MakeHash(GetTypeName()));
    if (!quest) return;
    if (quest->GetInstanceReward()) {
        auto localized = Localization::Lookup(quest->GetInstanceReward());
        localized << 1;
        text = localized.toUTF8();
    } else {
        text = Localization::Lookup(quest->GetReward()).toUTF8();
    }
}

// Linux XP2 RVA 0x2c94f80
void BaseQuest::SubscribeToSignals() {
    auto* signals = &Context::Globals::GetGame()->GetSignals();
    m_OnWarDeclaredHandle = signals->OnWarDeclared.Subscribe(
        Message::Slot(this, &BaseQuest::OnWarDeclared));
    m_OnPlayerDestroyedHandle = signals->OnPlayerDestroyed.Subscribe(
        Message::Slot(this, &BaseQuest::OnPlayerDestroyed));
    SubscribeToSignals_Impl();
}

// Linux XP2 RVA 0x2c95230
bool BaseQuest::IsValidToStartQuest(PlayerTypes eClient, PlayerTypes eActor) const {
    if (QuestTypes::NO_QUEST == GetType()) return false;
    if (eClient == PlayerTypes::NO_PLAYER || eActor == PlayerTypes::NO_PLAYER) return false;
    if (eClient == eActor) return false;
    const auto& client = Context::Globals::GetPlayer(eClient);
    const auto& actor = Context::Globals::GetPlayer(eActor);
    if (client.IsAlive() && actor.IsAlive() && client.GetQuests().CanProposeQuests() &&
           actor.GetQuests().CanCompleteQuests() && client.GetDiplomacy().HasMet(eActor) &&
           !client.GetDiplomacy().IsAtWarWith(eActor)) return IsValidToStartQuest_Impl(eClient, eActor);
    return false;
}

// Linux XP2 RVA 0x2c95310
void BaseQuest::StartQuest(QuestData& questData, PlayerTypes client, PlayerTypes actor, int id) {
    if (questData.m_eState == QuestStates::INACTIVE && IsValidToStartQuest(client, actor)) {
        questData.m_eState = QuestStates::ACTIVE;
        questData.m_eClient = client;
        questData.m_eActor = actor;
        questData.m_eType = GetType();
        questData.m_iID = id;
        questData.m_iTurnStarted = Context::Globals::GetGame()->GetCurrentGameTurn();
        StartQuest_Impl(questData, client, actor);
        Reporting::Event::Send(0xd7111ffdu,
                               int(questData.m_eClient), int(questData.m_eActor));

        auto message = Localization::Lookup("LOC_NOTIFICATION_CITYSTATE_QUEST_GIVEN_MESSAGE");
        auto summary = Localization::Lookup("LOC_NOTIFICATION_CITYSTATE_QUEST_GIVEN_SUMMARY");
        auto& player = Context::Globals::GetPlayer(client);
        summary << player.GetCivilizationDescription();
        String::Basic questName;
        GetName(questData, questName);
        summary << questName.c_str();
        PlotCoord location;
        if (player.GetCities().GetCapitalCity())
            location = player.GetCities().GetCapitalCity()->GetLocation();
        Reporting::Notification::Send(
            actor, 0xf7f19007u,
            Player::ComponentID(client, 0, Player::ComponentID::PLAYER), location, message, summary);
    }
}

// Linux XP2 RVA 0x2c95530
bool BaseQuest::CompleteQuest(QuestData& questData) {
    if (questData.m_eState == QuestStates::ACTIVE) {
        questData.m_eState = QuestStates::COMPLETED;
        questData.m_iTurnCompleted = Context::Globals::GetGame()->GetCurrentGameTurn();
        Reporting::Event::Send(0xd7111ffdu,
                               int(questData.m_eClient), int(questData.m_eActor));

        auto message = Localization::Lookup("LOC_NOTIFICATION_CITYSTATE_QUEST_COMPLETED_MESSAGE");
        auto summary = Localization::Lookup("LOC_NOTIFICATION_CITYSTATE_QUEST_COMPLETED_SUMMARY");
        auto& player = Context::Globals::GetPlayer(questData.m_eClient);
        summary << player.GetCivilizationDescription();
        String::Basic questReward;
        GetReward(questData, questReward);
        summary << questReward.c_str();
        PlotCoord location;
        if (player.GetCities().GetCapitalCity())
            location = player.GetCities().GetCapitalCity()->GetLocation();
        Reporting::Notification::Send(
            questData.m_eActor, 0xa2fb7757u,
            Player::ComponentID(questData.m_eClient, 0, Player::ComponentID::PLAYER), location, message, summary);
        CompleteQuest_Impl(questData);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c95710
void BaseQuest::CancelQuest(Quests::QuestData & kQuestData) {
    if (kQuestData.m_eState != QuestStates::ACTIVE) return;
    kQuestData.m_eState = QuestStates::CANCELLED;
    CancelQuest_Impl(kQuestData);
    Reporting::Event::Send(0xd7111ffdu, int(kQuestData.m_eClient), int(kQuestData.m_eActor));
}

// Linux XP2 RVA 0x2c950f0
void BaseQuest::OnWarDeclared(const Player::Instance * pAttacker, const Player::Instance * pDefender, WarTypes eWarType, bool bIsJointWar) {
    for (auto& q : Manager::Edit().GetCurrentQuestData()) {
        if (q.m_eType == GetType() &&
            ((pAttacker->GetID() == q.m_eActor && pDefender->GetID() == q.m_eClient) ||
             (pAttacker->GetID() == q.m_eClient && pDefender->GetID() == q.m_eActor)))
            CancelQuest(q);
    }
}

// Linux XP2 RVA 0x2c951a0
void BaseQuest::OnPlayerDestroyed(const Player::Instance * pPlayer) {
    for (auto& q : Manager::Edit().GetCurrentQuestData()) {
        if (q.m_eType == GetType() && (pPlayer->GetID() == q.m_eActor || pPlayer->GetID() == q.m_eClient))
            CancelQuest(q);
    }
}

BaseQuest::BaseQuest() = default;
}
