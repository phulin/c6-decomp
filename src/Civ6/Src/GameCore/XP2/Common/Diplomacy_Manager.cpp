#include "Reconstruction/src/Platform/SourcePaths.hpp"
#include "Reconstruction/src/String/Buffer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.h"
#include "Reconstruction/inc/GameCore/Diplomacy/Session/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Session.h"
#include "Reconstruction/src/Platform/String.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Gossip_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/GameValues.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/PlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/MapAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/PlayerID.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeDeal.parts/MakeDeal.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.inl"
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
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.inl"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/String/Common/String_Palette.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_List.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeDeal.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeDemand.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyDeal.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_DiplomacySession.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.parts/PendingAction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Session.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_FirstMeeting.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeDeal.parts/MakeDeal.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Platform/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.parts/HashToStringMap.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.parts/SessionPtr.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.parts/SessionIDList.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.parts/PendingAction.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.parts/SessionList.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.parts/PendingActionList.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.parts/StatementCreatorMap.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.parts/ActionCreatorMap.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Reconstruction/inc/Platform/Functions.hpp"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_FirstMeeting.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Greeting.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Response.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_DeclareWar.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakePeace.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Warning.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Delegation.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Embassy.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_OpenBorders.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_DeclareFriend.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Denounce.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeAlliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Defeat.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_RenewAlliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetWarState.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetDelegation.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetEmbassy.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetOpenBorders.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetFriend.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetDenounced.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetAllied.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_StatementResult.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetPromise.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_RenewAlliance.h"
#include <cstring>

namespace GameCore::Diplomacy {

// Linux XP2 RVA 0x2911240
const char* Manager::GetKeyNameOrNumber(uint uiKey, char* pszBuffer, uint uiBufferSize) {
    const char* szName = GetKeyName(uiKey);
    if (szName) {
        if (pszBuffer) Platform::strncpy(pszBuffer, szName, uiBufferSize);
        if (std::strlen(szName) < uiBufferSize - 1 && pszBuffer) szName = pszBuffer;
    } else {
        if (pszBuffer) Platform::snprintf(pszBuffer, uiBufferSize, "%08x", uiKey);
        szName = pszBuffer;
    }
    return szName;
}

// Linux XP2 RVA 0x29117f0
bool Manager::HasOpenSession(SessionID id) { return FindOpenSession(id) != nullptr; }

// Linux XP2 RVA 0x2911800
Session::Instance* Manager::FindOpenSession(PlayerTypes ePlayer, PlayerTypes eOtherPlayer) { return FindOpenSession(Session::MakeID(ePlayer, eOtherPlayer)); }

// Linux XP2 RVA 0x2913290
bool Manager::HasPendingDeal(PlayerTypes ePlayer, DiplomacyDirection eDirection) { return Deal::Manager::HasPendingDeal(ePlayer, PlayerTypes::NO_PLAYER); }

// Linux XP2 RVA 0x2912ab0
bool Manager::AddStatement(SessionID id, PlayerTypes eFromPlayer, Statement::Types::Type eType, const Statement::ParameterMap* pkValues) {
    auto* session = FindOpenSession(id);
    if (!session) return false;
    session->AddStatement(eFromPlayer, eType, pkValues);
    return true;
}

// Linux XP2 RVA 0x2912ae0
bool Manager::AddResponse(SessionID id, PlayerTypes eFromPlayer, uint uiResponseKey, const Statement::ParameterMap* pkValues) {
    auto* session = FindOpenSession(id);
    if (session && session->AddResponse(eFromPlayer, uiResponseKey, pkValues)) return true;
    return false;
}

// Linux XP2 RVA 0x2912b10
bool Manager::AddCommand(SessionID id, Session::CommandTypes::Type eCommand, PlayerTypes eFromPlayer, const Statement::ParameterMap* pkValues) {
    auto* session = FindOpenSession(id);
    if (session && session->AddCommand(eCommand, eFromPlayer, pkValues)) return true;
    return false;
}

// Linux XP2 RVA 0x2913dd0
bool Manager::SendAction(Action::Instance* pkAction, uint uiOptionFlags) {
    if (!pkAction) return false;
    pkAction->SetFlags(pkAction->GetFlags() | uiOptionFlags);
    return SendAction(pkAction);
}

// Linux XP2 RVA 0x2913e10
bool Manager::SendActionFrom(PlayerTypes eSender, Action::Instance* pkAction, uint uiOptionFlags) {
    if (eSender != pkAction->GetFromPlayer()) uiOptionFlags |= 2u;
    return SendAction(pkAction, uiOptionFlags);
}

// Linux XP2 RVA 0x2913e40
bool Manager::TestAction(Action::Instance* pkAction, ::Data::TypedVariantMap* pkResults) { return IsDiplomacyAllowed(CURRENT_GAME) && pkAction && pkAction->TestProcess(pkResults); }

// Linux XP2 RVA 0x2913e80
bool Manager::TestAction(PlayerTypes eFromPlayer, PlayerTypes eToPlayer, Action::Types::Type eType, const ::Data::TypedVariantMap* pkValues, ::Data::TypedVariantMap* pkResults) {
    auto* action = Create(eType);
    if (!action) return false;
    action->SetFromPlayer(eFromPlayer);
    action->SetToPlayer(eToPlayer);
    if (pkValues) action->FromVariants(*pkValues);
    TestAction(action, pkResults);
    delete action;
    return false;
}

// Linux XP2 RVA 0x2913b00
bool Manager::SendAction(PlayerTypes eFromPlayer, PlayerTypes eToPlayer, Action::Types::Type eType, const ::Data::TypedVariantMap* pkValues) {
    auto* action = Create(eType);
    if (!action) return false;
    action->SetFromPlayer(eFromPlayer);
    action->SetToPlayer(eToPlayer);
    if (pkValues) action->FromVariants(*pkValues);
    return SendAction(action);

}

} // namespace GameCore::Diplomacy

#include <algorithm>
#include <iterator>

