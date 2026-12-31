#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetWarState.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_DealTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_DeclareWar.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakePeace.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCoreTypes_Conversion.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

static constexpr const char* kSourceFile = C6_GAME_FILE(R"(XP2\Common\Diplomacy_Action_SetWarState.cpp)", "XP2/Common/Diplomacy_Action_SetWarState.cpp");

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"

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
        kSourceFile,
        224, 51, 0) SetWarState(eStatementTypeID);
}

// Linux XP2 RVA 0x2910b10
SetWarState * SetWarState::Create(GameCore::PlayerTypes eFromPlayer,
                                  GameCore::PlayerTypes eToPlayer,
                                  GameCore::WarTypes eType, bool bJointWar) {
    SetWarState * action = new (Platform::GetMemBlockType(),
        kSourceFile,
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
            if (m_bIsJointWar)
                statementType = StatementType::DECLARE_JOINT_FORMAL_WAR;
            else
                statementType = StatementType::DECLARE_FORMAL_WAR;
            break;
        case WarTypes::HOLY_WAR:
            if (m_bIsJointWar)
                statementType = StatementType::DECLARE_JOINT_HOLY_WAR;
            else
                statementType = StatementType::DECLARE_HOLY_WAR;
            break;
        case WarTypes::RECONQUEST_WAR:
            if (m_bIsJointWar)
                statementType = StatementType::DECLARE_JOINT_RECONQUEST_WAR;
            else
                statementType = StatementType::DECLARE_RECONQUEST_WAR;
            break;
        case WarTypes::LIBERATION_WAR:
            if (m_bIsJointWar)
                statementType = StatementType::DECLARE_JOINT_LIBERATION_WAR;
            else
                statementType = StatementType::DECLARE_LIBERATION_WAR;
            break;
        case WarTypes::PROTECTORATE_WAR:
            if (m_bIsJointWar)
                statementType = StatementType::DECLARE_JOINT_PROTECTORATE_WAR;
            else
                statementType = StatementType::DECLARE_PROTECTORATE_WAR;
            break;
        case WarTypes::COLONIAL_WAR:
            if (m_bIsJointWar)
                statementType = StatementType::DECLARE_JOINT_COLONIAL_WAR;
            else
                statementType = StatementType::DECLARE_COLONIAL_WAR;
            break;
        case WarTypes::TERRITORIAL_WAR:
            if (m_bIsJointWar)
                statementType = StatementType::DECLARE_JOINT_TERRITORIAL_WAR;
            else
                statementType = StatementType::DECLARE_TERRITORIAL_WAR;
            break;
        case WarTypes::GOLDEN_AGE_WAR:
            if (m_bIsJointWar)
                statementType = StatementType::DECLARE_JOINT_GOLDEN_AGE_WAR;
            else
                statementType = StatementType::DECLARE_GOLDEN_AGE_WAR;
            break;
        case WarTypes::EMERGENCY_WAR:
            statementType = StatementType::DECLARE_EMERGENCY_WAR;
            break;
        case WarTypes::WAR_OF_RETRIBUTION:
            if (m_bIsJointWar)
                statementType = StatementType::DECLARE_JOINT_WAR_OF_RETRIBUTION;
            else
                statementType = StatementType::DECLARE_WAR_OF_RETRIBUTION;
            break;
        case WarTypes::IDEOLOGICAL_WAR:
            statementType = StatementType::DECLARE_IDEOLOGICAL_WAR;
            if (m_bIsJointWar) statementType = StatementType::DECLARE_JOINT_IDEOLOGICAL_WAR;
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
