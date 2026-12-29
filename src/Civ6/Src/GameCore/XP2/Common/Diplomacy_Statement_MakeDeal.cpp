#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeDeal.parts/MakeDeal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.parts/Instance.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantModifierType.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValueType.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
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
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstanceProposal.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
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
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Session.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeDeal.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeDemand.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyDeal.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_DiplomacySession.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeDeal.parts/MakeDeal.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantType.auto.inl"

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x291a980
void MakeDeal::Process(Session::Instance* pkSession) {
    if (GetResponseType() == static_cast<ResponseTypes::Type>(0x7e9d1c4au)) {
        if (Player::Manager::GetInstance().GetPlayer(GetToPlayer()).IsAI()) {
            const auto sessionID = GetSessionID();
            auto* response = Instance::MakeResponse(static_cast<ResponseTypes::Type>(0xcaff10c3u));
            Manager::AddStatement(sessionID, response);
            return;
        }
        if (GetToPlayer() == Context::Globals::GetLocalPlayer() ||
            GetFromPlayer() == Context::Globals::GetLocalPlayer()) {
            if (m_kDeal.GetSize() != 0) {
                const auto fromPlayer = GetFromPlayer();
                const auto toPlayer = GetToPlayer();
                Deal::Manager::PrepareDealFromStatement(fromPlayer, toPlayer, m_kDeal);
            }

            ParameterMap parameters;
            ToVariants(parameters, pkSession);
            Reporting::Event::Send(0xfc731e25u, parameters);
        }
        return;
    } else if (GetToPlayer() == Context::Globals::GetLocalPlayer()) {
        if (m_kDeal.GetSize() != 0) {
            const auto fromPlayer = GetFromPlayer();
            const auto toPlayer = GetToPlayer();
            Deal::Manager::PrepareDealFromStatement(fromPlayer, toPlayer, m_kDeal);
        }

        if (GetDealAction() == Deal::ProposalAction::ADJUSTED ||
            GetDealAction() == Deal::ProposalAction::PROPOSED ||
            GetDealAction() == Deal::ProposalAction::DEMANDED ||
            GetDealAction() == Deal::ProposalAction::EQUALIZE ||
            GetDealAction() == Deal::ProposalAction::INSPECT) {
            if (!m_kDeal.GetSize()) {
                Manager::CloseSession(GetSessionID());
                return;
            }
        } else if (Player::Manager::GetInstance().IsHuman(GetFromPlayer())) {
            Manager::CloseSession(GetSessionID());
            return;
        }
        Instance::Process(pkSession);
        return;
    }

    if (GetFromPlayer() != Context::Globals::GetLocalPlayer()) return;

    if (GetResponseType() == static_cast<ResponseTypes::Type>(0x7332f7d6u)) {
        const bool toIsAI = Player::Manager::GetInstance().GetPlayer(GetToPlayer()).IsAI();
        const auto sessionID = GetSessionID();
        if (toIsAI) {
            auto* response = Instance::MakeResponse(static_cast<ResponseTypes::Type>(0x7332f7d6u),
                                                    static_cast<SubTypes::Type>(0xc20ef7ffu));
            Manager::AddStatement(sessionID, response);
        } else {
            Manager::CloseSession(sessionID);
        }
        return;
    }

    if (GetResponseType() == static_cast<ResponseTypes::Type>(0x164480cdu) ||
        GetResponseType() == static_cast<ResponseTypes::Type>(0x8fb405fdu)) {
        const auto initiatorType = GetInitiatorType();
        const auto sessionID = GetSessionID();
        if (initiatorType == static_cast<InitiatorTypes::Type>(0x58446a70u)) {
            const auto responseType = GetResponseType();
            auto* response = Instance::MakeResponse(responseType, static_cast<SubTypes::Type>(0x374a9ab5u));
            Manager::AddStatement(sessionID, response);
        } else {
            Manager::CloseSession(sessionID);
        }
        return;
    }

    Instance::Process(pkSession);
}

// Linux XP2 RVA 0x291ac50
void MakeDeal::ToVariants(ParameterMap& kMap, const Session::Instance* pkSession) const {
    Instance::ToVariants(kMap, pkSession);

    Data::TypedVariant dealParameters;
    auto* parameters = static_cast<Data::TypedVariantVectorMap*>(
        kMap.GetManager()->CreateVariantVectorMap(dealParameters));
    if (parameters) *parameters = m_kDeal;
    kMap.SetVariant(0x26f0905fu, static_cast<Data::TypedVariant&&>(dealParameters));
    kMap.SetVariant(0x3c255a0bu, static_cast<uint>(m_eAction));
    kMap.SetVariant(0xfe1e2e5du, static_cast<uint>(m_eRespondingToAction));
}

