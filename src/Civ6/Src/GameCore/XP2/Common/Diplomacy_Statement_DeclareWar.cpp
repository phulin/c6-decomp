#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_DeclareWar.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetWarState.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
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
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x2918ea0
void DeclareWar::Process(Session::Instance* pkSession) {
    if (GetResponseType() == ResponseTypes::Type::INITIAL) {
        auto warType = WarTypes::SURPRISE_WAR;
        switch (GetType()) {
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
            return;
        }
    }
    Instance::Process(pkSession);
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
        C6_SRC_XP2_COMMON("Diplomacy_Statement_DeclareWar.cpp"),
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
