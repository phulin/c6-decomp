#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.parts/Instance.inl"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantModifierType.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValueType.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_StatementResult.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Session.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"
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
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Session.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Reconstruction/auto/GameCore/Reporting/Notification/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/GameValues.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/PlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/MapAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/PlayerID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x29180d0
Instance::Instance(Types::Type eType)
    : m_eType(eType), m_eSubType(SubTypes::Type::NONE), m_eInitiator(PlayerTypes::NO_PLAYER),
      m_eFromPlayer(PlayerTypes::NO_PLAYER), m_eToPlayer(PlayerTypes::NO_PLAYER), m_idSession(~0u),
      m_eFromPlayerMood(MoodTypes::Type::UNDEFINED), m_eToPlayerMood(MoodTypes::Type::UNDEFINED),
      m_eResponseType(ResponseTypes::Type::NONE) {}

// Linux XP2 RVA 0x2918130
PlayerTypes Instance::GetOtherPlayer(PlayerTypes ePlayer) const { return GetFromPlayer() == ePlayer ? GetToPlayer() : GetFromPlayer(); }

// Linux XP2 RVA 0x2918160
InitiatorTypes::Type Instance::GetInitiatorType() const {
    const auto& players = Player::Manager::GetInstance();
    if (!players.IsValid(GetInitiator())) return InitiatorTypes::Type::NO_INITIATOR_TYPE;
    return players.GetPlayer(GetInitiator()).IsHuman() ? InitiatorTypes::Type::HUMAN : InitiatorTypes::Type::AI;
}

// Linux XP2 RVA 0x29181c0
void Instance::Process(GameCore::Diplomacy::Session::Instance* pkSession) {
    if (GetResponseType() == ResponseTypes::Type::INITIAL) {
        if (Player::Manager::GetInstance().GetPlayer(GetToPlayer()).IsHuman() &&
            GetFromPlayer() == GameCore::Context::Globals::GetLocalPlayer()) {
            Manager::CloseSession(GetSessionID());
            return;
        }
    }
    if (GetToPlayer() == GameCore::Context::Globals::GetLocalPlayer()) {
        ParameterMap kParameters;
        ToVariants(kParameters, pkSession);
        GameCore::Reporting::Event::Send(0xfc731e25u, kParameters);
    }
}

// Linux XP2 RVA 0x2918290
void Instance::ToVariants(ParameterMap& kMap, const GameCore::Diplomacy::Session::Instance* pkSession) const {
    kMap.SetVariant(0xbaef29beu, static_cast<uint>(m_eType));
    kMap.SetVariant(0x1226a98fu, static_cast<uint>(m_eSubType));
    kMap.SetVariant(0x381588cbu, static_cast<int>(m_eInitiator));
    kMap.SetVariant(0x9c594affu, static_cast<int>(m_eFromPlayer));
    kMap.SetVariant(0x18383f56u, static_cast<int>(m_eToPlayer));
    kMap.SetVariant(0x7f30e862u, m_idSession);
    kMap.SetVariant(0xb387e941u, static_cast<uint>(m_eFromPlayerMood));
    kMap.SetVariant(0x47ed08aau, static_cast<uint>(m_eToPlayerMood));
    kMap.SetVariant(0x9bba1fc1u, static_cast<uint>(m_eResponseType));
    kMap.SetVariant(0xec12c74au, static_cast<uint>(m_xAiStateInformation.iStatementReasonHash));
    kMap.SetVariant(0xaa26a82au, m_xAiStateInformation.iModifierHash);
    if (pkSession) {
        const auto* previous = pkSession->GetResponseStatement(GetToPlayer());
        kMap.SetVariant(0x27035944u, !previous || previous->GetType() != GetType());
        kMap.SetVariant(0x9ec5f4e8u,
                        pkSession->GetStatementCount(GetToPlayer(), GameCore::Diplomacy::ANY_DIRECTION));
    }
}

