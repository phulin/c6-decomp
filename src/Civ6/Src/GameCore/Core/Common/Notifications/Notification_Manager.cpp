#include <EASTL/hash_map.h>
#include <EASTL/utility.h>
#include "CivTech/SDKSources/EASTL/EASTL/functional.h"

namespace Data { class TypedVariantKeyedContainer; }
namespace GameCore::Reporting::Notification { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Notifications.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Reporting::Notification {

using NotificationCreatorMap = eastl::hash_map<unsigned int, GameCore::Reporting::Notification::Instance *(*)(GameCore::Notifications::Types, GameCore::PlayerTypes, bool, const ::Data::TypedVariantKeyedContainer *), eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>;

} // namespace GameCore::Reporting::Notification

#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Notification.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Player.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

static constexpr const char* kSourceFile = C6_GAME_FILE(R"(Core\Common\Notifications\Notification_Manager.cpp)", "Core/Common/Notifications/Notification_Manager.cpp");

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
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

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
    if (IsInitialized() && !Game::GetInstance().IsUninitializing())
        return Context::Globals::GetConfiguration()->GetPlayerConfiguration(uint(ePlayer)).IsHuman();
    return false;
}

// Linux XP2 RVA 0x2d2f040
Player::ComponentID Manager::Send(PlayerTypes ePlayer, const Instance& kEntry) {
    if (IsInitialized() && !Game::GetInstance().IsUninitializing()) {
        const auto& definitions = Definitions::GetNotificationDefinitions();
        const auto* row = definitions.Find(uint(kEntry.GetType()));
        if (AcceptsNotifications(ePlayer) && row != nullptr) {
            auto& list = EditPlayerNotifications(ePlayer);
            if (!list.IsRedundant(kEntry)) {
                auto* entry = Create(kEntry.GetType(), PlayerTypes::NO_PLAYER, false, nullptr);
                *entry = kEntry;
                return list.Add(entry);
            }
        }
    }
    return {};
}

// Linux XP2 RVA 0x2d2f120
Player::ComponentID Manager::Send(PlayerTypes ePlayer, Instance* pkEntry) {
    if (pkEntry != nullptr) {
        if (IsInitialized() && !Game::GetInstance().IsUninitializing()) {
            const auto& definitions = Definitions::GetNotificationDefinitions();
            const auto* row = definitions.Find(uint(pkEntry->GetType()));
            if (AcceptsNotifications(ePlayer) && row != nullptr) {
                auto& list = EditPlayerNotifications(ePlayer);
                pkEntry->SetPlayerID(ePlayer);
                if (!list.IsRedundant(*pkEntry)) {
                    return list.Add(pkEntry);
                }
            }
        }
        pkEntry->Release();
    }
    return {};
}

// Linux XP2 RVA 0x2d2f1f0
Player::ComponentID Manager::Send(PlayerTypes ePlayer, Notifications::Types eType, uint) {
    const auto& definitions = Definitions::GetNotificationDefinitions();
    if (!definitions.Find(uint(eType)) || !AcceptsNotifications(ePlayer))
        return {};
    return Send(ePlayer, Create(eType, PlayerTypes::NO_PLAYER, false, nullptr));
}

// Linux XP2 RVA 0x2d2f270
bool Manager::Activate(const Player::ComponentID& kID) {
    if (!kID.IsValid() || kID.GetType() != Player::ComponentID::PLAYER_NOTIFICATION) return false;
    auto& notifications = EditPlayerNotifications(kID.GetPlayer());
    const auto notificationID = kID.GetID();
    return notifications.Activate(notificationID, false);
}

