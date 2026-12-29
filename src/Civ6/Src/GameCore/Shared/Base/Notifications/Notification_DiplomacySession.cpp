#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_DiplomacySession.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacySession.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeDeal.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Phase_Processor.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/ItemCreator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/ItemCreatorArray.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/ItemCreatorMap.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PendingDeal.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PendingDealList.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PlayerDeals.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PlayerDealsArray.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PlayerWorkingDeals.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PlayerWorkingDealsArray.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/WorkingDeal.hpp"
#include "Reconstruction/inc/GameCore/Diplomacy/Deal/_INTERNAL/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Captive.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Favor.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Gold.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Session.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeDemand.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyDeal.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

// Linux XP2 RVA 0x2d2bf30
bool GameCore::Reporting::Notification::DiplomacySession::IsDuplicate(const GameCore::Reporting::Notification::Instance &) const { return false; }

namespace GameCore::Reporting::Notification {

static PoolType ms_InstancePool;

// Linux XP2 RVA 0x2d2be30
bool DiplomacySession::IsValidForPhase() const {
    return Phase::Processor::IsAllowStrategicCommands(GetPlayerID());
}

// Linux XP2 RVA 0x2d2bb30
void DiplomacySession::Initialize(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    Instance::Initialize(eType, ePlayer, bIsAuto, pkParameters);
    m_bCanUserDismiss = false;
    m_bBlocksTurnAdvancement = false;
    m_iExpireOnTurnDelta = 0;
    m_eDefaultEndTurnBlockingType = EndTurnBlockingTypes::NO_ENDTURN_BLOCKING;
    m_kTarget = Player::ComponentID(GetOtherPlayer(), 0, Player::ComponentID::PLAYER);
}

// Linux XP2 RVA 0x2d2c450
void DiplomacySession::Register() {
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_DIPLOMACY_SESSION, &Create);
}

// Linux XP2 RVA 0x2d2c480
void DiplomacySession::Unregister() {
    ms_InstancePool.Clear();
}

// Linux XP2 RVA 0x2d2c180
void DiplomacySession::OnAdd() {
    Diplomacy::Deal::Manager::OnNotificationAdded(this);
}

// Linux XP2 RVA 0x2d2c430
Instance* DiplomacySession::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    return Instance::Create([](Notifications::Types) -> Instance* {
        return new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_NOTIFICATIONS("Notification_DiplomacySession.cpp"),
            350, 51, 0) DiplomacySession();
    },
        &ms_InstancePool, eType, ePlayer, bIsAuto, pkParameters);
}

// Linux XP2 RVA 0x2d2bdd0
PlayerTypes DiplomacySession::GetFromPlayer() const {
    const auto* value = m_kParameters.FindVariant(0x9c594aff);
    return value ? PlayerTypes(uint(*value)) : PlayerTypes::NO_PLAYER;
}

// Linux XP2 RVA 0x2d2be00
PlayerTypes DiplomacySession::GetToPlayer() const {
    const auto* value = m_kParameters.FindVariant(0x18383f56);
    return value ? PlayerTypes(uint(*value)) : PlayerTypes::NO_PLAYER;
}

// Linux XP2 RVA 0x2d2bb90
PlayerTypes DiplomacySession::GetOtherPlayer() const {
    const auto to = GetToPlayer();
    if (to == GetPlayerID()) return GetFromPlayer();
    return to;
}

// Linux XP2 RVA 0x2d2bed0
std::unique_ptr<Diplomacy::Statement::Instance> DiplomacySession::CreateStatement() const {
    if (m_kParameters.FindVariant(0xbaef29be)) {
        auto* statement = Diplomacy::Manager::Create(Diplomacy::Statement::Types::Type(uint(*m_kParameters.FindVariant(0xbaef29be))));
        if (!statement) return {};
        statement->FromVariants(m_kParameters);
        return std::unique_ptr<Diplomacy::Statement::Instance>(statement);
    }
    return {};
}

// Linux XP2 RVA 0x2d2be40
bool DiplomacySession::IsNeeded() const {
    const auto statement = CreateStatement();
    using Type = Diplomacy::Statement::Types::Type;
    if (!statement) return true;
    if (statement->GetType() == Type(0x84e9dc8a) ||
        statement->GetType() == Type(0x134ca13e)) {
        if (!static_cast<Diplomacy::Statement::MakeDeal*>(statement.get())->HasDealItems())
            return false;
    }
    return true;
}

// Linux XP2 RVA 0x2d2bf40
void DiplomacySession::ExpireIfSupersededBy(const Instance& entry) {
    if (Notifications::Types::NOTIFICATION_DIPLOMACY_SESSION != entry.GetType()) return;
    const auto& other = static_cast<const DiplomacySession&>(entry);
    const auto statement = other.GetStatementType();
    if (other.GetFromPlayer() != GetFromPlayer()) return;
    const auto group = Diplomacy::Statement::Groups::Group(0x54a5044);
    if (!Diplomacy::Manager::IsStatementTypeInGroup(statement, group) ||
        !Diplomacy::Manager::IsStatementTypeInGroup(GetStatementType(), group) ||
        GetAddedTurn() < other.GetAddedTurn()) m_bIsExpired = true;
}

