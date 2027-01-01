#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_ProposeAction.h"

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.h"

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

static constexpr const char* kSourceFile = C6_GAME_FILE(R"(XP2\Common\Diplomacy_Statement_ProposeAction.cpp)", "XP2/Common/Diplomacy_Statement_ProposeAction.cpp");

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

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

#include "CivTech/Libs/Types/Types_Pair.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"

#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"

namespace GameCore::Diplomacy::Statement {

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

// Linux XP2 RVA 0x291b980
// Linux XP2 RVA 0x291b9c0
ProposeAction::~ProposeAction() {
    delete m_pkProposedAction;
    delete m_pkCounterAction;
}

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

// Linux XP2 RVA 0x291bc20
Action::Types::Type ProposeAction::GetActionType() const { return m_pkProposedAction ? m_pkProposedAction->GetType() : Action::Types::Type::NO_DIPLOMACY_ACTION_TYPE; }

// Linux XP2 RVA 0x291bc40
bool ProposeAction::ActionRequiresResponse() const { return GetResponseType() == ResponseTypes::Type::INITIAL; }

// Linux XP2 RVA 0x291bc50
bool ProposeAction::IsValid() const { { if (m_pkProposedAction) return m_pkProposedAction->IsValid(); return true; } }

// Linux XP2 RVA 0x291bc70
void ProposeAction::ToVariants(ParameterMap& kMap, const Session::Instance* pkSession) const {
    Instance::ToVariants(kMap, pkSession);
    if (m_pkProposedAction) {
        auto* actionMap = new (Platform::GetMemBlockType(),
            kSourceFile,
            160, 51, 0) Data::TypedVariantMap;
        m_pkProposedAction->ToVariants(*actionMap);
        kMap.SetVariant(0x88916b23u, actionMap);
    }
    if (m_pkCounterAction) {
        auto* actionMap = new (Platform::GetMemBlockType(),
            kSourceFile,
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