// Linux XP2 RVA 0x2918420
void Instance::FromVariants(const ParameterMap& kMap) {
    if (const auto* value = kMap.FindVariant(0xbaef29beu))
        m_eType = static_cast<Types::Type>(static_cast<uint>(*value));
    if (kMap.FindVariant(0x1226a98fu))
        m_eSubType = static_cast<SubTypes::Type>(static_cast<uint>(kMap.GetVariant(0x1226a98fu)));
    if (kMap.FindVariant(0x381588cbu))
        m_eInitiator = static_cast<PlayerTypes>(static_cast<int>(kMap.GetVariant(0x381588cbu)));
    if (const auto* value = kMap.FindVariant(0x9c594affu))
        m_eFromPlayer = static_cast<PlayerTypes>(static_cast<int>(*value));
    if (const auto* value = kMap.FindVariant(0x18383f56u))
        m_eToPlayer = static_cast<PlayerTypes>(static_cast<int>(*value));
    if (const auto* value = kMap.FindVariant(0x7f30e862u))
        m_idSession = static_cast<GameCore::Diplomacy::SessionID>(static_cast<uint>(*value));
    if (const auto* value = kMap.FindVariant(0xb387e941u))
        m_eFromPlayerMood = static_cast<MoodTypes::Type>(static_cast<uint>(*value));
    if (const auto* value = kMap.FindVariant(0x47ed08aau))
        m_eToPlayerMood = static_cast<MoodTypes::Type>(static_cast<uint>(*value));
    if (const auto* value = kMap.FindVariant(0x9bba1fc1u))
        m_eResponseType = static_cast<ResponseTypes::Type>(static_cast<uint>(*value));
    if (const auto* value = kMap.FindVariant(0xec12c74au))
        m_xAiStateInformation.iStatementReasonHash = static_cast<AI::AiReasonTypes::Type>(static_cast<uint>(*value));
    if (const auto* value = kMap.FindVariant(0xaa26a82au))
        m_xAiStateInformation.iModifierHash = static_cast<uint>(*value);
}

// Linux XP2 RVA 0x29185b0
Instance* Instance::MakeResponse(ResponseTypes::Type eResponseType) const { return MakeResponse(eResponseType, m_eSubType, nullptr); }

// Linux XP2 RVA 0x29185c0
Instance* Instance::MakeResponse(ResponseTypes::Type eResponseType, SubTypes::Type eSubType) const { return MakeResponse(eResponseType, eSubType, nullptr); }

// Linux XP2 RVA 0x29185d0
Instance* Instance::MakeResponse(ResponseTypes::Type eResponseType, SubTypes::Type eSubType, Instance* pkDestination) const {
    auto* response = pkDestination ? pkDestination : Manager::Create(m_eType);
    response->m_eSubType = eSubType;
    response->m_eInitiator = m_eInitiator;
    response->m_eFromPlayer = m_eToPlayer;
    response->m_eToPlayer = m_eFromPlayer;
    response->m_eFromPlayerMood = m_eToPlayerMood;
    response->m_eToPlayerMood = m_eFromPlayerMood;
    response->m_eResponseType = eResponseType;
    response->m_idSession = m_idSession;
    return response;
}

// Linux XP2 RVA 0x2918630
void Instance::SendResultAction() { Manager::SendAction(Action::StatementResult::Create(*this)); }

// Linux XP2 RVA 0x2918640
void Instance::SendNotification(const GameCore::Diplomacy::Session::Instance* pkSession, bool bIsProcessing) const {
    if (bIsProcessing) return;

    ParameterMap kParameters;
    ToVariants(kParameters, pkSession);
    Localization::String kMessage;
    Localization::String kSummary;
    if (GetNotificationText(kMessage, kSummary)) {
        GameCore::Reporting::Notification::Send(GetToPlayer(), 0xe661da67u,
                                                kMessage, kSummary, kParameters);
    } else {
        GameCore::Reporting::Notification::Send(GetToPlayer(), 0xe661da67u,
                                                kParameters);
    }
    GameCore::Reporting::Notification::Manager::Edit().Update(GetToPlayer());
}