// Linux XP2 RVA 0x291ad10
void MakeDeal::FromVariants(const ParameterMap& kMap) {
    Instance::FromVariants(kMap);

    if (const auto* dealParameters = kMap.FindVariant(0x26f0905fu)) {
        if (const auto* parameters = static_cast<const Data::TypedVariantVectorMap*>(*dealParameters))
            m_kDeal = *parameters;
    }
    if (const auto* action = kMap.FindVariant(0x3c255a0bu))
        m_eAction = static_cast<Deal::ProposalAction>(static_cast<uint>(*action));
    if (const auto* respondingTo = kMap.FindVariant(0xfe1e2e5du))
        m_eRespondingToAction = static_cast<Deal::ProposalAction>(static_cast<uint>(*respondingTo));
}

// Linux XP2 RVA 0x291ada0
Instance* MakeDeal::MakeResponse(Deal::ProposalAction eAction,
                                Deal::ProposalAction eRespondingToAction,
                                const Deal::Instance& kDeal) const {
    auto* response = static_cast<MakeDeal*>(Instance::MakeResponse(
        ResponseTypes::Type::NONE, static_cast<SubTypes::Type>(0xb6fa1284u)));
    response->SetResponse(eAction, eRespondingToAction, kDeal);
    return response;
}

// Linux XP2 RVA 0x291ade0
void MakeDeal::SetResponse(Deal::ProposalAction eAction,
                           Deal::ProposalAction eRespondingToAction,
                           const Deal::Instance& kDeal) {
    auto subType = static_cast<SubTypes::Type>(0xb6fa1284u);
    auto responseType = static_cast<ResponseTypes::Type>(0);

    switch (eAction) {
    case Deal::ProposalAction::ACCEPTED: {
        const bool isHuman = Player::Manager::GetInstance().IsHuman(GetFromPlayer());
        responseType = static_cast<ResponseTypes::Type>(0x7332f7d6u);
        subType = isHuman ? static_cast<SubTypes::Type>(0xc20ef7ffu)
                          : static_cast<SubTypes::Type>(0x988a4fb4u);
        break;
    }
    case Deal::ProposalAction::REJECTED:
    case Deal::ProposalAction::REJECTED_PERMANENT: {
        const bool isHuman = Player::Manager::GetInstance().IsHuman(GetFromPlayer());
        responseType = static_cast<ResponseTypes::Type>(0x164480cdu);
        subType = isHuman ? static_cast<SubTypes::Type>(0x374a9ab5u)
                          : static_cast<SubTypes::Type>(0x6dce22feu);
        break;
    }
    case Deal::ProposalAction::ADJUSTED:
        Player::Manager::GetInstance().IsHuman(GetFromPlayer());
        responseType = static_cast<ResponseTypes::Type>(0x7332f7d6u);
        subType = static_cast<SubTypes::Type>(0x7332f7d6u);
        break;
    default:
        break;
    }

    SetResponseType(responseType);
    SetSubType(subType);
    SetDeal(kDeal);
    SetDealAction(eAction);
    SetRespondingToDealAction(eRespondingToAction);
}

// Linux XP2 RVA 0x291af20
bool MakeDeal::ActionRequiresResponse() const {
    if (GetDealAction() == Deal::ProposalAction::ADJUSTED ||
        GetDealAction() == Deal::ProposalAction::DEMANDED ||
        GetDealAction() == Deal::ProposalAction::PROPOSED ||
        GetDealAction() == Deal::ProposalAction::EQUALIZE ||
        GetDealAction() == Deal::ProposalAction::INSPECT)
        return true;
    return false;
}

// Linux XP2 RVA 0x291b120
Instance* MakeDeal::Create(Types::Type eStatementTypeID) {
    return new (Platform::GetMemBlockType(),
                C6_SRC_XP2_COMMON("Diplomacy_Statement_MakeDeal.cpp"),
                316, 51, 0) MakeDeal(eStatementTypeID);
}

// Linux XP2 RVA 0x291af10
Action::Types::Type MakeDeal::GetActionType() const { return Action::Types::Type::MAKE_DEAL; }

