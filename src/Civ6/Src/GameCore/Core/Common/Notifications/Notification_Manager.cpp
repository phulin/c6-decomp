#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantKeyedContainer; }
namespace GameCore::Reporting::Notification { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Notifications.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Reporting::Notification {

using NotificationCreatorMap = eastl::hash_map<unsigned int, GameCore::Reporting::Notification::Instance *(*)(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, const ::Data::TypedVariantKeyedContainer *), eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>;

} // namespace GameCore::Reporting::Notification

#include <EASTL/hash_map.h>
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Notification.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Player.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/GameValues.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/PlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/MapAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/PlayerID.inl"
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
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/TreasuryAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditDiplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/CultureAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Player.parts/PlayerNotifications.inl"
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
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/NotificationID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.inl"

namespace Serialization {
OStream& operator<<(OStream&, const GameCore::Reporting::Notification::PlayerNotifications&);
IStream& operator>>(IStream&, GameCore::Reporting::Notification::PlayerNotifications&);
}

namespace GameCore::Reporting::Notification {

const int CurrentVersion = 1;

// Linux XP2 RVA 0x2d2f900
void Manager::RegisterParameters() {
    GameCore::Utilities::RegisterAlias(0xc4d568d1, GameCore::Utilities::MakeHash("Message"));
    GameCore::Utilities::RegisterAlias(0xd0aca1c8, GameCore::Utilities::MakeHash("Summary"));
}

uint Manager::ms_uiComponentIndex = ~0u;
uint Manager::ms_uiComponentID;

static eastl::hash_map<uint, NotificationCreatorFunc*> ms_kNotificationCreatorMap;

// Linux XP2 RVA 0x2d2ec40
const Manager& Manager::Get() {
    return *static_cast<const Manager*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2d2ec60
Manager& Manager::Edit() {
    return *static_cast<Manager*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2d2ec80
void Manager::RegisterComponent(const char* pszComponentID, Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x2d2ee00
void Manager::Initialize(Game::IInstance* pkParent) {
    m_pkParent = pkParent;
    m_apPlayerNotifications.clear();
    using PlayerNotificationsBase = decltype(m_apPlayerNotifications)::base_type;
    for (int i = 0; i < int(PlayerTypes::MAX_PLAYERS); ++i)
        static_cast<PlayerNotificationsBase&>(m_apPlayerNotifications).push_back(
            PlayerNotificationsPtr(CreatePlayerNotification()));
    for (int i = 0; i < int(PlayerTypes::MAX_PLAYERS); ++i)
        m_apPlayerNotifications[i]->Initialize(PlayerTypes(i));
    RegisterNotifications();
    RegisterParameters();
}

// Linux XP2 RVA 0x2d2eef0
void Manager::Uninitialize() {
    for (int i = 0; i < int(PlayerTypes::MAX_PLAYERS); ++i)
        m_apPlayerNotifications[i]->Uninitialize();
    m_apPlayerNotifications.clear();
    UnregisterNotifications();
}

// Linux XP2 RVA 0x2d2ef40
bool Manager::IsInitialized() const {
    return m_apPlayerNotifications.size() != 0;
}

// Linux XP2 RVA 0x2d2f000
bool Manager::AcceptsNotifications(PlayerTypes ePlayer) const {
    return IsInitialized() && !Game::GetInstance().IsUninitializing() &&
        Context::Globals::GetConfiguration()->GetPlayerConfiguration(uint(ePlayer)).IsHuman();
}

// Linux XP2 RVA 0x2d2f040
Player::ComponentID Manager::Send(PlayerTypes ePlayer, const Instance& kEntry) {
    if (!IsInitialized()) return {};
    if (Game::GetInstance().IsUninitializing()) return {};
    const auto* row = Definitions::GetNotificationDefinitions().Find(uint(kEntry.GetType()));
    if (!AcceptsNotifications(ePlayer) || !row) return {};
    auto& list = EditPlayerNotifications(ePlayer);
    if (list.IsRedundant(kEntry)) return {};
    auto* entry = Create(kEntry.GetType(), PlayerTypes::NO_PLAYER, false, nullptr);
    *entry = kEntry;
    return list.Add(entry);
}

// Linux XP2 RVA 0x2d2f120
Player::ComponentID Manager::Send(PlayerTypes ePlayer, Instance* pkEntry) {
    if (!pkEntry) return {};
    if (IsInitialized() && !Game::GetInstance().IsUninitializing()) {
        const auto* row = Definitions::GetNotificationDefinitions().Find(uint(pkEntry->GetType()));
        if (AcceptsNotifications(ePlayer) && row) {
            auto& list = EditPlayerNotifications(ePlayer);
            pkEntry->SetPlayerID(ePlayer);
            if (!list.IsRedundant(*pkEntry)) return list.Add(pkEntry);
        }
    }
    pkEntry->Release();
    return {};
}

// Linux XP2 RVA 0x2d2f1f0
Player::ComponentID Manager::Send(PlayerTypes ePlayer, Notifications::Types eType, uint) {
    if (!Definitions::GetNotificationDefinitions().Find(uint(eType)) || !AcceptsNotifications(ePlayer))
        return {};
    return Send(ePlayer, Create(eType, PlayerTypes::NO_PLAYER, false, nullptr));
}

// Linux XP2 RVA 0x2d2f270
bool Manager::Activate(const Player::ComponentID& kID) {
    if (!kID.IsValid() || kID.GetType() != Player::ComponentID::PLAYER_NOTIFICATION) return false;
    return EditPlayerNotifications(kID.GetPlayer()).Activate(kID.GetID(), false);
}

// Linux XP2 RVA 0x2d2f2d0
bool Manager::Dismiss(const Player::ComponentID& kID) {
    if (!kID.IsValid() || kID.GetType() != Player::ComponentID::PLAYER_NOTIFICATION) return false;
    return EditPlayerNotifications(kID.GetPlayer()).Dismiss(kID.GetID());
}

// Linux XP2 RVA 0x2d2f360
void Manager::Update(PlayerTypes ePlayer) {
    SendAutoNotify(ePlayer);
    if (!Context::Globals::GetConfiguration()->IsPlayByCloud() ||
        (m_pkParent && static_cast<Game::Instance*>(m_pkParent)->GetLocalPlayer() == ePlayer))
        ProcessAutoActivate(ePlayer);
    DismissExpired(ePlayer);
    Cleanup(ePlayer);
}

// Linux XP2 RVA 0x2d2f330
EndTurnBlockingTypes Manager::GetEndTurnBlocking(PlayerTypes ePlayer) const {
    return GetPlayerNotifications(ePlayer).GetEndTurnBlocking();
}

// Linux XP2 RVA 0x2d2f350
const PlayerNotifications& Manager::GetPlayerNotifications(const PlayerTypes ePlayer) const {
    return *m_apPlayerNotifications[uint(ePlayer)];
}

// Linux XP2 RVA 0x2d2f3d0
Instance* Manager::Find(const Player::ComponentID& kID) {
    if (!kID.IsValid() || kID.GetType() != Player::ComponentID::PLAYER_NOTIFICATION) return nullptr;
    return EditPlayerNotifications(kID.GetPlayer()).Find(kID.GetID());
}

// Linux XP2 RVA 0x2d2f430
Instance* Manager::FindEndTurnBlocking(EndTurnBlockingTypes eBlockingType, PlayerTypes ePlayer) {
    if (ePlayer != PlayerTypes::NO_PLAYER) return EditPlayerNotifications(ePlayer).FindEndTurnBlocking(eBlockingType);
    return nullptr;
}

// Linux XP2 RVA 0x2d2f450
bool Manager::HasEndTurnBlocking(EndTurnBlockingTypes eBlockingType, PlayerTypes ePlayer) const {
    if (ePlayer != PlayerTypes::NO_PLAYER) return GetPlayerNotifications(ePlayer).HasEndTurnBlocking(eBlockingType);
    return false;
}

// Linux XP2 RVA 0x2d2f480
Instance* Manager::FindType(Notifications::Types eType, PlayerTypes ePlayer) {
    if (ePlayer != PlayerTypes::NO_PLAYER) return EditPlayerNotifications(ePlayer).FindType(eType);
    return nullptr;
}

// Linux XP2 RVA 0x2d2f700
Instance* Manager::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    if (!IsInitialized() || Game::GetInstance().IsUninitializing()) return nullptr;
    const auto it = ms_kNotificationCreatorMap.find(uint(eType));
    if (it != ms_kNotificationCreatorMap.end() && (*it).second)
        if (auto* entry = (*it).second(eType, ePlayer, bIsAuto, pkParameters)) return entry;
    return Instance::Create(eType, ePlayer, bIsAuto, pkParameters);
}

// Linux XP2 RVA 0x2d2f7d0
bool Manager::Register(Notifications::Types eType, NotificationCreatorFunc* pFunc) {
    NotificationCreatorFunc* const creator = pFunc;
    const uint type = uint(eType);
    eastl::pair<const uint, NotificationCreatorFunc*> value(type, creator);
    ms_kNotificationCreatorMap.insert(value);
    return true;
}

// Linux XP2 RVA 0x2d2f690
void Manager::RestoreVisualState(PlayerTypes ePlayer) {
    if (ePlayer == PlayerTypes::NO_PLAYER) return;
    EditPlayerNotifications(ePlayer).RestoreVisualState();
    if (Context::Globals::GetConfiguration()->IsPlayByCloud() &&
        m_pkParent && static_cast<Game::Instance*>(m_pkParent)->GetLocalPlayer() == ePlayer)
        ProcessAutoActivate(ePlayer);
}

// Linux XP2 RVA 0x2d2f820
bool Manager::Read(Serialization::IStream& loadFrom) {
    int version;
    loadFrom >> version;
    int playerCount;
    loadFrom >> playerCount;
    for (int i = 0; i < playerCount && i < int(PlayerTypes::MAX_PLAYERS); ++i)
        loadFrom >> EditPlayerNotifications(PlayerTypes(i));
    return true;
}

// Linux XP2 RVA 0x2d2f890
bool Manager::Write(Serialization::OStream& writeTo) {
    writeTo << CurrentVersion;
    int playerCount = int(PlayerTypes::MAX_PLAYERS);
    writeTo << playerCount;
    for (int i = 0; i < int(PlayerTypes::MAX_PLAYERS); ++i)
        writeTo << EditPlayerNotifications(PlayerTypes(i));
    return true;
}

// Linux XP2 RVA 0x2d2ef80
PlayerNotifications* Manager::CreatePlayerNotification() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_CORE_COMMON_NOTIFICATIONS("Notification_Manager.cpp"),
        114, 51, 0) PlayerNotifications();
}

// Linux XP2 RVA 0x2d2f4a0
void Manager::DismissExpired(PlayerTypes ePlayer) {
    EditPlayerNotifications(ePlayer).DismissExpired();
}

// Linux XP2 RVA 0x2d2f4b0
void Manager::SendAutoNotify(PlayerTypes ePlayer) {
    if (!AcceptsNotifications(ePlayer)) return;
    const auto& notifications = Definitions::GetNotificationDefinitions();
    const auto end = notifications.end();
    auto it = notifications.begin();
    for (; end != it; ++it) {
        if (!(*it)->IsAutoNotify()) continue;
        const auto typeHash = (*it)->GetTypeHash();
        auto* entry = Create(Notifications::Types(typeHash), ePlayer, true, nullptr);
        if (!entry) continue;
        auto& list = EditPlayerNotifications(ePlayer);
        if (!list.IsRedundant(*entry)) {
            entry->InitializeText();
            list.Add(entry);
        } else {
            entry->Release();
        }
    }
}

// Linux XP2 RVA 0x2d2f5a0
void Manager::ProcessAutoActivate(PlayerTypes ePlayer) {
    const auto* config = Context::Globals::GetConfiguration();
    if (!AcceptsNotifications(ePlayer) || !Player::Manager::GetInstance().GetPlayer(ePlayer).IsTurnActive()) return;
    auto& list = EditPlayerNotifications(ePlayer);
    using Severity = Notifications::Severity::Types;
    const auto minimum = config->IsNetworkMultiplayer() ? Severity::VERY_HIGH : Severity::LOW;
    while (auto* entry = list.FindAutoActivate(minimum)) {
        if (entry->IsLocked()) break;
        entry->Activate(false);
    }
}

// Linux XP2 RVA 0x2d2f640
void Manager::Cleanup(PlayerTypes ePlayer) {
    EditPlayerNotifications(ePlayer).Cleanup();
}

// Linux XP2 RVA 0x2d2f650
bool Manager::RestoreVisualState(GameCore::Game::Component::VisualStateSequence eSequence) {
    if (eSequence == GameCore::Game::Component::VisualStateSequence::PostPlayer)
        RestoreVisualState(static_cast<Game::Instance*>(m_pkParent)->GetLocalPlayer());
    return true;
}

Manager::Manager() = default;
}

namespace GameCore::Reporting::Notification {
Manager::~Manager() = default;
}

namespace GameCore::Reporting::Notification {

// Linux XP2 RVA 0x2d2ed00
Manager* Manager::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_CORE_COMMON_NOTIFICATIONS("Notification_Manager.cpp"),
        46, 51, 0) Manager();
}

} // namespace GameCore::Reporting::Notification

// Linux XP2 RVA 0x2d2ef30
void GameCore::Reporting::Notification::Manager::Reset() {
}

namespace GameCore::Reporting::Notification {

// Linux XP2 RVA 0x2d2ef60
void Manager::RegisterNotifications() {
    Instance::RegisterDefault();
}

// Linux XP2 RVA 0x2d2ef70
void Manager::UnregisterNotifications() {
    Instance::UnregisterDefault();
}

} // namespace GameCore::Reporting::Notification