// Linux XP2 RVA 0x2d2c190
void DiplomacySession::DismissMatching(const Diplomacy::Statement::Instance* statement) {
    DismissMatching(statement->GetFromPlayer(), statement);
    DismissMatching(statement->GetToPlayer(), statement);
}

// Linux XP2 RVA 0x2d2bfd0
void DiplomacySession::Activate(bool) {
    if (IsExpired()) return;
    const auto to = GetToPlayer();
    if (!Player::Manager::GetInstance().IsAlive(to)) return;
    const auto& player = Player::Manager::GetInstance().GetPlayer(to);
    if ((player.IsHuman() && Game::GetInstance().IsPaused()) || !player.IsTurnActive()) return;
    m_bIsExpired = true;
    ActivateStatement();
}

// Linux XP2 RVA 0x2d2c060
void DiplomacySession::ActivateStatement() const {
    const auto* value = m_kParameters.FindVariant(0xbaef29be);
    if (!value) return;
    auto* statement = Diplomacy::Manager::Create(Diplomacy::Statement::Types::Type(uint(*value)));
    if (!statement) return;
    statement->FromVariants(m_kParameters);
    Messages::DiplomacySession message(Diplomacy::Session::CommandTypes::Type(0x476d2e1a), statement);
    Messages::Manager::BroadcastMessage(message);
}

// Linux XP2 RVA 0x2d2c1c0
void DiplomacySession::DismissMatching(PlayerTypes player, const Diplomacy::Statement::Instance* statement) {
    eastl::list<Player::NotificationID> matches;
    Player::Manager::GetInstance().IsValid(player);
    const auto& kNotifications = Manager::Get().GetPlayerNotifications(player);
    for (auto* entry : kNotifications.GetList()) {
        if (entry->GetType() != Notifications::Types::NOTIFICATION_DIPLOMACY_SESSION) continue;
        const auto candidate = static_cast<DiplomacySession*>(entry)->CreateStatement();
        const auto* candidateStatement = candidate.get();
        if (candidateStatement && candidateStatement->GetFromPlayer() == statement->GetFromPlayer() &&
            candidateStatement->GetToPlayer() == statement->GetToPlayer() &&
            candidateStatement->GetType() == statement->GetType() &&
            candidateStatement->GetSubType() == statement->GetSubType()) {
            const auto id = entry->GetID();
            matches.push_back(id);
        }
    }
    for (auto& id : matches) Manager::Edit().Dismiss(id);
}

// Linux XP2 RVA 0x2d2bbc0
bool DiplomacySession::IsExpired() const {
    if (!m_bIsExpired) {
        const auto type = GetStatementType();
        const auto& players = Player::Manager::GetInstance();
        if (!players.IsAlive(GetFromPlayer()) && !players.IsAlive(GetToPlayer())) return true;
        if (!players.IsAlive(GetFromPlayer()) && uint(type) != 0x7ad627c) return true;
        const auto& toPlayer = players.GetPlayer(GetToPlayer());
        if (toPlayer.GetDiplomacy().IsAtWarWith(GetFromPlayer())) {
            const auto turn = Game::DiplomaticRelations::Get().GetWarChangedTurn(GetFromPlayer(), GetToPlayer());
            if (m_iAddedOnTurn < turn) return true;
            if (m_iAddedOnTurn == turn && !Diplomacy::Manager::IsStatementTypeInGroup(
                    type, Diplomacy::Statement::Groups::Group(0x54a5044))) return true;
        }
        const auto* value = m_kParameters.FindVariant(0xbaef29be);
        if (value) {
            const auto statementType = Diplomacy::Statement::Types::Type(uint(*value));
            if (statementType == Diplomacy::Statement::Types::Type(0x84e9dc8a)) {
                auto* statement = Diplomacy::Manager::Create(statementType);
                if (statement) {
                    statement->FromVariants(m_kParameters);
                    const auto& data = static_cast<Diplomacy::Statement::MakeDeal*>(statement)->GetDealData();
                    if (data.GetSize()) {
                        Diplomacy::Deal::Instance deal;
                        deal.FromVariants(data);
                        GetLock();
                        const bool valid = deal.IsValid(nullptr) == Diplomacy::Deal::ValidationResult::VALID;
                        ReleaseLock();
                        if (!valid) return true;
                    }
                }
            }
        }
    }
    return m_bIsExpired;
}

// Linux XP2 RVA 0x2d2bda0
Diplomacy::Statement::Types::Type DiplomacySession::GetStatementType() const {
    const auto* value = m_kParameters.FindVariant(0xbaef29be);
    return Diplomacy::Statement::Types::Type(value ? uint(*value) : uint(-1));
}

} // namespace GameCore::Reporting::Notification

GameCore::Reporting::Notification::DiplomacySession::DiplomacySession() : Instance(GameCore::Notifications::Types::NOTIFICATION_DIPLOMACY_SESSION) {}