// Linux XP2 RVA 0x2d2f2d0
bool Manager::Dismiss(const Player::ComponentID& kID) {
    if (!kID.IsValid() || kID.GetType() != Player::ComponentID::PLAYER_NOTIFICATION) return false;
    auto& notifications = EditPlayerNotifications(kID.GetPlayer());
    const auto notificationID = kID.GetID();
    return notifications.Dismiss(notificationID);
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
#ifdef _MSC_VER
    if (static_cast<uint>(ePlayer) < m_apPlayerNotifications.size()) {
        const auto& kNotifications = GetPlayerNotifications(ePlayer);
        return kNotifications.GetEndTurnBlocking();
    }
    return static_cast<EndTurnBlockingTypes>(0);
#else
    const auto& kNotifications = GetPlayerNotifications(ePlayer);
    return kNotifications.GetEndTurnBlocking();
#endif
}

// Linux XP2 RVA 0x2d2f350
const PlayerNotifications& Manager::GetPlayerNotifications(const PlayerTypes ePlayer) const {
    return *m_apPlayerNotifications[uint(ePlayer)];
}

// Linux XP2 RVA 0x2d2f3d0
Instance* Manager::Find(const Player::ComponentID& kID) {
    if (!kID.IsValid() || kID.GetType() != Player::ComponentID::PLAYER_NOTIFICATION) return nullptr;
    auto& notifications = EditPlayerNotifications(kID.GetPlayer());
    const auto notificationID = kID.GetID();
    return notifications.Find(notificationID);
}

// Linux XP2 RVA 0x2d2f430
Instance* Manager::FindEndTurnBlocking(EndTurnBlockingTypes eBlockingType, PlayerTypes ePlayer) {
    if (ePlayer != PlayerTypes::NO_PLAYER) return EditPlayerNotifications(ePlayer).FindEndTurnBlocking(eBlockingType);
    return nullptr;
}

// Linux XP2 RVA 0x2d2f450
bool Manager::HasEndTurnBlocking(EndTurnBlockingTypes eBlockingType, PlayerTypes ePlayer) const {
#ifdef _MSC_VER
    if (static_cast<uint>(ePlayer) < m_apPlayerNotifications.size()) {
#else
    if (ePlayer != PlayerTypes::NO_PLAYER) {
#endif
        const auto& kNotifications = GetPlayerNotifications(ePlayer);
        return kNotifications.HasEndTurnBlocking(eBlockingType);
    }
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
    for (int i = 0; i < int(PlayerTypes::MAX_PLAYERS) && i < playerCount; ++i)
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
        kSourceFile,
        C6_SOURCE_LINE(114, 115), 51, 0) PlayerNotifications();
}

// Linux XP2 RVA 0x2d2f4a0
void Manager::DismissExpired(PlayerTypes ePlayer) {
    EditPlayerNotifications(ePlayer).DismissExpired();
}

// Linux XP2 RVA 0x2d2f4b0
void Manager::SendAutoNotify(PlayerTypes ePlayer) {
    if (!AcceptsNotifications(ePlayer)) return;
    const auto& notifications = Definitions::GetNotificationDefinitions();
    for (const auto& definition : notifications) {
        if (!definition->IsAutoNotify()) continue;
        const auto typeHash = definition->GetTypeHash();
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
    const auto& kConfiguration = *Context::Globals::GetConfiguration();
    if (AcceptsNotifications(ePlayer)) {
        if (Player::Manager::GetInstance().GetPlayer(ePlayer).IsTurnActive()) {
            auto& kNotifications = EditPlayerNotifications(ePlayer);
            // Only the most urgent notifications interrupt a network game.
            auto eAtOrAbove = Notifications::Severity::Types::LOW;
            if (kConfiguration.IsNetworkMultiplayer()) eAtOrAbove = Notifications::Severity::Types::VERY_HIGH;
            Instance* pkInstance;
            do {
                pkInstance = kNotifications.FindAutoActivate(eAtOrAbove);
                if (pkInstance) {
                    if (pkInstance->IsLocked()) break;
                    pkInstance->Activate(false);
                }
            } while (pkInstance);
        }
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
        kSourceFile,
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
