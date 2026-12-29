#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Quests.h"
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_BaseQuest.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Quest.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_QuestData.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Utilities.parts/CachedValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/CultureTourism.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsList.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/GrowthCity.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstanceID.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceYieldAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Population.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceLiberator.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceFounded.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceCulturalIdentity.inl"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionCombatBonus.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/TreasuryAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditDiplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/CultureAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditReligion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditTreasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditEspionage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Alive.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/FormationsAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/BoostSupportAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ErasAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/EspionageAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ReligionAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceResources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ScoringAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceCultureAI.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceScratch.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/HeroesAccess.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.parts/ManagerAccess.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.parts/Placement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionInCity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Quests.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Reconstruction/auto/GameCore/Reporting/Notification/Functions.inl"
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

} // namespace GameCore::Quests::Logic

namespace GameCore::Quests::Logic {
BaseQuest::BaseQuest() = default;
}
