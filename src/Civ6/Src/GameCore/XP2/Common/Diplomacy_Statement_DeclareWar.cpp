#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_DeclareWar.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetWarState.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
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
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.h"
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

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x2918ea0
void DeclareWar::Process(Session::Instance* pkSession) {
    if (GetResponseType() == ResponseTypes::Type::INITIAL) {
        auto warType = WarTypes::SURPRISE_WAR;
        switch (GetType()) {
        case Types::Type::DECLARE_SURPRISE_WAR:
            warType = WarTypes::SURPRISE_WAR;
            break;
        case Types::Type::DECLARE_FORMAL_WAR:
            warType = WarTypes::FORMAL_WAR;
            break;
        case Types::Type::DECLARE_HOLY_WAR:
            warType = WarTypes::HOLY_WAR;
            break;
        case Types::Type::DECLARE_RECONQUEST_WAR:
            warType = WarTypes::RECONQUEST_WAR;
            break;
        case Types::Type::DECLARE_LIBERATION_WAR:
            warType = WarTypes::LIBERATION_WAR;
            break;
        case Types::Type::DECLARE_PROTECTORATE_WAR:
            warType = WarTypes::PROTECTORATE_WAR;
            break;
        case Types::Type::DECLARE_COLONIAL_WAR:
            warType = WarTypes::COLONIAL_WAR;
            break;
        case Types::Type::DECLARE_TERRITORIAL_WAR:
            warType = WarTypes::TERRITORIAL_WAR;
            break;
        case Types::Type::DECLARE_GOLDEN_AGE_WAR:
            warType = WarTypes::GOLDEN_AGE_WAR;
            break;
        case Types::Type::DECLARE_EMERGENCY_WAR:
            warType = WarTypes::EMERGENCY_WAR;
            break;
        case Types::Type::DECLARE_WAR_OF_RETRIBUTION:
            warType = WarTypes::WAR_OF_RETRIBUTION;
            break;
        case Types::Type::DECLARE_IDEOLOGICAL_WAR:
            warType = WarTypes::IDEOLOGICAL_WAR;
            break;
        default:
            break;
        }

        if (GetInitiator() == Context::Globals::GetLocalPlayer()) {
            Manager::SendAction(Action::SetWarState::Create(
                GetFromPlayer(), GetToPlayer(), warType, false), 1);
        }

        if (Player::Manager::GetInstance().GetPlayer(GetToPlayer()).IsAI()) {
            const auto idSession = GetSessionID();
            Manager::AddStatement(idSession, MakeResponse(ResponseTypes::Type::NONE, SubTypes::Type::NONE));
        } else {
            Instance::Process(pkSession);
        }
    } else {
        Instance::Process(pkSession);
    }
}

// Linux XP2 RVA 0x2919060
Action::Types::Type DeclareWar::GetActionType() const { return Action::Types::Type::SET_WAR_STATE; }

// Linux XP2 RVA 0x2919070
bool DeclareWar::ActionRequiresResponse() const { return false; }

// Linux XP2 RVA 0x2919080
bool DeclareWar::IsValid() const { return true; }

// Linux XP2 RVA 0x2919090
Instance* DeclareWar::Create(Types::Type eStatementTypeID) {
    return new (Platform::GetMemBlockType(),
        C6_GAME_FILE(R"(XP2\Common\Diplomacy_Statement_DeclareWar.cpp)", "XP2/Common/Diplomacy_Statement_DeclareWar.cpp"),
        120, 51, 0) DeclareWar(eStatementTypeID);
}

// Linux XP2 RVA 0x2919100
DeclareWar* DeclareWar::Create(Types::Type eStatementTypeID, PlayerTypes eFromPlayer, PlayerTypes eToPlayer) {
    auto* statement = static_cast<DeclareWar*>(Create(eStatementTypeID));
    statement->SetFromPlayer(eFromPlayer);
    statement->SetToPlayer(eToPlayer);
    return statement;
}

// Linux XP2 RVA 0x2919130
void DeclareWar::Register() {
    Manager::Register(Types::Type::DECLARE_SURPRISE_WAR, &DeclareWar::Create);
    Manager::Register(Types::Type::DECLARE_FORMAL_WAR, &DeclareWar::Create);
    Manager::Register(Types::Type::DECLARE_HOLY_WAR, &DeclareWar::Create);
    Manager::Register(Types::Type::DECLARE_RECONQUEST_WAR, &DeclareWar::Create);
    Manager::Register(Types::Type::DECLARE_LIBERATION_WAR, &DeclareWar::Create);
    Manager::Register(Types::Type::DECLARE_PROTECTORATE_WAR, &DeclareWar::Create);
    Manager::Register(Types::Type::DECLARE_COLONIAL_WAR, &DeclareWar::Create);
    Manager::Register(Types::Type::DECLARE_TERRITORIAL_WAR, &DeclareWar::Create);
    Manager::Register(Types::Type::DECLARE_GOLDEN_AGE_WAR, &DeclareWar::Create);
    Manager::Register(Types::Type::DECLARE_EMERGENCY_WAR, &DeclareWar::Create);
    Manager::Register(Types::Type::DECLARE_WAR_OF_RETRIBUTION, &DeclareWar::Create);
    Manager::Register(Types::Type::DECLARE_IDEOLOGICAL_WAR, &DeclareWar::Create);
    Manager::Register(Types::Type::DECLARE_JOINT_FORMAL_WAR, &DeclareWar::Create);
    Manager::Register(Types::Type::DECLARE_JOINT_HOLY_WAR, &DeclareWar::Create);
    Manager::Register(Types::Type::DECLARE_JOINT_RECONQUEST_WAR, &DeclareWar::Create);
    Manager::Register(Types::Type::DECLARE_JOINT_LIBERATION_WAR, &DeclareWar::Create);
    Manager::Register(Types::Type::DECLARE_JOINT_PROTECTORATE_WAR, &DeclareWar::Create);
    Manager::Register(Types::Type::DECLARE_JOINT_COLONIAL_WAR, &DeclareWar::Create);
    Manager::Register(Types::Type::DECLARE_JOINT_TERRITORIAL_WAR, &DeclareWar::Create);
    Manager::Register(Types::Type::DECLARE_JOINT_GOLDEN_AGE_WAR, &DeclareWar::Create);
    Manager::Register(Types::Type::DECLARE_JOINT_WAR_OF_RETRIBUTION, &DeclareWar::Create);
    Manager::Register(Types::Type::DECLARE_JOINT_IDEOLOGICAL_WAR, &DeclareWar::Create);
}

// Linux XP2 RVA 0x2919040
bool DeclareWar::GetNotificationText(Localization::String& kMessage, Localization::String& kSummary) const {
    return GetDefaultNotificationText("DECLARE_WAR", kMessage, kSummary);
}

// Linux XP2 RVA 0x2918e80
DeclareWar::DeclareWar(Types::Type eType)
    : Instance(eType) {}

} // namespace GameCore::Diplomacy::Statement