// Linux XP2 RVA 0x291af70
bool MakeDeal::IsValid() const { return true; }

// Linux XP2 RVA 0x291a930
MakeDeal::MakeDeal(Types::Type eType)
    : Instance(eType), m_eAction(Deal::ProposalAction::NONE),
      m_eRespondingToAction(Deal::ProposalAction::NONE) {}

// Linux XP2 RVA 0x291aee0
void MakeDeal::SetDeal(const Deal::Instance& kDeal) { kDeal.ToVariants(m_kDeal); }

// Linux XP2 RVA 0x291aef0
void MakeDeal::SetDealAction(Deal::ProposalAction eAction) { m_eAction = eAction; }

// Linux XP2 RVA 0x291af00
void MakeDeal::SetRespondingToDealAction(Deal::ProposalAction eAction) { m_eRespondingToAction = eAction; }

// Linux XP2 RVA 0x291b100
bool MakeDeal::HasDealItems() const { return m_kDeal.GetSize() != 0; }

// Linux XP2 RVA 0x291af80
void MakeDeal::SendNotification(const Session::Instance* pkSession, bool bIsProcessing) const {
    if (bIsProcessing) Deal::Manager::RemoveNotifications(GetFromPlayer(), GetToPlayer());
    else Instance::SendNotification(pkSession, bIsProcessing);
}

// Linux XP2 RVA 0x291b190
MakeDeal* MakeDeal::Create(PlayerTypes eFromPlayer, PlayerTypes eToPlayer, const Deal::Instance& kDeal, Deal::ProposalAction eAction, Deal::ProposalAction eRespondingToAction) {
    auto* statement = static_cast<MakeDeal*>(Create(Types::Type::MAKE_DEAL));
    statement->SetFromPlayer(eFromPlayer);
    statement->SetToPlayer(eToPlayer);
    statement->SetDeal(kDeal);
    statement->SetDealAction(eAction);
    statement->SetRespondingToDealAction(eRespondingToAction);
    return statement;
}

// Linux XP2 RVA 0x291b230
void MakeDeal::Register() {
    Manager::Register(Types::Type::MAKE_DEAL, &MakeDeal::Create);
    auto& manager = ::Data::TypedVariantManager::GetDefault();
    manager.RegisterKey("DealAction", ::Data::VariantValueType::dvt_UInt32, ::Data::VariantModifierType::dvt_NoModifiers);
    manager.RegisterKey("RespondingToDealAction", ::Data::VariantValueType::dvt_UInt32, ::Data::VariantModifierType::dvt_NoModifiers);
    manager.RegisterKey("DealParameters", ::Data::VariantValueType::dvt_char8, ::Data::VariantModifierType::dvt_NoModifiers);
}

// Linux XP2 RVA 0x291afc0
bool MakeDeal::GetNotificationText(Localization::String& kMessage, Localization::String& kSummary) const {
    const char* szSuffix = nullptr;
    if (GetDealAction() == Deal::ProposalAction::ADJUSTED)
        szSuffix = "ADJUSTED";
    else if (GetDealAction() == Deal::ProposalAction::DEMANDED)
        szSuffix = "DEMANDED";
    else if (GetDealAction() == Deal::ProposalAction::PROPOSED)
        szSuffix = "PROPOSED";
    else if (GetDealAction() == Deal::ProposalAction::EQUALIZE)
        szSuffix = "EQUALIZE";
    else if (GetDealAction() == Deal::ProposalAction::INSPECT)
        szSuffix = "INSPECT";
    else if (GetDealAction() == Deal::ProposalAction::CLOSED)
        szSuffix = "CLOSED";
    else if (GetResponseType() == ResponseTypes::Type::INITIAL)
        szSuffix = "INITIAL";
    else if (GetDealAction() == Deal::ProposalAction::ACCEPTED ||
             GetResponseType() == ResponseTypes::Type::POSITIVE)
        szSuffix = "POSITIVE";
    else if (GetDealAction() == Deal::ProposalAction::REJECTED ||
             GetResponseType() == ResponseTypes::Type::NEGATIVE ||
             GetDealAction() == Deal::ProposalAction::REJECTED_PERMANENT)
        szSuffix = "NEGATIVE";

    return GetDefaultNotificationText("MAKE_DEAL", szSuffix, kMessage, kSummary);
}

} // namespace GameCore::Diplomacy::Statement
