#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_DiplomacySession.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Player.parts/PlayerNotifications.inl"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacySession.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeDeal.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Phase_Processor.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstanceProposal.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeDeal.parts/MakeDeal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelationship.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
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
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeDemand.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyDeal.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeDeal.parts/MakeDeal.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelations.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/NotificationID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_DiplomacySession.inl"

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