// Linux XP2 RVA 0x2918ae0
void Instance::Register() {
    auto& manager = ::Data::TypedVariantManager::GetDefault();
    manager.RegisterKey("StatementType", ::Data::VariantValueType::dvt_UInt32, ::Data::VariantModifierType::dvt_NoModifiers);
    manager.RegisterKey("StatementSubType", ::Data::VariantValueType::dvt_UInt32, ::Data::VariantModifierType::dvt_NoModifiers);
    manager.RegisterKey("Initiator", ::Data::VariantValueType::dvt_UInt32, ::Data::VariantModifierType::dvt_NoModifiers);
    manager.RegisterKey("FromPlayer", ::Data::VariantValueType::dvt_Int32, ::Data::VariantModifierType::dvt_NoModifiers);
    manager.RegisterKey("ToPlayer", ::Data::VariantValueType::dvt_Int32, ::Data::VariantModifierType::dvt_NoModifiers);
    manager.RegisterKey("SessionID", ::Data::VariantValueType::dvt_UInt32, ::Data::VariantModifierType::dvt_NoModifiers);
    manager.RegisterKey("FromPlayerMood", ::Data::VariantValueType::dvt_UInt32, ::Data::VariantModifierType::dvt_NoModifiers);
    manager.RegisterKey("ToPlayerMood", ::Data::VariantValueType::dvt_UInt32, ::Data::VariantModifierType::dvt_NoModifiers);
    manager.RegisterKey("ResponseType", ::Data::VariantValueType::dvt_UInt32, ::Data::VariantModifierType::dvt_NoModifiers);
    manager.RegisterKey("AiReason", ::Data::VariantValueType::dvt_UInt32, ::Data::VariantModifierType::dvt_NoModifiers);
    manager.RegisterKey("AiModifier", ::Data::VariantValueType::dvt_UInt32, ::Data::VariantModifierType::dvt_NoModifiers);
    manager.RegisterKey("IsFirstStatementOfType", ::Data::VariantValueType::dvt_UInt32, ::Data::VariantModifierType::dvt_NoModifiers);
    manager.RegisterKey("SessionStatementIndex", ::Data::VariantValueType::dvt_UInt32, ::Data::VariantModifierType::dvt_NoModifiers);
}

Instance::~Instance() = default;
}

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x29187a0
bool Instance::GetDefaultNotificationText(const char* szKey, Localization::String& kMessage,
                                          Localization::String& kSummary) const {
    const char* szSuffix = nullptr;
    if (GetResponseType() == ResponseTypes::Type::INITIAL)
        szSuffix = "INITIAL";
    else if (GetResponseType() == ResponseTypes::Type::POSITIVE)
        szSuffix = "POSITIVE";
    else if (GetResponseType() == ResponseTypes::Type::NEGATIVE)
        szSuffix = "NEGATIVE";
    else
        return false;

    String::Buffer<256, String::ASCII> key;
    key.Format("LOC_DIPLOMACY_%s_NOTIFICATION_MESSAGE_%s", szKey, szSuffix);
    kMessage = Localization::Lookup(key.c_str());
    kMessage << Context::Globals::GetConfiguration()->GetPlayerConfiguration(
        static_cast<uint>(GetFromPlayer())).GetPlayerName();

    key.Format("LOC_DIPLOMACY_%s_NOTIFICATION_SUMMARY_%s", szKey, szSuffix);
    kSummary = Localization::Lookup(key.c_str());
    kSummary << Context::Globals::GetConfiguration()->GetPlayerConfiguration(
        static_cast<uint>(GetFromPlayer())).GetPlayerName();
    return true;
}

// Linux XP2 RVA 0x2918960
bool Instance::GetDefaultNotificationText(const char* szKey, const char* szSuffix,
                                          Localization::String& kMessage, Localization::String& kSummary) const {
    if (!szSuffix) return false;

    String::Buffer<256, String::ASCII> key;
    key.Format("LOC_DIPLOMACY_%s_NOTIFICATION_MESSAGE_%s", szKey, szSuffix);
    kMessage = Localization::Lookup(key.c_str());
    kMessage << Context::Globals::GetConfiguration()->GetPlayerConfiguration(
        static_cast<uint>(GetFromPlayer())).GetPlayerName();

    key.Format("LOC_DIPLOMACY_%s_NOTIFICATION_SUMMARY_%s", szKey, szSuffix);
    kSummary = Localization::Lookup(key.c_str());
    kSummary << Context::Globals::GetConfiguration()->GetPlayerConfiguration(
        static_cast<uint>(GetFromPlayer())).GetPlayerName();
    return true;
}

// Linux XP2 RVA 0x2918620
void Instance::ProcessResultAction() {}

} // namespace GameCore::Diplomacy::Statement
