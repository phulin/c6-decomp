#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetWarState.h"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantModifierType.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValueType.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_DealTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_DeclareWar.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakePeace.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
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
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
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
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"

namespace GameCore::Diplomacy::Action {

// Linux XP2 RVA 0x29109f0
bool SetWarState::IsValid() const { return true; }

// Linux XP2 RVA 0x29105d0
void SetWarState::ToVariants(::Data::TypedVariantMap & fields) const {
    Instance::ToVariants(fields);
    fields.SetVariant(0x0a653b30u, static_cast<int>(m_eWarType));
    fields.SetVariant(0x34ed746cu, m_bIsJointWar);
}

// Linux XP2 RVA 0x2910620
void SetWarState::FromVariants(const ::Data::TypedVariantMap & fields) {
    Instance::FromVariants(fields);
    if (const auto * warType = fields.FindVariant(0x0a653b30u))
        m_eWarType = static_cast<WarTypes>(GameCore::Types::GetHash(
            static_cast<WarTypes>(static_cast<int>(*warType))));
    if (const auto * jointWar = fields.FindVariant(0x34ed746cu))
        m_bIsJointWar = static_cast<bool>(*jointWar);
}

// Linux XP2 RVA 0x2910a00
bool SetWarState::TestProcess(::Data::TypedVariantMap * pkResults) const {
    if (pkResults) {
        if (m_eWarType != WarTypes::NO_WAR) {
            {
                Localization::String text =
                    Localization::Lookup("LOC_NOT_GOING_TO_BE_POPULAR");
                GameCore::Reporting::AddString(*pkResults, 0x9e3cae9fu, text);
            }
            {
                Localization::String text =
                    Localization::Lookup("LOC_NEVER_LIKED_THEM_ANYWAY");
                GameCore::Reporting::AddString(*pkResults, 0x90d3d457u, text);
            }
        }
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2910aa0
GameCore::Diplomacy::Action::Instance * SetWarState::Create(
    GameCore::Diplomacy::Action::Types::Type eStatementTypeID) {
    return new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Diplomacy_Action_SetWarState.cpp"),
        224, 51, 0) SetWarState(eStatementTypeID);
}

// Linux XP2 RVA 0x2910b10
SetWarState * SetWarState::Create(GameCore::PlayerTypes eFromPlayer,
                                  GameCore::PlayerTypes eToPlayer,
                                  GameCore::WarTypes eType, bool bJointWar) {
    SetWarState * action = new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Diplomacy_Action_SetWarState.cpp"),
        232, 51, 0) SetWarState(Types::Type::SET_WAR_STATE);
    action->SetFromPlayer(eFromPlayer);
    action->SetToPlayer(eToPlayer);
    action->m_eWarType = eType;
    action->m_bIsJointWar = bJointWar;
    return action;
}

// Linux XP2 RVA 0x2910680
void SetWarState::Process() {
    GameCore::Player::Instance & from =
        GameCore::Context::Globals::EditPlayer(GetFromPlayer());
    GameCore::Player::Instance & to =
        GameCore::Context::Globals::EditPlayer(GetToPlayer());

    if (from.GetID() == to.GetID())
        return;

    if (m_eWarType != WarTypes::NO_WAR) {
        const GameCore::Player::Diplomacy & diplomacy = from.GetDiplomacy();
        const GameCore::PlayerTypes toID = to.GetID();
        if (!diplomacy.CanDeclareWarOn(
                toID, m_eWarType, m_bIsJointWar, m_bIsJointWar, -1, nullptr))
            return;

        from.EditDiplomacy().DeclareWarOn(to.GetID(), m_eWarType,
                                          m_bIsJointWar, false,
                                          m_bIsJointWar);
        if (!to.IsHuman() || !ShowUI())
            return;

        using StatementType = GameCore::Diplomacy::Statement::Types::Type;
        StatementType statementType = StatementType::DECLARE_FORMAL_WAR;
        switch (m_eWarType) {
        case WarTypes::SURPRISE_WAR:
            statementType = StatementType::DECLARE_SURPRISE_WAR;
            break;
        case WarTypes::FORMAL_WAR:
            statementType = m_bIsJointWar
                ? StatementType::DECLARE_JOINT_FORMAL_WAR
                : StatementType::DECLARE_FORMAL_WAR;
            break;
        case WarTypes::HOLY_WAR:
            statementType = m_bIsJointWar
                ? StatementType::DECLARE_JOINT_HOLY_WAR
                : StatementType::DECLARE_HOLY_WAR;
            break;
        case WarTypes::RECONQUEST_WAR:
            statementType = m_bIsJointWar
                ? StatementType::DECLARE_JOINT_RECONQUEST_WAR
                : StatementType::DECLARE_RECONQUEST_WAR;
            break;
        case WarTypes::LIBERATION_WAR:
            statementType = m_bIsJointWar
                ? StatementType::DECLARE_JOINT_LIBERATION_WAR
                : StatementType::DECLARE_LIBERATION_WAR;
            break;
        case WarTypes::PROTECTORATE_WAR:
            statementType = m_bIsJointWar
                ? StatementType::DECLARE_JOINT_PROTECTORATE_WAR
                : StatementType::DECLARE_PROTECTORATE_WAR;
            break;
        case WarTypes::COLONIAL_WAR:
            statementType = m_bIsJointWar
                ? StatementType::DECLARE_JOINT_COLONIAL_WAR
                : StatementType::DECLARE_COLONIAL_WAR;
            break;
        case WarTypes::TERRITORIAL_WAR:
            statementType = m_bIsJointWar
                ? StatementType::DECLARE_JOINT_TERRITORIAL_WAR
                : StatementType::DECLARE_TERRITORIAL_WAR;
            break;
        case WarTypes::GOLDEN_AGE_WAR:
            statementType = m_bIsJointWar
                ? StatementType::DECLARE_JOINT_GOLDEN_AGE_WAR
                : StatementType::DECLARE_GOLDEN_AGE_WAR;
            break;
        case WarTypes::EMERGENCY_WAR:
            statementType = StatementType::DECLARE_EMERGENCY_WAR;
            break;
        case WarTypes::WAR_OF_RETRIBUTION:
            statementType = m_bIsJointWar
                ? StatementType::DECLARE_JOINT_WAR_OF_RETRIBUTION
                : StatementType::DECLARE_WAR_OF_RETRIBUTION;
            break;
        case WarTypes::IDEOLOGICAL_WAR:
            statementType = m_bIsJointWar
                ? StatementType::DECLARE_JOINT_IDEOLOGICAL_WAR
                : StatementType::DECLARE_IDEOLOGICAL_WAR;
            break;
        default:
            break;
        }
        GameCore::Diplomacy::Manager::RequestSession(
            GameCore::Diplomacy::Statement::DeclareWar::Create(
                statementType, from.GetID(), to.GetID()));
        return;
    }

    if (to.IsHuman() && ShowUI()) {
        GameCore::Diplomacy::Manager::RequestSession(
            GameCore::Diplomacy::Statement::MakePeace::Create(
                from.GetID(), to.GetID()));
        return;
    }

    auto result = GameCore::Diplomacy::Deal::ProposalAction::ACCEPTED;
    if (!to.IsHuman())
        result = to.GetDiplomaticAI().ProcessAction(*this, from.GetID());
    if (result == GameCore::Diplomacy::Deal::ProposalAction::ACCEPTED &&
        from.GetDiplomacy().CanMakePeaceWith(to.GetID(), false, nullptr))
        from.EditDiplomacy().MakePeaceWith(to.GetID(), false);

    if (!from.IsHuman())
        from.GetDiplomaticAI().ProcessActionResult(*this, to.GetID(), result);
}

// Linux XP2 RVA 0x2910bc0
void SetWarState::Register() {
    Manager::RegisterName("SET_WAR_STATE");
    Manager::Register(Types::Type::SET_WAR_STATE, &SetWarState::Create);
    auto& manager = GetVariantManager();
    manager.RegisterKey("WarState", ::Data::VariantValueType::dvt_Int32, ::Data::VariantModifierType::dvt_NoModifiers);
}

// Linux XP2 RVA 0x29105a0
SetWarState::SetWarState(Types::Type eType)
    : Instance(eType), m_eWarType(WarTypes::NO_WAR), m_bIsJointWar(false) {}

} // namespace GameCore::Diplomacy::Action