namespace GameCore::Diplomacy {

static HashToStringMap ms_mHashToName;
SessionList ms_kOpenSessions;
SessionList ms_kClosedSessions;
PendingActionList ms_kPendingActions;
StatementCreatorMap ms_kStatementCreatorMap;
ActionCreatorMap ms_kActionCreatorMap;
Session::Instance * ms_pkActiveSession = nullptr;
Message::Handle ms_OnGameTurnEndedHandle;

// Linux XP2 RVA 0x2911110
void Manager::RegisterName(const char * szName) {
    if (!szName) return;
    const uint hash = Utilities::MakeHash(szName);
    auto it = ms_mHashToName.find(hash);
    const auto end = ms_mHashToName.end();
    if (it != end) return;
    ms_mHashToName[hash] = szName;
}

// Linux XP2 RVA 0x29111a0
const char * Manager::GetKeyName(uint hID) {
    HashToStringMap::const_iterator it = ms_mHashToName.find(hID);
    const auto end = ms_mHashToName.end();
    if (it != end) return (*it).second.c_str();
    return nullptr;
}

// Linux XP2 RVA 0x29116f0
Session::Instance * Manager::FindOpenSession(SessionID id) {
    auto it = ms_kOpenSessions.begin();
    while (it != ms_kOpenSessions.end()) {
        if ((*it)->GetID() == id) return it->get();
        ++it;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2911670
bool Manager::HasOpenSession(PlayerTypes ePlayer, PlayerTypes eOtherPlayer) {
    if (eOtherPlayer != PlayerTypes::NO_PLAYER)
        return FindOpenSession(Session::MakeID(ePlayer, eOtherPlayer)) != nullptr;

    for (SessionList::const_iterator itr = ms_kOpenSessions.begin(); itr != ms_kOpenSessions.end(); ++itr) {
        if ((*itr)->GetFromPlayer() == ePlayer || (*itr)->GetToPlayer() == ePlayer) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2911740
bool Manager::HasOpenSession(PlayerControlTypes ePlayerControl) {
    auto & players = Player::Manager::GetInstance();
    auto it = ms_kOpenSessions.begin();
    const auto end = ms_kOpenSessions.end();
    while (it != end) {
        const PlayerTypes from = (*it)->GetFromPlayer();
        if (players.IsValid(from) && players.GetPlayer(from).GetControlType() == ePlayerControl) return true;
        const PlayerTypes to = (*it)->GetToPlayer();
        if (players.IsValid(to) && ePlayerControl == players.GetPlayer(to).GetControlType()) return true;
        ++it;
    }
    return false;
}

// Linux XP2 RVA 0x2911810
uint Manager::GetOpenSessionCount(PlayerTypes ePlayer) {
    uint count = 0;
    auto it = ms_kOpenSessions.begin();
    const auto end = ms_kOpenSessions.end();
    while (it != end) {
        if ((*it)->GetFromPlayer() == ePlayer || (*it)->GetToPlayer() == ePlayer) ++count;
        ++it;
    }
    return count;
}

// Linux XP2 RVA 0x2911870
Session::Instance * Manager::GetOpenSession(uint uiIndex) {
    if (uiIndex >= ms_kOpenSessions.size()) return nullptr;
    for (auto it = ms_kOpenSessions.begin(); it != ms_kOpenSessions.end(); ++it) {
        if (uiIndex-- == 0) return it->get();
    }
    return nullptr;
}

// Linux XP2 RVA 0x29118b0
Session::Instance * Manager::FindClosedSession(SessionID id) {
    auto it = ms_kClosedSessions.begin();
    const auto end = ms_kClosedSessions.end();
    while (it != end) {
        if ((*it)->GetID() == id) return it->get();
        ++it;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2911d60
bool Manager::HasPendingSessionStatements(PlayerTypes ePlayer, DiplomacyDirection eDirection) {
    auto it = ms_kOpenSessions.begin();
    const auto end = ms_kOpenSessions.end();
    while (end != it) {
        if (((*it)->GetFromPlayer() == ePlayer || (*it)->GetToPlayer() == ePlayer) &&
            (*it)->HasPendingStatement(ePlayer, eDirection)) return true;
        ++it;
    }
    return false;
}

// Linux XP2 RVA 0x2911dd0
bool Manager::HasPendingSessionStatements(PlayerTypes ePlayer, PlayerTypes eOtherPlayer, DiplomacyDirection eDirection) {
    auto it = ms_kOpenSessions.begin();
    while (it != ms_kOpenSessions.end()) {
        if (((*it)->GetFromPlayer() == ePlayer || (*it)->GetToPlayer() == ePlayer) &&
            ((*it)->GetFromPlayer() == eOtherPlayer || (*it)->GetToPlayer() == eOtherPlayer) &&
            (*it)->HasPendingStatement(ePlayer, eDirection)) return true;
        ++it;
    }
    return false;
}

// Linux XP2 RVA 0x2911e60
bool Manager::HasPendingSessionStatements(PlayerControlTypes ePlayerControl, DiplomacyDirection eDirection) {
    auto & players = Player::Manager::GetInstance();
    auto it = ms_kOpenSessions.begin();
    const auto end = ms_kOpenSessions.end();
    if (ePlayerControl == PlayerControlTypes::ANY_PLAYER_CONTROL) {
        while (it != end) {
            if ((*it)->HasPendingStatement((*it)->GetFromPlayer(), eDirection) ||
                (*it)->HasPendingStatement((*it)->GetToPlayer(), eDirection)) return true;
            ++it;
        }
        return false;
    }
    while (it != end) {
        const PlayerTypes from = (*it)->GetFromPlayer();
        if (players.IsValid(from) && players.GetPlayer(from).GetControlType() == ePlayerControl &&
            (*it)->HasPendingStatement(from, eDirection)) return true;
        const PlayerTypes to = (*it)->GetToPlayer();
        if (players.IsValid(to) && players.GetPlayer(to).GetControlType() == ePlayerControl &&
            (*it)->HasPendingStatement(to, eDirection)) return true;
        ++it;
    }
    return false;
}

// Linux XP2 RVA 0x2913f90
bool Manager::HasPendingSessionStatements() {
    return !ms_kOpenSessions.empty();
}

// Linux XP2 RVA 0x2913fa0
bool Manager::HasPendingActions() {
    return ms_kPendingActions.size() != 0;
}

// Linux XP2 RVA 0x2913ef0
bool Manager::HasPendingAction(PlayerTypes ePlayer, DiplomacyDirection eDirection) {
    for (const PendingAction & kAction : ms_kPendingActions) {
        switch (eDirection) {
        case ANY_DIRECTION:
            if (kAction.GetFromPlayer() == ePlayer || ePlayer == kAction.GetToPlayer()) return true;
            break;
        case OUTGOING:
            if (kAction.GetFromPlayer() == ePlayer) return true;
            break;
        case INCOMING:
            if (kAction.GetToPlayer() == ePlayer) return true;
            break;
        default:
            break;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2912c20
Session::Instance * Manager::GetActiveSession() { return ms_pkActiveSession; }

// Linux XP2 RVA 0x2912d00
void Manager::SetActiveSession(SessionID id) { ms_pkActiveSession = FindOpenSession(id); }

// Linux XP2 RVA 0x29128e0
bool Manager::IsValidStatementType(Statement::Types::Type eStatementTypeID) {
    StatementCreatorMap::const_iterator it = ms_kStatementCreatorMap.find(static_cast<uint>(eStatementTypeID));
    const auto end = ms_kStatementCreatorMap.end();
    return it != end;
}

// Linux XP2 RVA 0x2912ba0
Statement::Instance * Manager::Create(Statement::Types::Type eStatementTypeID) {
    StatementCreatorMap::iterator itr = ms_kStatementCreatorMap.find(static_cast<uint>(eStatementTypeID));
    if (itr != ms_kStatementCreatorMap.end() && (*itr).second) return (*itr).second(eStatementTypeID);
    return nullptr;
}

// Linux XP2 RVA 0x2912940
Statement::Instance * Manager::Create(Statement::Types::Type eStatementTypeID, PlayerTypes eFromPlayer, PlayerTypes eToPlayer,
                                      const AI::AiStateInformation * xAiInfo) {
    auto * statement = Create(eStatementTypeID);
    if (statement) {
        statement->SetFromPlayer(eFromPlayer);
        statement->SetToPlayer(eToPlayer);
        if (xAiInfo) statement->SetAiInformation(*xAiInfo);
    }
    return statement;
}

// Linux XP2 RVA 0x2912fa0
Action::Instance * Manager::Create(Action::Types::Type eActionTypeID, PlayerTypes eFromPlayer, PlayerTypes eToPlayer,
                                   const AI::AiStateInformation * xAiInfo) {
    auto * action = Create(eActionTypeID);
    if (action) {
        action->SetFromPlayer(eFromPlayer);
        action->SetToPlayer(eToPlayer);
    }
    return action;
}

// Linux XP2 RVA 0x2913aa0
bool Manager::IsValidActionType(Action::Types::Type eActionTypeID) {
    ActionCreatorMap::const_iterator it = ms_kActionCreatorMap.find(static_cast<uint>(eActionTypeID));
    const auto end = ms_kActionCreatorMap.end();
    return it != end;
}

// Linux XP2 RVA 0x29135d0
bool Manager::Register(Statement::Types::Type eStatementTypeID, StatementCreatorFunc * pFunc) {
    StatementCreatorFunc * const creator = pFunc;
    const uint id = static_cast<uint>(eStatementTypeID);
    eastl::pair<uint const, StatementCreatorFunc *> entry(id, creator);
    ms_kStatementCreatorMap.insert(entry);
    return true;
}

// Linux XP2 RVA 0x2911fa0
bool Manager::RequestSession(Statement::Instance * pkInitialStatement) {
    const bool allowed = IsDiplomacyAllowed(CURRENT_GAME);
    if (!allowed || !Context::Globals::GetPlayer(pkInitialStatement->GetFromPlayer()).IsMajor()) return false;
    const bool isMajor = Context::Globals::GetPlayer(pkInitialStatement->GetFromPlayer()).IsMajor();
    if (!pkInitialStatement || !isMajor) return false;
    Log(pkInitialStatement, "Requesting Session (B)");
    if (!Context::Globals::GetPlayer(pkInitialStatement->GetFromPlayer()).IsHuman() &&
        !Context::Globals::GetPlayer(pkInitialStatement->GetToPlayer()).IsHuman()) {
        if (pkInitialStatement->GetResponseType() == Statement::ResponseTypes::Type(0))
            pkInitialStatement->SetResponseType(Statement::ResponseTypes::Type(0x7e9d1c4a));
        pkInitialStatement->Process(nullptr);
        Log(pkInitialStatement, "Requesting session between two AIs!");
        delete pkInitialStatement;
        return true;
    } else {
        const SessionID id = Session::MakeID(pkInitialStatement->GetFromPlayer(), pkInitialStatement->GetToPlayer());
        auto * session = FindOpenSession(id);
        if (!session) {
            session = new (Platform::GetMemBlockType(),
                C6_SRC_XP2_COMMON("Diplomacy_Manager.cpp"), 0x21a, 0x33, 0)
                Session::Instance();
            session->SetID(id);
            session->SetFromPlayer(pkInitialStatement->GetFromPlayer());
            session->SetToPlayer(pkInitialStatement->GetToPlayer());
            ms_kOpenSessions.push_back(SessionPtr(session));
            if (pkInitialStatement->GetResponseType() == Statement::ResponseTypes::Type(0))
                pkInitialStatement->SetResponseType(Statement::ResponseTypes::Type(0x7e9d1c4a));
            session->Add(pkInitialStatement);
            return true;
        } else {
            Log(pkInitialStatement, "Already has open session!");
            delete pkInitialStatement;
        }
    }
    return false;
}

// Linux XP2 RVA 0x29124f0
bool Manager::RestoreSession(Statement::Instance * pkStatement) {
    if (!IsDiplomacyAllowed(CURRENT_GAME) ||
        !Context::Globals::GetPlayer(pkStatement->GetFromPlayer()).IsMajor()) {
        delete pkStatement;
        return false;
    }
    const bool isMajor = Context::Globals::GetPlayer(pkStatement->GetFromPlayer()).IsMajor();
    if (!pkStatement || !isMajor) {
        delete pkStatement;
        return false;
    }
    Log(pkStatement, "Restoring Session");
    if (!Context::Globals::GetPlayer(pkStatement->GetFromPlayer()).IsHuman() &&
        !Context::Globals::GetPlayer(pkStatement->GetToPlayer()).IsHuman()) {
        delete pkStatement;
        return false;
    }
    const PlayerTypes from = pkStatement->GetFromPlayer();
    const PlayerTypes to = pkStatement->GetToPlayer();
    const SessionID id = Session::MakeID(from, to);
    Session::Instance * session = FindOpenSession(id);
    if (!session) {
        session = new (Platform::GetMemBlockType(),
            C6_SRC_XP2_COMMON("Diplomacy_Manager.cpp"), 0x254, 0x33, 0)
            Session::Instance();
        session->SetID(id);
        session->SetFromPlayer(pkStatement->GetFromPlayer());
        session->SetToPlayer(pkStatement->GetToPlayer());
        ms_kOpenSessions.push_back(SessionPtr(session));
    }
    if (session) {
        session->Process(pkStatement);
        return true;
    }
    delete pkStatement;
    return false;
}

// Linux XP2 RVA 0x29126f0
bool Manager::RequestSession(PlayerTypes eFromPlayer, PlayerTypes eToPlayer, Statement::Types::Type eType,
                             const Statement::ParameterMap * pkValues) {
    if (!Player::Manager::GetInstance().IsAlive(eToPlayer)) return false;
    if (!IsDiplomacyAllowed(CURRENT_GAME)) return false;
    if (!Context::Globals::GetPlayer(eFromPlayer).IsMajor() ||
        !Context::Globals::GetPlayer(eToPlayer).IsMajor()) return false;
    if (IsValidStatementType(eType)) {
        const SessionID id = Session::MakeID(eFromPlayer, eToPlayer);
        if (!HasOpenSession(id)) {
            auto * session = new (Platform::GetMemBlockType(),
                C6_SRC_XP2_COMMON("Diplomacy_Manager.cpp"), 0x280, 0x33, 0)
                Session::Instance();
            session->SetID(id);
            session->SetFromPlayer(eFromPlayer);
            session->SetToPlayer(eToPlayer);
            ms_kOpenSessions.push_back(SessionPtr(session));
            auto * statement = Create(eType, eFromPlayer, eToPlayer, nullptr);
            statement->SetResponseType(Statement::ResponseTypes::Type(0x7e9d1c4a));
            if (pkValues) statement->FromVariants(*pkValues);
            Log(statement, "Requesting Session (A)");
            session->Add(statement);
            return true;
        }
        Log(eFromPlayer, eToPlayer, "Requested Session but already had one open");
    }
    return false;
}

// Linux XP2 RVA 0x2912a20
bool Manager::AddStatement(SessionID id, Statement::Instance * pkStatement) {
    if (pkStatement->GetFromPlayer() != Context::Globals::GetLocalPlayer() &&
        Player::Manager::GetInstance().GetPlayer(pkStatement->GetFromPlayer()).IsHuman()) {
        delete pkStatement;
        return true;
    }
    Session::Instance * session = FindOpenSession(id);
    if (!session) {
        delete pkStatement;
        return false;
    }
    session->Add(pkStatement);
    return true;
}

// Linux XP2 RVA 0x2912b40
bool Manager::ProcessStatement(PlayerTypes ePlayer, PlayerTypes eOtherPlayer,
                               const Statement::ParameterMap & kValues) {
    if (!IsDiplomacyAllowed(CURRENT_GAME)) return false;
    Statement::Instance * statement = Create(static_cast<Statement::Types::Type>(static_cast<uint>(kValues.GetVariant(0xbaef29be))));
    if (statement) {
        statement->FromVariants(kValues);
        return ProcessStatement(statement);
    }
    return false;
}

// Linux XP2 RVA 0x2912c30
bool Manager::AbandonSession(SessionID id, PlayerTypes eFromPlayer) {
    auto it = ms_kOpenSessions.begin();
    while (it != ms_kOpenSessions.end()) {
        if ((*it)->GetID() == id && (eFromPlayer == PlayerTypes::NO_PLAYER ||
            eFromPlayer == Player::Manager::GetInstance().GetLocalPlayer() ||
            Player::Manager::GetInstance().IsAI(eFromPlayer))) {
            Session::Instance * session = it->get();
            if (session == GetActiveSession()) ms_pkActiveSession = nullptr;
            it->release();
            delete session;
            ms_kOpenSessions.erase(it);
            return true;
        }
        ++it;
    }
    return false;
}

// Linux XP2 RVA 0x2912d20
bool Manager::ProcessSession(SessionID id, Session::CommandTypes::Type eCommand, PlayerTypes eFromPlayer,
                             const Statement::ParameterMap & kValues) {
    if (eCommand == Session::CommandTypes::Type(0x1baabc8b)) return HandleCloseSession(id, eFromPlayer);
    Session::Instance * session = FindOpenSession(id);
    if (session) {
        session->Process(eCommand, eFromPlayer, kValues);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2912eb0
bool Manager::HasQueuedSession(PlayerTypes ePlayer) {
    auto it = ms_kOpenSessions.begin();
    while (it != ms_kOpenSessions.end()) {
        if ((*it)->HasQueuedStatements() &&
            ((*it)->GetFromPlayer() == ePlayer || (*it)->GetToPlayer() == ePlayer)) return true;
        ++it;
    }
    return false;
}

// Linux XP2 RVA 0x2911900
bool Manager::ProcessPendingSessionStatement(PlayerTypes ePlayer, PlayerTypes eOtherPlayer, DiplomacyDirection eDirection) {
    for (auto itr = ms_kOpenSessions.begin(); itr != ms_kOpenSessions.end(); ++itr) {
        if (eDirection != OUTGOING) continue;
        if (((*itr)->GetFromPlayer() == ePlayer || (*itr)->GetToPlayer() == ePlayer) &&
            (eOtherPlayer == PlayerTypes::NO_PLAYER || (*itr)->GetToPlayer() == eOtherPlayer ||
             (*itr)->GetFromPlayer() == eOtherPlayer)) {
            if (auto * statement = (*itr)->RemoveNextPendingStatement(ePlayer, eOtherPlayer, eDirection)) {
                ProcessStatement(statement);
                return true;
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2913fc0
Session::MemberTypes::Type Manager::GetSessionMemberType(SessionID id) {
    const PlayerTypes first = Session::GetPlayer1FromID(id);
    const PlayerTypes second = Session::GetPlayer2FromID(id);
    const auto& players = Player::Manager::GetInstance();
    if (players.IsValid(first) && players.IsValid(second)) {
        if (players.IsHuman(first)) {
            if (players.IsHuman(second)) return Session::MemberTypes::Type::HUMAN_VS_HUMAN;
            return Session::MemberTypes::Type::AI_VS_HUMAN;
        } else {
            if (players.IsHuman(second)) return Session::MemberTypes::Type::AI_VS_HUMAN;
            return Session::MemberTypes::Type::AI_VS_AI;
        }
    }
    return Session::MemberTypes::Type::INVALID;
}

} // namespace GameCore::Diplomacy

namespace GameCore::Diplomacy {

// Linux XP2 RVA 0x2913d30
bool Manager::IsActionAllowed(Action::Types::Type eActionTypeID, DiplomacyAllowedTypes eType) {
    const auto& kConfiguration = *Context::Globals::GetConfiguration();
    bool bAllowed = true;
    if (eType == CURRENT_GAME) {
        if (kConfiguration.IsHotseat()) eType = HOTSEAT;
        else if (kConfiguration.IsNetworkMultiplayer()) eType = ASYNC_MP;
    }
    switch (eActionTypeID) {
    case Action::Types::Type::MAKE_DEAL:
        if (!Context::Globals::GetContext()->GetCapabilities()->HasCapability(0xd4ae9403))
            bAllowed = false;
        if ((eType & ASYNC_MP) && !bAllowed) bAllowed = true;
        if (eType & SYNC_MP) bAllowed = false;
        break;
    case Action::Types::Type::SET_WAR_STATE:
        break;
    default:
        bAllowed = !(eType & SYNC_MP);
        break;
    }
    return bAllowed;
}

// Linux XP2 RVA 0x2913a20
Action::Instance * Manager::CreateAction(const ::Data::TypedVariantMap & kValues) {
    const auto type = static_cast<Action::Types::Type>(static_cast<uint>(kValues.GetVariant(0xecdf8382)));
    const PlayerTypes from = static_cast<PlayerTypes>(static_cast<uint>(kValues.GetVariant(0x9c594aff)));
    const PlayerTypes to = static_cast<PlayerTypes>(static_cast<uint>(kValues.GetVariant(0x18383f56)));
    auto * action = Create(type, from, to, nullptr);
    if (action) action->FromVariants(kValues);
    return action;
}

// Linux XP2 RVA 0x2912f20
bool Manager::ProcessAction(PlayerTypes ePlayer, PlayerTypes eOtherPlayer, const ::Data::TypedVariantMap & kValues) {
    const auto type = static_cast<Action::Types::Type>(static_cast<uint>(kValues.GetVariant(0xecdf8382)));
    auto * action = Create(type, ePlayer, eOtherPlayer, nullptr);
    if (!action) return false;
    Log(action, "Processing Action");
    action->FromVariants(kValues);
    RemovePendingAction(action);
    action->Process();
    delete action;
    return true;
}

// Linux XP2 RVA 0x29131c0
void Manager::RemovePendingAction(const Action::Instance * pkAction) {
    PendingAction key(static_cast<uint>(pkAction->GetType()), pkAction->GetFromPlayer(), pkAction->GetToPlayer());
    auto it = ms_kPendingActions.begin();
    while (it != ms_kPendingActions.end()) {
        if (it->GetType() == static_cast<uint>(pkAction->GetType()) &&
            it->GetFromPlayer() == pkAction->GetFromPlayer() &&
            it->GetToPlayer() == pkAction->GetToPlayer()) {
            ms_kPendingActions.erase(it);
            return;
        }
        ++it;
    }
}

// Linux XP2 RVA 0x29132a0
bool Manager::CloseSession(SessionID id) {
    Session::Instance * session = FindOpenSession(id);
    if (!session) return false;
    Log(session->GetFromPlayer(), session->GetToPlayer(), "Closing Session");
    session->Close(Player::Manager::GetInstance().GetLocalPlayer());
    return true;
}

// Linux XP2 RVA 0x2912d70
bool Manager::HandleCloseSession(SessionID id, PlayerTypes eFromPlayer) {
    auto it = ms_kOpenSessions.begin();
    while (it != ms_kOpenSessions.end()) {
        if ((*it)->GetID() == id && (eFromPlayer == PlayerTypes::NO_PLAYER ||
            eFromPlayer == Player::Manager::GetInstance().GetLocalPlayer() || Player::Manager::GetInstance().IsAI(eFromPlayer))) {
            if (it->get() == GetActiveSession()) ms_pkActiveSession = nullptr;
            Session::Instance * closed = it->get();
            it->release();
            ms_kClosedSessions.push_back(SessionPtr(closed));
            ms_kOpenSessions.erase(it);
            Reporting::Event::Send(0x14410052, static_cast<int>(id));
            Process();
            return true;
        }
        ++it;
    }
    return false;
}

// Linux XP2 RVA 0x2913300
void Manager::CloseAllOpenSessions() {
    SessionIDList ids;
    auto it = ms_kOpenSessions.begin();
    while (it != ms_kOpenSessions.end()) {
        ids.push_back((*it)->GetID());
        ++it;
    }
    if (ids.empty()) return;
    Interfaces::ILogFile1 * pkLogFile = Context::Globals::GetLogging()->GetLogFile(0x29df0af7u);
    auto id = ids.begin();
    const auto idsEnd = ids.end();
    while (id != idsEnd) {
        if (pkLogFile && pkLogFile->IsEnabled()) {
            pkLogFile->Message("%d,,,,,,, Close All Open Sessions: Closing Open Session %u\r\n",
                               Game::GetInstance().GetCurrentGameTurn(), *id);
        }
        HandleCloseSession(*id, PlayerTypes::NO_PLAYER);
        ++id;
    }
}

// Linux XP2 RVA 0x2913420
void Manager::Process() {
    if (!GetActiveSession()) {
        const PlayerTypes local = Game::GetInstance().GetLocalPlayer();
        if (local != PlayerTypes::NO_PLAYER) {
            auto it = ms_kOpenSessions.begin();
            while (it != ms_kOpenSessions.end()) {
                const PlayerTypes from = (*it)->GetFromPlayer();
                const PlayerTypes to = (*it)->GetToPlayer();
                if ((from == local && !Player::Manager::GetInstance().GetPlayer(to).IsHuman()) ||
                    (to == local && !Player::Manager::GetInstance().GetPlayer(from).IsHuman())) {
                    SetActiveSession((*it)->GetID());
                    break;
                }
                ++it;
            }
        }
    }
    if (GetActiveSession()) {
        if (GetActiveSession()->HasQueuedStatements()) GetActiveSession()->ProcessQueue();
    }
}

// Linux XP2 RVA 0x2913510
void Manager::ProcessPending() {
    Player::List players = Player::Manager::GetInstance().GetWasEverAlive();
    auto it = players.begin();
    const auto end = players.end();
    while (it != end) {
        Player::Instance * player = *it;
        const PlayerTypes id = player->GetID();
        if (player->IsAI()) {
            while (ProcessPendingSessionStatement(id, PlayerTypes::NO_PLAYER, OUTGOING)) {}
        }
        ++it;
    }
}

// Linux XP2 RVA 0x2913620
bool Manager::IsStatementTypeInGroup(Statement::Types::Type eStatementTypeID, Statement::Groups::Group eStatementGroupID) {
    using Group = Statement::Groups::Group;
    using Type = Statement::Types::Type;
    switch (eStatementGroupID) {
    case Group::WAR:
        if (eStatementTypeID == Type::DECLARE_SURPRISE_WAR ||
            eStatementTypeID == Type::DECLARE_FORMAL_WAR ||
            eStatementTypeID == Type::DECLARE_HOLY_WAR ||
            eStatementTypeID == Type::DECLARE_LIBERATION_WAR ||
            eStatementTypeID == Type::DECLARE_RECONQUEST_WAR ||
            eStatementTypeID == Type::DECLARE_PROTECTORATE_WAR ||
            eStatementTypeID == Type::DECLARE_COLONIAL_WAR ||
            eStatementTypeID == Type::DECLARE_TERRITORIAL_WAR ||
            eStatementTypeID == Type::DECLARE_GOLDEN_AGE_WAR ||
            eStatementTypeID == Type::DECLARE_EMERGENCY_WAR ||
            eStatementTypeID == Type::DECLARE_WAR_OF_RETRIBUTION ||
            eStatementTypeID == Type::DECLARE_IDEOLOGICAL_WAR ||
            eStatementTypeID == Type::DECLARE_JOINT_FORMAL_WAR ||
            eStatementTypeID == Type::DECLARE_JOINT_HOLY_WAR ||
            eStatementTypeID == Type::DECLARE_JOINT_LIBERATION_WAR ||
            eStatementTypeID == Type::DECLARE_JOINT_RECONQUEST_WAR ||
            eStatementTypeID == Type::DECLARE_JOINT_PROTECTORATE_WAR ||
            eStatementTypeID == Type::DECLARE_JOINT_COLONIAL_WAR ||
            eStatementTypeID == Type::DECLARE_JOINT_TERRITORIAL_WAR ||
            eStatementTypeID == Type::DECLARE_JOINT_GOLDEN_AGE_WAR ||
            eStatementTypeID == Type::DECLARE_JOINT_WAR_OF_RETRIBUTION ||
            eStatementTypeID == Type::DECLARE_JOINT_IDEOLOGICAL_WAR ||
            eStatementTypeID == Type::DEFEAT)
            return true;
        break;
    case Group::PEACE:
        if (eStatementTypeID == Type::DEFEAT ||
            eStatementTypeID == Type::MAKE_PEACE)
            return true;
        break;
    case Group::WARNING:
        if (eStatementTypeID == Type::WARNING_DONT_SETTLE_NEAR_ME ||
            eStatementTypeID == Type::WARNING_TOO_MANY_TROOPS_NEAR_ME ||
            eStatementTypeID == Type::WARNING_STOP_SPYING_ON_ME ||
            eStatementTypeID == Type::WARNING_STOP_DIGGING_UP_ARTIFACTS ||
            eStatementTypeID == Type::WARNING_STOP_CONVERTING_MY_CITIES ||
            eStatementTypeID == Type::DENOUNCE ||
            eStatementTypeID == Type::DIPLOMATIC_WARNING ||
            eStatementTypeID == Type::DIPLOMATIC_HIDDEN_AGENDA_WARNING)
            return true;
        break;
    case Group::KUDO:
        if (eStatementTypeID == Type::DIPLOMATIC_KUDO ||
            eStatementTypeID == Type::WARNING_TOO_MANY_TROOPS_NEAR_ME ||
            eStatementTypeID == Type::WARNING_STOP_SPYING_ON_ME ||
            eStatementTypeID == Type::WARNING_STOP_DIGGING_UP_ARTIFACTS ||
            eStatementTypeID == Type::WARNING_STOP_CONVERTING_MY_CITIES)
            return true;
        break;
    case Group::DEAL:
        if (eStatementTypeID == Type::MAKE_DEAL ||
            eStatementTypeID == Type::MAKE_DEMAND ||
            eStatementTypeID == Type::DECLARE_FRIEND ||
            eStatementTypeID == Type::MAKE_PEACE ||
            eStatementTypeID == Type::DIPLOMATIC_DELEGATION ||
            eStatementTypeID == Type::RESIDENT_EMBASSY ||
            eStatementTypeID == Type::OPEN_BORDERS ||
            eStatementTypeID == Type::MAKE_ALLIANCE ||
            eStatementTypeID == Type::RENEW_ALLIANCE)
            return true;
        break;
    default:
        break;
    }
    return false;
}

// Linux XP2 RVA 0x2913950
bool Manager::Register(Action::Types::Type eActionTypeID, ActionCreatorFunc * pFunc) {
    ActionCreatorFunc * const creator = pFunc;
    const uint id = static_cast<uint>(eActionTypeID);
    eastl::pair<uint const, ActionCreatorFunc *> entry(id, creator);
    ms_kActionCreatorMap.insert(entry);
    return true;
}

// Linux XP2 RVA 0x29139a0
Action::Instance * Manager::Create(Action::Types::Type eActionTypeID) {
    ActionCreatorMap::iterator itr = ms_kActionCreatorMap.find(static_cast<uint>(eActionTypeID));
    if (itr != ms_kActionCreatorMap.end() && (*itr).second) return (*itr).second(eActionTypeID);
    return nullptr;
}

// Linux XP2 RVA 0x2913b70
bool Manager::SendAction(Action::Instance * pkAction) {
    if (!pkAction || !IsActionAllowed(pkAction->GetType(), CURRENT_GAME)) {
        delete pkAction;
        return false;
    }
    Messages::DiplomacyAction message;
    message.Init(*pkAction);
    const uint flags = pkAction->GetFlags();
    PlayerTypes eSender;
    PlayerTypes eReceiver;
    if (flags & 2u) {
        eSender = pkAction->GetToPlayer();
        eReceiver = pkAction->GetFromPlayer();
    } else {
        eSender = pkAction->GetFromPlayer();
        eReceiver = pkAction->GetToPlayer();
    }
    if (Player::Manager::GetInstance().IsHuman(eReceiver)) {
        if (Player::Manager::GetInstance().IsHuman(eSender)) {
            if (Player::Manager::GetInstance().GetLocalPlayer() == eSender ||
                Player::Manager::GetInstance().GetLocalPlayer() == eReceiver ||
                Context::Globals::GetConfiguration()->IsSynchronousMultiplayer()) {
                Log(pkAction, "Sending Action");
                Messages::Manager::BroadcastMessage(message);
            }
        } else {
            Log(pkAction, "Processing Action From AI to Human");
            pkAction->Process();
        }
    } else if (Player::Manager::GetInstance().IsHuman(eSender)) {
        if (Player::Manager::GetInstance().GetLocalPlayer() == eSender ||
            Context::Globals::GetConfiguration()->IsSynchronousMultiplayer()) {
            Log(pkAction, "Sending Action");
            Messages::Manager::BroadcastMessage(message);
        }
    } else {
        Log(pkAction, "Processing Action From AI to AI");
        pkAction->Process();
    }
    delete pkAction;
    return true;
}

// Linux XP2 RVA 0x2914aa0
void Manager::ValidatePending(PlayerTypes ePlayer) {
    auto & players = Player::Manager::GetInstance();
    if (!players.GetValidPlayer(ePlayer)) return;
    SessionIDList ids;
    auto it = ms_kOpenSessions.begin();
    while (it != ms_kOpenSessions.end()) {
        Session::Instance * session = it->get();
        if (GetActiveSession() != session && session->GetFromPlayer() == ePlayer) {
            session->Validate();
            if (!session->HasQueuedStatements() && !session->HasPendingStatement(ePlayer, ANY_DIRECTION)) ids.push_back(session->GetID());
        }
        ++it;
    }
    auto id = ids.begin();
    const auto idsEnd = ids.end();
    while (id != idsEnd) {
        AbandonSession(*id, PlayerTypes::NO_PLAYER);
        ++id;
    }
}

// Linux XP2 RVA 0x2914bd0
void Manager::OnGameTurnEnded(uint currentTurn) {
    if (ms_kOpenSessions.size() > 0) {
        if (auto * log = Context::Globals::GetLogging()->GetLogFile(0x29df0af7u)) {
            if (log->IsEnabled()) {
                log->Message("%d,,,,,,, Game Turn Ended: Close %i Open Sessions.\r\n",
                             Game::GetInstance().GetCurrentGameTurn(), ms_kOpenSessions.size());
            }
        }
        CloseAllOpenSessions();
    }
}

} // namespace GameCore::Diplomacy

namespace GameCore::Diplomacy {

// Linux XP2 RVA 0x29112c0
void Manager::Initialize(Game::Instance * pkGame) {
    Context::Globals::GetLogging()->SetLogFileName(
        0x29df0af7u, L"DiplomacyManager.csv", 0, "Game Turn, From, To, Initiator, Type, SubType, Message");
    Context::Globals::GetLogging()->SetTypeEnabled(0x29df0af7u, true);
    auto * database = Context::Globals::GetContext()->GetGameplayDatabase();
    {
        Database::QueryPtr query(database->Query("SELECT Type FROM DiplomacyMoodTypes ORDER BY rowid", -1));
        while (query->Step()) RegisterName(query->GetText(0));
    }
    {
        Database::QueryPtr query(database->Query("SELECT Type FROM DiplomacyStatementTypes ORDER BY rowid", -1));
        while (query->Step()) RegisterName(query->GetText(0));
    }
    {
        Database::QueryPtr query(database->Query("SELECT Type FROM DiplomacyStatementSubTypes ORDER BY rowid", -1));
        while (query->Step()) RegisterName(query->GetText(0));
    }
    {
        Database::QueryPtr query(database->Query("SELECT mods.ModifierId FROM Modifiers mods INNER JOIN TypeTags tags ON mods.ModifierType = tags.Type WHERE tags.Tag = 'DIPLOMACY_MODIFIER'", -1));
        while (query->Step()) RegisterName(query->GetText(0));
    }
    RegisterName("AI");
    RegisterName("HUMAN");
    RegisterName("CLOSE");
    RegisterName("RESTORE");
    RegisterName("INITIAL");
    RegisterName("ACKNOWLEDGE");
    RegisterName("POSITIVE");
    RegisterName("NEGATIVE");
    RegisterName("RESPONSE_IGNORE");
    Statement::Instance::Register();
    Statement::FirstMeeting::Register();
    Statement::Greeting::Register();
    Statement::Response::Register();
    Statement::DeclareWar::Register();
    Statement::MakePeace::Register();
    Statement::Warning::Register();
    Statement::Delegation::Register();
    Statement::Embassy::Register();
    Statement::OpenBorders::Register();
    Statement::DeclareFriend::Register();
    Statement::Denounce::Register();
    Statement::MakeAlliance::Register();
    Statement::MakeDeal::Register();
    Statement::MakeDemand::Register();
    Statement::Defeat::Register();
    Statement::RenewAlliance::Register();
    Action::Instance::Register();
    Action::SetWarState::Register();
    Action::SetDelegation::Register();
    Action::SetEmbassy::Register();
    Action::SetOpenBorders::Register();
    Action::SetFriend::Register();
    Action::SetDenounced::Register();
    Action::SetAllied::Register();
    Action::StatementResult::Register();
    Action::SetPromise::Register();
    Action::RenewAlliance::Register();
    auto * game = Context::Globals::GetContext()->GetGame();
    if (game) {
        ms_OnGameTurnEndedHandle = game->GetSignals().OnGameTurnEnded.Subscribe(
            [](uint turn) { Manager::OnGameTurnEnded(turn); });
    }
}

// Linux XP2 RVA 0x29115f0
void Manager::Uninitialize() {
    ms_mHashToName.clear();
    ms_kStatementCreatorMap.clear();
    ms_kActionCreatorMap.clear();
    ms_kOpenSessions.clear();
    ms_kClosedSessions.clear();
    ms_kPendingActions.clear();
    ms_pkActiveSession = nullptr;
    ms_OnGameTurnEndedHandle.Unsubscribe();
    Context::Globals::GetLogging()->SetTypeEnabled(0x29df0af7u, false);
}

// Linux XP2 RVA 0x29119b0
bool Manager::ProcessStatement(Statement::Instance * pkStatement) {
    if (!pkStatement) return false;
    const PlayerTypes local = Player::Manager::GetInstance().GetLocalPlayer();
    const auto& configuration = *Context::Globals::GetConfiguration();
    Log(pkStatement, "Processing Statement");
    if (pkStatement->GetFromPlayer() == local || pkStatement->GetToPlayer() == local) {
        if (configuration.IsAnyMultiplayer()) {
            bool bIsProcessing = false;
            bool bDeleteStatement = true;
            const auto& toPlayer = Player::Manager::GetInstance().GetPlayer(pkStatement->GetToPlayer());
            const auto& fromPlayer = Player::Manager::GetInstance().GetPlayer(pkStatement->GetFromPlayer());
            const bool bIsHumanToHuman = toPlayer.IsHuman() == fromPlayer.IsHuman();
            if (bIsHumanToHuman) {
                if (toPlayer.GetID() == local) {
                    if (GetActiveSession() && GetActiveSession()->GetID() == pkStatement->GetSessionID()) {
                        bIsProcessing = true;
                        bDeleteStatement = false;
                    }
                } else {
                    bDeleteStatement = false;
                }
            } else {
                if ((toPlayer.GetID() == local && toPlayer.IsTurnActive()) ||
                    (fromPlayer.GetID() == local && fromPlayer.IsTurnActive())) {
                    if (fromPlayer.GetID() == local ||
                        (GetActiveSession() && GetActiveSession()->GetID() == pkStatement->GetSessionID())) {
                        bIsProcessing = true;
                        bDeleteStatement = false;
                    }
                }
            }
            pkStatement->SendNotification(nullptr, bIsProcessing);
            if (bDeleteStatement) {
                Log(pkStatement, "Notification sent; closing local session");
                AbandonSession(pkStatement->GetSessionID(), fromPlayer.GetID());
                delete pkStatement;
                return true;
            }
        }
        Session::Instance * session = FindOpenSession(pkStatement->GetSessionID());
        if (!session) {
            session = new (Platform::GetMemBlockType(),
                C6_SRC_XP2_COMMON("Diplomacy_Manager.cpp"), 0x339, 0x33, 0)
                Session::Instance();
            session->SetID(pkStatement->GetSessionID());
            session->SetFromPlayer(pkStatement->GetFromPlayer());
            session->SetToPlayer(pkStatement->GetToPlayer());
            ms_kOpenSessions.push_back(SessionPtr(session));
        }
        if (!GetActiveSession()) SetActiveSession(session->GetID());
        if (session == GetActiveSession()) {
            Log(pkStatement, "Processing Immediately");
            session->Process(pkStatement);
        } else {
            Log(pkStatement, "Adding To Queue");
            session->AddToQueue(pkStatement);
        }
        return true;
    } else {
        if (configuration.IsAnyMultiplayer()) {
            Log(pkStatement, "Not for local adding to notification");
            pkStatement->SendNotification(nullptr, false);
            Log(pkStatement, "Notification sent; closing session");
            AbandonSession(pkStatement->GetSessionID(), PlayerTypes::NO_PLAYER);
        }
        delete pkStatement;
        return false;
    }
}

// Linux XP2 RVA 0x2912990
void Manager::Log(PlayerTypes from, PlayerTypes to, const char* text) {
    auto* log = Context::Globals::GetLogging()->GetLogFile(0x29df0af7u);
    if (log && log->IsEnabled())
        log->Message("%d, %d, %d, ?, ?, ?, ?, %s\r\n", Game::GetInstance().GetCurrentGameTurn(), from, to,
                     text ? text : "");
}

// Linux XP2 RVA 0x2912270
void Manager::Log(const Statement::Instance* statement, const char* text) {
    if (!statement) return;
    auto* log = Context::Globals::GetLogging()->GetLogFile(0x29df0af7u);
    if (!log || !log->IsEnabled()) return;
    ::String::Buffer<256, ::String::ASCII> type;
    ::String::Buffer<256, ::String::ASCII> subType;
    ::String::Buffer<256, ::String::ASCII> responseType;
    log->Message("%d, %d, %d, %d, %s, %s, %s, %s\r\n", Game::GetInstance().GetCurrentGameTurn(),
                 statement->GetFromPlayer(), statement->GetToPlayer(), statement->GetInitiator(),
                 GetKeyNameOrNumber(uint(statement->GetType()), type.GetBufferWriter(), type.GetBufferSize()),
                 GetKeyNameOrNumber(uint(statement->GetSubType()), subType.GetBufferWriter(), subType.GetBufferSize()),
                 GetKeyNameOrNumber(uint(statement->GetResponseType()), responseType.GetBufferWriter(),
                                    responseType.GetBufferSize()),
                 text ? text : "");
}

// Linux XP2 RVA 0x2912fe0
void Manager::Log(const Action::Instance* action, const char* text) {
    if (!action) return;
    auto* log = Context::Globals::GetLogging()->GetLogFile(0x29df0af7u);
    if (!log || !log->IsEnabled()) return;
    ::String::Buffer<256, ::String::ASCII> type;
    ::String::Buffer<256, ::String::ASCII> subType;
    log->Message("%d, %d, %d, ?, %s, %s, ?, %s\r\n", Game::GetInstance().GetCurrentGameTurn(),
                 action->GetFromPlayer(), action->GetToPlayer(),
                 GetKeyNameOrNumber(uint(action->GetType()), type.GetBufferWriter(), type.GetBufferSize()),
                 GetKeyNameOrNumber(action->GetSubType(), subType.GetBufferWriter(), subType.GetBufferSize()),
                 text ? text : "");
}

} // namespace GameCore::Diplomacy

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TraitModifier.h"
#include "Reconstruction/src/Localization/Functions.hpp"

namespace Localization {
// Exported by Localization_FinalRelease.dll.
class StringDictionary {
public:
    __declspec(dllimport) bool HasKey(const char*, unsigned int) const;
};
__declspec(dllimport) const StringDictionary& GetStringDictionary();
}
namespace GameCore::Diplomacy {

using ReasonType = AI::AiReasonTypes::Type;

static bool FindDialogKey(char* output, uint size, const ::String::Basic& key,
                          const char* token, const char* first, const char* second, const char* third) {
    const auto& dictionary = Localization::GetStringDictionary();
    const char* choices[] = {first, second, third};
    for (const char* choice : choices) {
        ::String::Basic candidate(key);
        candidate.Replace(token, choice);
        const uint length = static_cast<uint>(candidate.GetLength());
        if (dictionary.HasKey(candidate.c_str(), length)) {
            if (output) ::strncpy_s(output, size, candidate.c_str(), length);
            return true;
        }
    }
    if (output) ::strncpy_s(output, size, key.c_str(), key.GetLength());
    return false;
}

bool Manager::FindTextKey(char* output, uint size, const char* key, PlayerTypes player,
                          MoodTypes::Type mood, PlayerTypes) {
    const auto& config = Context::Globals::GetConfiguration()->GetPlayerConfiguration(static_cast<uint>(player));
    const char* leaders[] = {config.GetLeaderTypeName(false), "LEADER_ANY", "ANY"};
    for (const char* leader : leaders) {
        ::String::Basic text(key);
        text.Replace("$(LEADER)", leader);
        if (FindDialogKey(output, size, text, "$(MOOD)", GetKeyName(static_cast<uint>(mood)), "ANY", "NEUTRAL"))
            return true;
    }
    return false;
}

static bool FindLeaderReasonKey(char* output, uint size, const char* key, const char* leader,
                                ReasonType reason, IDType detail) {
    ::String::Basic text(key);
    switch (reason) {
    case ReasonType::MODIFIER:
    case ReasonType::MODIFIER_KUDO:
    case ReasonType::MODIFIER_WARNING: {
        ::String::Buffer<256, ::String::ASCII> name;
        name.Format("REASON_%s", Manager::GetKeyName(detail));
        text.Replace("$(REASON)", name.c_str());
        break;
    }
    case ReasonType::NO_REASON:
        text.Replace("$(REASON)", "REASON_ANY");
        break;
    case ReasonType::OPPORTUNITY:
        text.Replace("$(REASON)", "REASON_OPPORTUNITY");
        break;
    default:
        if (text.IsEmpty()) return false;
        break;
    }
    return FindDialogKey(output, size, text, "$(LEADER)", leader, "LEADER_ANY", "ANY");
}

bool Manager::FindReasonTextKey(char* output, uint size, const char* key, PlayerTypes player,
                                ReasonType reason, IDType detail) {
    const auto& config = Context::Globals::GetConfiguration()->GetPlayerConfiguration(static_cast<uint>(player));
    return FindLeaderReasonKey(output, size, key, config.GetLeaderTypeName(false), reason, detail) ||
           FindLeaderReasonKey(output, size, key, config.GetLeaderTypeName(false), ReasonType::NO_REASON, detail);
}

Localization::String Manager::FindReasonAgendaTextKey(PlayerTypes from, PlayerTypes to,
                                                      ReasonType reason, IDType detail) {
    Localization::String result;
    if (reason != ReasonType::MODIFIER_KUDO && reason != ReasonType::MODIFIER_WARNING) return result;
    const auto& speaker = Player::Manager::GetInstance().GetPlayer(from);
    const auto& listener = Player::Manager::GetInstance().GetPlayer(to);
    for (auto type : speaker.GetAgendas()) {
        if (static_cast<int>(type) == -1) continue;
        const auto* agenda = Definitions::GetAgendaDefinitions().Find(static_cast<uint>(type));
        if (!agenda) continue;
        for (const auto* trait : agenda->GetTraitCollection()) {
            if (!trait) continue;
            for (const auto* modifier : trait->GetModifierCollection()) {
                if (!modifier || modifier->GetModifierIdHash() != detail) continue;
                if (listener.GetDiplomacy().GetVisibilityOn(from) < speaker.GetVisibilityForAgenda(type)) return result;
                result = Localization::Lookup(reason == ReasonType::MODIFIER_KUDO
                    ? "LOC_DIPLO_KUDO_AGENDA_EXPLANATION" : "LOC_DIPLO_WARNING_AGENDA_EXPLANATION");
                result << speaker.GetName();
                result.NameArgument(result.GetArgumentCount(), "Name");
                result << agenda->GetName();
                result.NameArgument(result.GetArgumentCount(), "Agenda");
                return result;
            }
        }
    }
    return result;
}

} // namespace GameCore::Diplomacy
#endif

namespace GameCore::Diplomacy {

// Linux XP2 RVA 0x2911220
const char* Manager::GetSafeKeyName(uint uiKey) {
    const auto* name = GetKeyName(uiKey);
    return name ? name : "Unknown";
}

// Linux XP2 RVA 0x2912200
bool Manager::IsDiplomacyAllowed(DiplomacyAllowedTypes eType) {
    auto * context = Context::Globals::GetContext();
    const bool enabled = context->GetCapabilities()->HasCapability(0x6b488f66);
    if (!enabled) return false;
    auto * config = Context::Globals::GetConfiguration();
    if (eType == CURRENT_GAME) {
        if (config->IsHotseat()) eType = HOTSEAT;
        else if (config->IsNetworkMultiplayer()) eType = ASYNC_MP;
    }
    return (eType & SYNC_MP) == 0;
}

} // namespace GameCore::Diplomacy
