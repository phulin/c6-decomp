#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_ProposeAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.parts/Instance.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/DiplomaticEvaluators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/Diplomatic.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticActionHandler.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticState.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/StateVector.inl"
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
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/Diplomatic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticActionHandler.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticState.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticTransition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/StateVector.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/TriggeredTransition.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x291b980
// Linux XP2 RVA 0x291b9c0
ProposeAction::~ProposeAction() {
    delete m_pkProposedAction;
    delete m_pkCounterAction;
}

// Linux XP2 RVA 0x291b900
ProposeAction::ProposeAction(Types::Type eType)
    : Instance(eType), m_pkProposedAction(nullptr), m_pkCounterAction(nullptr), m_bAllowCounterAction(false) {}

// Linux XP2 RVA 0x291b930
ProposeAction::ProposeAction(Types::Type eType, PlayerTypes eFromPlayer, PlayerTypes eToPlayer)
    : Instance(eType), m_pkProposedAction(nullptr), m_pkCounterAction(nullptr), m_bAllowCounterAction(false) {
    SetFromPlayer(eFromPlayer);
    SetToPlayer(eToPlayer);
    SetInitiator(eFromPlayer);
}

// Linux XP2 RVA 0x291bc20
Action::Types::Type ProposeAction::GetActionType() const { return m_pkProposedAction ? m_pkProposedAction->GetType() : Action::Types::Type::NO_DIPLOMACY_ACTION_TYPE; }

// Linux XP2 RVA 0x291bc40
bool ProposeAction::ActionRequiresResponse() const { return GetResponseType() == ResponseTypes::Type::INITIAL; }

// Linux XP2 RVA 0x291bc50
bool ProposeAction::IsValid() const { { if (m_pkProposedAction) return m_pkProposedAction->IsValid(); return true; } }

// Linux XP2 RVA 0x291b9d0
void ProposeAction::Process(Session::Instance* pkSession) {
    if (GetResponseType() == ResponseTypes::Type::INITIAL) {
        auto& toPlayer = Player::Manager::GetInstance().GetPlayer(GetToPlayer());
        if (!toPlayer.IsAI()) return Instance::Process(pkSession);

        const auto result = toPlayer.GetDiplomaticAI().ProcessAction(*m_pkProposedAction, GetFromPlayer());
        if (result == Deal::ProposalAction::ACCEPTED) {
            Manager::SendAction(m_pkProposedAction, 1);
            m_pkProposedAction = nullptr;
            Manager::AddStatement(GetSessionID(), MakeResponse(
                ResponseTypes::Type::POSITIVE, static_cast<SubTypes::Type>(0x988a4fb4)));
        } else {
            Manager::AddStatement(GetSessionID(), MakeResponse(
                ResponseTypes::Type::NEGATIVE, static_cast<SubTypes::Type>(0x6dce22fe)));
        }
        return;
    }

    const bool fromIsHuman = Player::Manager::GetInstance().GetPlayer(GetFromPlayer()).IsHuman();
    if (GetFromPlayer() == GetInitiator()) {
        if (fromIsHuman) Manager::CloseSession(GetSessionID());
        else return Instance::Process(pkSession);
        return;
    }
    if (!fromIsHuman) return Instance::Process(pkSession);

    if (GetResponseType() == ResponseTypes::Type::POSITIVE) {
        const PlayerTypes from = GetFromPlayer();
        const PlayerTypes localPlayer = Context::Globals::GetLocalPlayer();
        if (from == localPlayer) {
            Manager::SendActionFrom(GetFromPlayer(), m_pkProposedAction, 1);
            m_pkProposedAction = nullptr;
        }

        const InitiatorTypes::Type initiatorType = GetInitiatorType();
        const auto sessionID = GetSessionID();
        if (initiatorType == InitiatorTypes::Type::AI) {
            Manager::AddStatement(sessionID, MakeResponse(ResponseTypes::Type::POSITIVE,
                                                          static_cast<SubTypes::Type>(0xc20ef7ff)));
        } else {
            Manager::CloseSession(sessionID);
        }
    } else if (GetResponseType() == ResponseTypes::Type::NEGATIVE ||
               GetResponseType() == static_cast<ResponseTypes::Type>(0x8fb405fdu)) {
        const InitiatorTypes::Type initiatorType = GetInitiatorType();
        const auto sessionID = GetSessionID();
        if (initiatorType == InitiatorTypes::Type::AI) {
            Manager::AddStatement(sessionID, MakeResponse(
                GetResponseType(), static_cast<SubTypes::Type>(0x374a9ab5)));
            Manager::SendActionFrom(GetFromPlayer(), m_pkProposedAction, 1);
            m_pkProposedAction = nullptr;
        } else {
            Manager::CloseSession(sessionID);
        }
    } else {
        Instance::Process(pkSession);
    }
}

// Linux XP2 RVA 0x291bc70
void ProposeAction::ToVariants(ParameterMap& kMap, const Session::Instance* pkSession) const {
    Instance::ToVariants(kMap, pkSession);
    if (m_pkProposedAction) {
        auto* actionMap = new (Platform::GetMemBlockType(),
            C6_SRC_XP2_COMMON("Diplomacy_Statement_ProposeAction.cpp"),
            160, 51, 0) Data::TypedVariantMap;
        m_pkProposedAction->ToVariants(*actionMap);
        kMap.SetVariant(0x88916b23u, actionMap);
    }
    if (m_pkCounterAction) {
        auto* actionMap = new (Platform::GetMemBlockType(),
            C6_SRC_XP2_COMMON("Diplomacy_Statement_ProposeAction.cpp"),
            167, 51, 0) Data::TypedVariantMap;
        m_pkCounterAction->ToVariants(*actionMap);
        kMap.SetVariant(0x88916b23u, actionMap);
    }
}

// Linux XP2 RVA 0x291bd90
void ProposeAction::FromVariants(const ParameterMap& kMap) {
    Instance::FromVariants(kMap);
    if (const auto* action = kMap.FindVariant(0x88916b23u)) {
        if (const auto* actionMap = static_cast<const Data::TypedVariantMap*>(*action))
            m_pkProposedAction = Manager::CreateAction(*actionMap);
    }
    if (const auto* counter = kMap.FindVariant(0x5540a810u)) {
        if (const auto* actionMap = static_cast<const Data::TypedVariantMap*>(*counter))
            m_pkCounterAction = Manager::CreateAction(*actionMap);
    }
}

} // namespace GameCore::Diplomacy::Statement
