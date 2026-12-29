#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.h"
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
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Session.h"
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
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstanceProposal.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.parts/Agreements.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeDeal.parts/MakeDeal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TradeParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/WaterDamageParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GrievanceParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GarrisonParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BuyPlotRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/EconomicParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/EraParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersTrade.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BombardParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BarbarianCampParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/DistrictPopulationParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TreasuryParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersGoodyHut.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/RiverDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersStrategy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersCapture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersTourism.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CombatParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersUnitProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CostEscalation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/OuterDefenseCooldown.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.parts/Agreements.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Captive.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Cities.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Favor.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Gold.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_GreatWork.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Resources.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/ItemCreator.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PendingDeal.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PlayerDeals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PlayerWorkingDeals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/WorkingDeal.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Session.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeDeal.parts/MakeDeal.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/NotificationID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include <algorithm>
#include <utility>
#include "Reconstruction/inc/GameCore/Diplomacy/Deal/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

#ifdef _MSC_VER
// WorkingDeal owns two unique_ptrs. EASTL's default allocator always compares
// equal, so swapping its vectors only needs to exchange the buffers. Avoid
// instantiating the unequal-allocator fallback that copies every deal.
namespace eastl {
template<>
inline void vector<GameCore::Diplomacy::Deal::WorkingDeal, allocator>::swap(this_type& other) {
    DoSwap(other);
}
} // namespace eastl
#endif

namespace GameCore::Diplomacy::Deal {

static const int CurrentVersion = 2;

static MasterDealArray ms_aDeals;
static PlayerDealsArray ms_aPlayerDeals;
static const PlayerDeals ms_kEmptyDeals;
PlayerWorkingDealsArray ms_aWorkingDeals;
static ItemCreatorArray ms_aItemCreators;
static ItemCreatorMap ms_kItemCreatorMap;
PendingDealList ms_kPendingDeals;
static uint ms_uiItemCreatorCount = 0;
static uint ms_uiNextEnactedDealID = 1000;

namespace _INTERNAL {

// Linux XP2 RVA 0x2c73a50
void RemoveDealFromPlayers(Instance* deal) {
    for (auto playerDeals = ms_aPlayerDeals.begin(); playerDeals != ms_aPlayerDeals.end(); ++playerDeals) {
        auto dealIterator = playerDeals->m_aDeals.begin();
        while (dealIterator != playerDeals->m_aDeals.end()) {
            if (*dealIterator == deal) {
                playerDeals->m_aDeals.erase(dealIterator);
                break;
            }
            ++dealIterator;
        }
    }
}

// Linux XP2 RVA 0x2c73af0
MasterDealArray::iterator RemoveDeal(MasterDealArray::iterator itr) {
    RemoveDealFromPlayers(itr->get());
    return ms_aDeals.erase(itr);
}

// Linux XP2 RVA 0x2c73b10
MasterDealArray::iterator RemoveDeal(Instance* deal) {
    auto itr = ms_aDeals.begin();
    while (itr != ms_aDeals.end()) {
        if (itr->get() == deal) return ms_aDeals.erase(itr);
        ++itr;
    }
    return ms_aDeals.end();
}

} // namespace _INTERNAL

// Linux XP2 RVA 0x2c75b90
static WorkingDealArray* EditPlayerWorkingDeals(PlayerTypes ePlayer) {
    if (static_cast<int>(ePlayer) < 0) return nullptr;
    for (PlayerWorkingDeals& kPlayerDeal : ms_aWorkingDeals) {
        if (kPlayerDeal.m_ePlayer == ePlayer) return &kPlayerDeal.m_aDeals;
    }
    {
        PlayerWorkingDeals kPlayerDeals;
        ms_aWorkingDeals.push_back(std::move(kPlayerDeals));
    }
    ms_aWorkingDeals.back().m_ePlayer = ePlayer;
    return &ms_aWorkingDeals.back().m_aDeals;
}

// Linux XP2 RVA 0x2c742b0
static WorkingDeal* EditPlayerWorkingDeals(PlayerTypes eThisPlayer, PlayerTypes eOtherPlayer) {
    WorkingDealArray* playerDeals = EditPlayerWorkingDeals(eThisPlayer);
    if (playerDeals) {
        for (WorkingDeal& kPlayerDeal : *playerDeals) {
            if (eOtherPlayer == kPlayerDeal.m_eOtherPlayer) return &kPlayerDeal;
        }
        {
            WorkingDeal kPlayerDeal;
            playerDeals->push_back(std::move(kPlayerDeal));
        }
        playerDeals->back().m_eOtherPlayer = eOtherPlayer;
        return &playerDeals->back();
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c73ed0
::Data::TypedVariantManager& Manager::GetParameterManager() { return ::Data::TypedVariantManager::GetDefault(); }

// Linux XP2 RVA 0x2c74700
Instance* Manager::SetWorkingDeal(Direction eDirection, PlayerTypes eThisPlayer, PlayerTypes eOtherPlayer, const Instance& kDeal) {
    auto* deal = GetWorkingDeal(eDirection, eThisPlayer, eOtherPlayer);
    if (deal) *deal = kDeal;
    return deal;
}

// Linux XP2 RVA 0x2c743e0
void Manager::CopyIncomingToOutgoingWorkingDeal(PlayerTypes eThisPlayer, PlayerTypes eOtherPlayer) {
    auto* outgoing = GetWorkingDeal(Direction::OUTGOING, eThisPlayer, eOtherPlayer);
    auto* incoming = GetWorkingDeal(Direction::INCOMING, eThisPlayer, eOtherPlayer);
    if (outgoing && incoming) *outgoing = *incoming;
}

// Linux XP2 RVA 0x2c74480
bool Manager::AreWorkingDealsEqual(PlayerTypes eThisPlayer, PlayerTypes eOtherPlayer) {
    auto* incoming = GetWorkingDeal(Direction::INCOMING, eThisPlayer, eOtherPlayer);
    auto* outgoing = GetWorkingDeal(Direction::OUTGOING, eThisPlayer, eOtherPlayer);
    if (incoming && outgoing) return incoming->IsEquivalent(*outgoing);
    return false;
}

// Linux XP2 RVA 0x2c73b80
void Manager::Initialize(GameCore::Game::Instance*) {
    Uninitialize();
    Context::Globals::GetLogging()->SetLogFileName(0x76893986u, L"DiplomacyDeals.log", 0, nullptr);
    Context::Globals::GetLogging()->SetTypeEnabled(0x76893986u, true);
    ms_aItemCreators.reserve(5);

    // XP2 stores the derived Create functions directly in its common factory table.
    // This relies on the XP2 ABI: each item has Instance as its sole base at offset zero.
#define REGISTER_DEAL_ITEM(ItemType, TypeHash) \
    do { \
        ms_aItemCreators.push_back(ItemCreator(reinterpret_cast<Item::CreateFunc*>(&Item::ItemType::Create), \
            &Item::ItemType::CreatePossible, &Item::ItemType::TranslateValueType)); \
        const uint index = ms_uiItemCreatorCount; \
        const uint uiTypeHash = TypeHash; \
        ms_kItemCreatorMap[uiTypeHash] = index; \
        ++ms_uiItemCreatorCount; \
    } while (false)

    REGISTER_DEAL_ITEM(Favor, static_cast<uint>(Item::Types::FAVOR));
    REGISTER_DEAL_ITEM(Gold, static_cast<uint>(Item::Types::GOLD));
    REGISTER_DEAL_ITEM(Resources, static_cast<uint>(Item::Types::RESOURCES));
    REGISTER_DEAL_ITEM(Cities, static_cast<uint>(Item::Types::CITIES));
    REGISTER_DEAL_ITEM(Agreements, static_cast<uint>(Item::Types::AGREEMENTS));
    REGISTER_DEAL_ITEM(Captive, static_cast<uint>(Item::Types::CAPTIVE));
    REGISTER_DEAL_ITEM(GreatWork, static_cast<uint>(Item::Types::GREATWORK));

#undef REGISTER_DEAL_ITEM

    GetParameterManager().RegisterKey("Value");
    GetParameterManager().RegisterKey("WarType");
}

// Linux XP2 RVA 0x2c73e50
void Manager::Uninitialize() {
    ms_uiNextEnactedDealID = 1000;
    ms_uiItemCreatorCount = 0;
    ms_aItemCreators.clear();
    ms_kItemCreatorMap.clear();
    ms_kPendingDeals.clear();
    ms_aPlayerDeals.clear();
    ms_aDeals.clear();
    ms_aWorkingDeals.clear();
    Context::Globals::GetLogging()->SetTypeEnabled(0x76893986u, false);
}

// Linux XP2 RVA 0x2c73ee0
uint Manager::GetItemValueType(Item::Types eType, uint uiSubType, uint eValueType) {
    auto itr = ms_kItemCreatorMap.find(static_cast<uint>(eType));
    if (itr != ms_kItemCreatorMap.end()) {
        const ItemCreator& creator = ms_aItemCreators[(*itr).second];
        eValueType = creator.m_pGetValueType(uiSubType, eValueType);
    }
    return eValueType;
}

// Linux XP2 RVA 0x2c73f70
const Instance* Manager::GetDealByID(uint dealId) {
    auto itr = ms_aDeals.begin();
    const auto end = ms_aDeals.end();
    for (; itr != end; ++itr) {
        if (*itr && (*itr)->GetID() == dealId) return itr->get();
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c73fd0
const Item::Instance* Manager::GetDealItemByID(uint dealId, uint dealItemId) {
    for (const DealRef& deal : ms_aDeals) {
        if (!deal || deal->GetID() != dealId) continue;
        for (const ItemRef& dealItem : deal->GetItems()) {
            if (dealItem && dealItem->GetID() == dealItemId) return dealItem.get();
        }
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c74090
const DealArray& Manager::GetPlayerDeals(PlayerTypes ePlayer) {
    for (const PlayerDeals& kPlayerDeal : ms_aPlayerDeals) {
        if (kPlayerDeal.m_ePlayer == ePlayer) return kPlayerDeal.m_aDeals;
    }
    return ms_kEmptyDeals.m_aDeals;
}

// Linux XP2 RVA 0x2c74150
DealArray* Manager::EditPlayerDeals(PlayerTypes ePlayer) {
    if (static_cast<int>(ePlayer) >= 0) {
        for (PlayerDeals& kPlayerDeal : ms_aPlayerDeals) {
            if (kPlayerDeal.m_ePlayer == ePlayer) return &kPlayerDeal.m_aDeals;
        }
        {
            PlayerDeals playerDeals;
            ms_aPlayerDeals.push_back(std::move(playerDeals));
        }
        ms_aPlayerDeals.back().m_ePlayer = ePlayer;
        return &ms_aPlayerDeals.back().m_aDeals;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c74210
Instance* Manager::GetWorkingDeal(Direction eDirection, PlayerTypes eThisPlayer, PlayerTypes eOtherPlayer) {
    if (!Player::Manager::GetInstance().IsValid(eThisPlayer) ||
        !Player::Manager::GetInstance().IsValid(eOtherPlayer)) return nullptr;
    WorkingDeal* workingDeal = EditPlayerWorkingDeals(eThisPlayer, eOtherPlayer);
    if (!workingDeal) return nullptr;
    DealRef& deal = workingDeal->m_pDeal[static_cast<unsigned>(eDirection)];
    if (!deal) deal = CreateDeal(eThisPlayer, eOtherPlayer);
    return deal.get();
}

// Linux XP2 RVA 0x2c74350
DealRef Manager::CreateDeal(PlayerTypes eFromPlayer, PlayerTypes eToPlayer) {
    DealRef deal(new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON_DIPLOMACY_DEALS("Deal_Manager.cpp"),
        0x1b2, 0x33, 0) Instance());
    deal->m_ePlayer1 = eFromPlayer;
    deal->m_ePlayer2 = eToPlayer;
    return deal;
}

// Linux XP2 RVA 0x2c74420
DealRef Manager::RemoveWorkingDeal(Direction eDirection, PlayerTypes eThisPlayer, PlayerTypes eOtherPlayer) {
    WorkingDeal* workingDeal = EditPlayerWorkingDeals(eThisPlayer, eOtherPlayer);
    if (!workingDeal) return DealRef();
    return std::move(workingDeal->m_pDeal[static_cast<unsigned>(eDirection)]);
}

// Linux XP2 RVA 0x2c744d0
void Manager::AddDeal(DealRef& kDeal) {
    Instance* pkDeal = kDeal.get();
    if (!pkDeal) return;
    kDeal.release();
    {
        DealRef deal(pkDeal);
        ms_aDeals.push_back(std::move(deal));
    }
    if (DealArray* deals = EditPlayerDeals(pkDeal->GetPlayer1())) deals->push_back(pkDeal);
    if (DealArray* deals = EditPlayerDeals(pkDeal->GetPlayer2())) deals->push_back(pkDeal);
}

// Linux XP2 RVA 0x2c745c0
ItemRef Manager::CreateDealItem(Item::Types eType) {
    auto itr = ms_kItemCreatorMap.find(static_cast<uint>(eType));
    if (itr != ms_kItemCreatorMap.end())
        return ItemRef(ms_aItemCreators[(*itr).second].m_pCreate());
    return ItemRef();
}

// Linux XP2 RVA 0x2c74640
void Manager::CreatePossibleDealItems(const Instance* pkForDeal, PlayerTypes eThisPlayer, PlayerTypes eOtherPlayer,
                                      Item::Types eType, uint uiSubType, ItemArray& kItems) {
    auto itr = ms_kItemCreatorMap.find(static_cast<uint>(eType));
    if (itr != ms_kItemCreatorMap.end()) {
        if (ms_aItemCreators[(*itr).second].m_pCreatePossible)
            ms_aItemCreators[(*itr).second].m_pCreatePossible(pkForDeal, eThisPlayer, eOtherPlayer, uiSubType, kItems);
    }
}

// Linux XP2 RVA 0x2c75270
void Manager::GetPossibleDealItems(const Instance* pkForDeal, PlayerTypes eThisPlayer, PlayerTypes eOtherPlayer,
                                   Item::Types eType, uint uiSubType, ItemArray& kItems) {
    if (eType == Item::Types::NONE) return;
    if (eType == Item::Types::ALL) {
        ItemCreatorMap::const_iterator itr = ms_kItemCreatorMap.begin();
        for (; itr != ms_kItemCreatorMap.end(); ++itr)
            CreatePossibleDealItems(pkForDeal, eThisPlayer, eOtherPlayer, static_cast<Item::Types>((*itr).first), uiSubType, kItems);
        return;
    }
    CreatePossibleDealItems(pkForDeal, eThisPlayer, eOtherPlayer, eType, uiSubType, kItems);
}

// Linux XP2 RVA 0x2c75370
void Manager::GetPossibleDealItems(const Instance* pkForDeal, PlayerTypes eThisPlayer, PlayerTypes eOtherPlayer,
                                   Item::Types eType, ItemArray& kItems) {
    if (eType == Item::Types::NONE) return;
    if (eType == Item::Types::ALL) {
        ItemCreatorMap::const_iterator itr = ms_kItemCreatorMap.begin();
        for (; itr != ms_kItemCreatorMap.end(); ++itr)
            CreatePossibleDealItems(pkForDeal, eThisPlayer, eOtherPlayer, static_cast<Item::Types>((*itr).first), 0, kItems);
        return;
    }
    CreatePossibleDealItems(pkForDeal, eThisPlayer, eOtherPlayer, eType, 0, kItems);
}

// Linux XP2 RVA 0x2c75470
void Manager::DoTurn(PlayerTypes ePlayer) {
    DealArray* deals = EditPlayerDeals(ePlayer);
    if (deals) {
        for (auto itr = deals->begin(); itr != deals->end(); ++itr) (*itr)->DoTurn(ePlayer);
    }
    RemoveExpiredDeals();
}

// Linux XP2 RVA 0x2c754d0
const Item::Instance* Manager::FindDealItemByType(PlayerTypes eFromPlayer, PlayerTypes eToPlayer,
                                                  Item::Types eType, uint uiSubType) {
    const DealArray& deals = GetPlayerDeals(eFromPlayer);
    for (auto itr = deals.begin(); itr != deals.end(); ++itr) {
        const Item::Instance* item = (*itr)->FindEnactedItemByType(eFromPlayer, eToPlayer, eType, uiSubType);
        if (item) return item;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2c74730
ValidationResult Manager::EnactWorkingDeal(PlayerTypes eThisPlayer, PlayerTypes eOtherPlayer, ResultsType* pkResults) {
    Instance* pkDeal = GetWorkingDeal(Direction::OUTGOING, eThisPlayer, eOtherPlayer);
    ValidationResult eResult = static_cast<ValidationResult>(0);
    if (pkDeal) {
        eResult = pkDeal->IsValid(pkResults);
        if (eResult != static_cast<ValidationResult>(1)) return eResult;

        {
            DealRef kDeal = RemoveWorkingDeal(Direction::OUTGOING, eThisPlayer, eOtherPlayer);
            kDeal->SetID(ms_uiNextEnactedDealID);
            ++ms_uiNextEnactedDealID;
            AddDeal(kDeal);
        }
        RemoveWorkingDeal(Direction::INCOMING, eOtherPlayer, eThisPlayer);
        UpdateDiploModifiers(pkDeal, eThisPlayer, eOtherPlayer);
        pkDeal->Enact();
        Context::Globals::EditPlayer(eThisPlayer).EditDiplomacy().RecheckVisibilityOn(eOtherPlayer);
        Context::Globals::EditPlayer(eOtherPlayer).EditDiplomacy().RecheckVisibilityOn(eThisPlayer);
        Reporting::Event::Send(0x1c9372d, static_cast<int>(eThisPlayer), static_cast<int>(eOtherPlayer));
        RemoveExpiredDeals();
        return eResult;
    }
    return eResult;
}

// Linux XP2 RVA 0x2c748c0
void Manager::UpdateDiploModifiers(Instance* pkDeal, PlayerTypes eFromPlayer, PlayerTypes eToPlayer) {
    Player::Instance& kFromPlayer = Context::Globals::GetPlayer(eFromPlayer);
    Player::Instance& kToPlayer = Context::Globals::GetPlayer(eToPlayer);
    if (pkDeal->FindItemByType(eFromPlayer, eToPlayer, Item::Types::AGREEMENTS, 0x209afa81u)) return;

    FixedPointT<8> xFromValue = kFromPlayer.GetDiplomaticAI().EvaluateDeal(*pkDeal, nullptr);
    FixedPointT<8> xToValue = kToPlayer.GetDiplomaticAI().EvaluateDeal(*pkDeal, nullptr);
    if (xFromValue.AsInt() > Context::Globals::GetParameters()->DIPLOMACY_SIGNIFICANTLY_LOPSIDED_DEAL()) {
        kToPlayer.EditDiplomacy().EditBlackboard().ChangeOneSidedTradeValueTo(eFromPlayer, xFromValue.AsInt());
    }
    if (xToValue.AsInt() > Context::Globals::GetParameters()->DIPLOMACY_SIGNIFICANTLY_LOPSIDED_DEAL()) {
        kFromPlayer.EditDiplomacy().EditBlackboard().ChangeOneSidedTradeValueTo(eToPlayer, xToValue.AsInt());
    }
}

// Linux XP2 RVA 0x2c749e0
void Manager::RemoveExpiredDeals() {
    auto itr = ms_aDeals.begin();
    while (itr != ms_aDeals.end()) {
        if (!itr->get()->IsExpired()) {
            ++itr;
            continue;
        }
        Reporting::Event::Send(0xe2f6f44f, static_cast<int>(itr->get()->GetPlayer1()),
                              static_cast<int>(itr->get()->GetPlayer2()), static_cast<int>(itr->get()->GetID()));
        itr = _INTERNAL::RemoveDeal(itr);
    }
}

// Linux XP2 RVA 0x2c74aa0
ValidationResult Manager::SendWorkingDeal(ProposalAction eAction, PlayerTypes eThisPlayer, PlayerTypes eOtherPlayer,
                                           ProposalAction eRespondingToAction, ResultsType* pkResults) {
    if (!Diplomacy::Manager::IsActionAllowed(static_cast<Diplomacy::Action::Types::Type>(0x84e9dc8au), {}))
        return ValidationResult::INVALID;

    Instance* pkDeal = GetWorkingDeal(Direction::OUTGOING, eThisPlayer, eOtherPlayer);
    if (!pkDeal) return ValidationResult::INVALID;
    const uint count = pkDeal->GetItemCount();
    (void)count;
    if (eAction != ProposalAction::CLOSED) {
        const ValidationResult eResult = pkDeal->IsValid(pkResults);
        if (eResult != ValidationResult::VALID) return eResult;
    }
    switch (eAction) {
    case ProposalAction::DEMANDED:
        pkDeal->SetIsDemand(true);
        pkDeal->SetIsGift(false);
        break;
    case ProposalAction::GIFTED:
        pkDeal->SetIsDemand(false);
        pkDeal->SetIsGift(true);
        eAction = ProposalAction::PROPOSED;
        break;
    case ProposalAction::PROPOSED:
    case ProposalAction::INSPECT: {
        const int iItemCountFromPlayer1 = pkDeal->GetItemCount(pkDeal->GetPlayer1(), pkDeal->GetPlayer2(), Item::Types::ALL, UINT32_MAX);
        const int iItemCountFromPlayer2 = pkDeal->GetItemCount(pkDeal->GetPlayer2(), pkDeal->GetPlayer1(), Item::Types::ALL, UINT32_MAX);
        if ((iItemCountFromPlayer1 > 0 && iItemCountFromPlayer2 == 0 && pkDeal->GetPlayer1() == eThisPlayer) ||
            (iItemCountFromPlayer1 == 0 && iItemCountFromPlayer2 > 0 && pkDeal->GetPlayer2() == eThisPlayer)) {
            pkDeal->SetIsDemand(false);
            pkDeal->SetIsGift(true);
        } else {
            pkDeal->SetIsDemand(false);
            pkDeal->SetIsGift(false);
        }
        break;
    }
    default:
        break;
    }

    bool bSendMessage = false;
    if (!Player::Manager::GetInstance().IsHuman(eOtherPlayer)) {
        if (!Player::Manager::GetInstance().IsHuman(eThisPlayer)) {
            ProcessDeal(eAction, eThisPlayer, eOtherPlayer, *pkDeal, false);
            return ValidationResult::VALID;
        }
        if (eAction >= ProposalAction::ADJUSTED && eAction <= ProposalAction::INSPECT) {
            ProcessDeal(eAction, eThisPlayer, eOtherPlayer, *pkDeal, true);
            return ValidationResult::VALID;
        }
        bSendMessage = eAction == ProposalAction::ACCEPTED || eAction == ProposalAction::REJECTED ||
                       eAction == ProposalAction::CLOSED || eAction == ProposalAction::REJECTED_PERMANENT;
    } else if (!Player::Manager::GetInstance().IsHuman(eThisPlayer)) {
        if (Player::Manager::GetInstance().GetLocalPlayer() == eOtherPlayer &&
            eRespondingToAction != ProposalAction::EQUALIZE && eRespondingToAction != ProposalAction::INSPECT)
            bSendMessage = eAction == ProposalAction::ACCEPTED || eAction == ProposalAction::REJECTED ||
                           eAction == ProposalAction::CLOSED || eAction == ProposalAction::REJECTED_PERMANENT;
    } else {
        if (Player::Manager::GetInstance().GetLocalPlayer() != eThisPlayer) return ValidationResult::VALID;
        bSendMessage = eAction == ProposalAction::ACCEPTED || eAction == ProposalAction::REJECTED ||
                       eAction == ProposalAction::CLOSED || eAction == ProposalAction::REJECTED_PERMANENT;
    }

    for (auto i = ms_kPendingDeals.begin(); i != ms_kPendingDeals.end(); ++i) {
        if (i->GetFromPlayer() == eThisPlayer) (void)i->GetToPlayer();
    }

    {
        PendingDeal kPendingDeal(eThisPlayer, eOtherPlayer);
        ms_kPendingDeals.push_back(kPendingDeal);
    }
    if (bSendMessage) {
        Messages::DiplomacyDeal kMessage;
        kMessage.Init(eAction, eThisPlayer, eOtherPlayer, *pkDeal);
        Messages::Manager::BroadcastMessage(kMessage);
    }

    Session::Instance* pkSession = Diplomacy::Manager::FindOpenSession(eThisPlayer, eOtherPlayer);
    if (pkSession) {
        const Statement::Instance* pkCurrentStatement = pkSession->GetResponseStatement(eThisPlayer);
        Statement::Instance* pkStatement = nullptr;
        if (pkCurrentStatement) {
            if (pkCurrentStatement->GetType() != Statement::Types::Type::MAKE_DEAL &&
                pkCurrentStatement->GetType() != Statement::Types::Type::MAKE_DEMAND)
                return ValidationResult::VALID;
            const auto* pkMakeDeal = static_cast<const Statement::MakeDeal*>(pkCurrentStatement);
            pkStatement = pkMakeDeal->MakeResponse(eAction, eRespondingToAction, *pkDeal);
        } else {
            if (eRespondingToAction == ProposalAction::DEMANDED || eAction == ProposalAction::DEMANDED)
                pkStatement = Statement::MakeDemand::Create(eThisPlayer, eOtherPlayer, *pkDeal, eAction, eRespondingToAction);
            else
                pkStatement = Statement::MakeDeal::Create(eThisPlayer, eOtherPlayer, *pkDeal, eAction, eRespondingToAction);
            if (pkStatement) static_cast<Statement::MakeDeal*>(pkStatement)->SetResponse(eAction, eRespondingToAction, *pkDeal);
        }
        if (!pkStatement) return ValidationResult::VALID;
        if (eRespondingToAction == ProposalAction::EQUALIZE || eRespondingToAction == ProposalAction::INSPECT) {
            pkStatement->SetSessionID(pkSession->GetID());
            Diplomacy::Manager::ProcessStatement(pkStatement);
        } else {
            Diplomacy::Manager::AddStatement(pkSession->GetID(), pkStatement);
        }
        return ValidationResult::VALID;
    }

    Statement::Instance* pkStatement;
    if (eRespondingToAction == ProposalAction::DEMANDED || eAction == ProposalAction::DEMANDED)
        pkStatement = Statement::MakeDemand::Create(eThisPlayer, eOtherPlayer, *pkDeal, eAction, eRespondingToAction);
    else
        pkStatement = Statement::MakeDeal::Create(eThisPlayer, eOtherPlayer, *pkDeal, eAction, eRespondingToAction);
    Diplomacy::Manager::RequestSession(pkStatement);
    return ValidationResult::VALID;
}

// Linux XP2 RVA 0x2c74fb0
ProposalAction Manager::ProcessDeal(ProposalAction eAction, PlayerTypes eFromPlayer, PlayerTypes eToPlayer,
                                    const Instance& kDeal, bool bIsEvaluation) {
    RemovePendingDeal(eFromPlayer, eToPlayer);
    if (eAction == ProposalAction::CLOSED) {
        RemoveNotifications(eFromPlayer, eToPlayer);
        return ProposalAction::CLOSED;
    }
    if (eAction == ProposalAction::ACCEPTED || eAction == ProposalAction::REJECTED ||
        eAction == ProposalAction::REJECTED_PERMANENT)
        RemoveNotifications(eFromPlayer, eToPlayer);

    SetWorkingDeal(Direction::OUTGOING, eFromPlayer, eToPlayer, kDeal);
    SetWorkingDeal(Direction::INCOMING, eToPlayer, eFromPlayer, kDeal);
    if (Player::Manager::GetInstance().IsAlive(eToPlayer)) {
        Player::Instance& player = Player::Manager::GetInstance().GetPlayer(eToPlayer);
        if (player.IsAI()) return player.GetDiplomaticAI().ProcessDeal(eAction, kDeal, bIsEvaluation);
        if (eAction == ProposalAction::ACCEPTED) EnactWorkingDeal(eFromPlayer, eToPlayer, nullptr);
    }
    return ProposalAction::CLOSED;
}

// Linux XP2 RVA 0x2c750a0
void Manager::RemoveNotifications(PlayerTypes eFromPlayer, PlayerTypes eToPlayer) {
    if (Player::Manager::GetInstance().IsAlive(eToPlayer)) {
        Player::Instance& player = Player::Manager::GetInstance().GetPlayer(eToPlayer);
        player.EditDiplomacy().RemovePendingNotificationsForAction(
            static_cast<::GameCore::AI::DiplomaticActions>(0x00eb1858u), eFromPlayer);
        player.EditDiplomacy().RemovePendingNotificationsForAction(
            static_cast<::GameCore::AI::DiplomaticActions>(0x03d12c08u), eFromPlayer);
    } else if (Player::Manager::GetInstance().IsAlive(eFromPlayer)) {
        Player::Instance& player = Player::Manager::GetInstance().GetPlayer(eFromPlayer);
        player.EditDiplomacy().RemovePendingNotificationsForAction(
            static_cast<::GameCore::AI::DiplomaticActions>(0x00eb1858u), eToPlayer);
        player.EditDiplomacy().RemovePendingNotificationsForAction(
            static_cast<::GameCore::AI::DiplomaticActions>(0x03d12c08u), eToPlayer);
    }
}

// Linux XP2 RVA 0x2c75160
void Manager::RemovePendingDeal(PlayerTypes eFromPlayer, PlayerTypes eToPlayer) {
    auto itr = ms_kPendingDeals.begin();
    while (itr != ms_kPendingDeals.end()) {
        if (itr->GetFromPlayer() == eFromPlayer && itr->GetToPlayer() == eToPlayer) {
            ms_kPendingDeals.erase(itr);
            return;
        }
        ++itr;
    }
}

// Linux XP2 RVA 0x2c751f0
void Manager::PrepareDealFromStatement(PlayerTypes eFromPlayer, PlayerTypes eToPlayer, const ParameterMap& kDealParameters) {
    Instance kDeal;
    kDeal.FromVariants(kDealParameters);
    RemovePendingDeal(eFromPlayer, eToPlayer);
    SetWorkingDeal(Direction::OUTGOING, eFromPlayer, eToPlayer, kDeal);
    SetWorkingDeal(Direction::INCOMING, eToPlayer, eFromPlayer, kDeal);
}

// Linux XP2 RVA 0x2c755b0
bool Manager::Read(Serialization::IStream& loadFrom) {
    ms_aDeals.clear();
    uint uiVersion;
    loadFrom >> uiVersion;
    if (uiVersion <= 2) {
        if (uiVersion == 2) loadFrom >> ms_uiNextEnactedDealID;
        uint uiSize;
        loadFrom >> uiSize;
        ms_aDeals.reserve(uiSize);
        while (uiSize--) {
            Instance* pkDeal = new (Platform::GetMemBlockType(),
                C6_SRC_XP2_COMMON_DIPLOMACY_DEALS("Deal_Manager.cpp"),
                0x3ad, 0x33, 0x2d) Instance();
            Serialization::operator>>(loadFrom, *pkDeal);
            DealRef kDeal(pkDeal);
            AddDeal(kDeal);
        }
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c75720
bool Manager::Write(Serialization::OStream& writeTo) {
    writeTo << CurrentVersion;
    writeTo << ms_uiNextEnactedDealID;
    uint uiSize = ms_aDeals.size();
    writeTo << uiSize;
    for (auto itr = ms_aDeals.begin(); itr != ms_aDeals.end(); ++itr)
        Serialization::operator<<(writeTo, *itr->get());
    return true;
}

// Linux XP2 RVA 0x2c757c0
bool Manager::HasPendingDeal(PlayerTypes eFromPlayer, PlayerTypes eToPlayer) {
    using Action = ::GameCore::AI::DiplomaticActions;
    for (auto i = ms_kPendingDeals.begin(); i != ms_kPendingDeals.end(); ++i) {
        if (i->GetFromPlayer() == eFromPlayer) {
            if (eToPlayer == static_cast<PlayerTypes>(-1) || i->GetToPlayer() == eToPlayer) return true;
        }
    }

    if (Player::Manager::GetInstance().IsAlive(eFromPlayer)) {
        Player::Instance& kPlayer = Player::Manager::GetInstance().GetPlayer(eFromPlayer);
        if (kPlayer.GetDiplomacy().HasPendingNotificationForAction(Action::DIPLOACTION_PROPOSE_TRADE, eToPlayer)) return true;
        if (kPlayer.GetDiplomacy().HasPendingNotificationForAction(Action::DIPLOACTION_DEMAND_TRIBUTE, eToPlayer)) return true;
    } else if (Player::Manager::GetInstance().IsAlive(eToPlayer)) {
        Player::Instance& kPlayer = Player::Manager::GetInstance().GetPlayer(eToPlayer);
        if (kPlayer.GetDiplomacy().HasPendingNotificationForAction(Action::DIPLOACTION_PROPOSE_TRADE, eFromPlayer)) return true;
        if (kPlayer.GetDiplomacy().HasPendingNotificationForAction(Action::DIPLOACTION_DEMAND_TRIBUTE, eFromPlayer)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c75900
void Manager::OnNotificationAdded(Reporting::Notification::DiplomacySession* pkNotification) {
    if (!pkNotification) return;
    std::unique_ptr<Statement::Instance> pkStatement = pkNotification->CreateStatement();
    if (!pkStatement) return;
    if (pkStatement->GetActionType() == Action::Types::Type::MAKE_DEAL) {
        RemovePendingDeal(pkStatement->GetFromPlayer(), pkStatement->GetToPlayer());
        if (Player::Manager::GetInstance().IsValid(pkStatement->GetFromPlayer())) {
            Player::Instance& player = Player::Manager::GetInstance().EditPlayer(pkStatement->GetFromPlayer());
            player.EditDiplomacy().RemoveOlderPendingNotificationsForAction(
                static_cast<::GameCore::AI::DiplomaticActions>(0x00eb1858u), pkStatement->GetToPlayer(),
                pkNotification->GetID());
            player.EditDiplomacy().RemoveOlderPendingNotificationsForAction(
                static_cast<::GameCore::AI::DiplomaticActions>(0x03d12c08u), pkStatement->GetToPlayer(),
                pkNotification->GetID());
        }
    }
}

// Linux XP2 RVA 0x2c75b60
Manager::ILogFile* Manager::GetLogFile() {
    auto* pkLogFile = Context::Globals::GetLogging()->GetLogFile(0x76893986u);
    if (!pkLogFile || !pkLogFile->IsEnabled()) pkLogFile = nullptr;
    return pkLogFile;
}

// Linux XP2 RVA 0x2c740f0
bool Manager::PlayersHaveDeal(PlayerTypes ePlayer, PlayerTypes otherPlayer) {
    const DealArray& deals = GetPlayerDeals(ePlayer);
    for (const Instance* kPlayerDeal : deals) {
        if (kPlayerDeal->GetOtherPlayer(ePlayer) == otherPlayer) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c74460
void Manager::ClearWorkingDeal(Direction eDirection, PlayerTypes eThisPlayer, PlayerTypes eOtherPlayer) { if (auto* deal = GetWorkingDeal(eDirection, eThisPlayer, eOtherPlayer)) deal->ClearItems(); }

// Linux XP2 RVA 0x2c745b0
void Manager::RemoveDeal(Instance* pkDeal) {
    _INTERNAL::RemoveDeal(pkDeal);
}

// Linux XP2 RVA 0x2c75550
ProposalAction Manager::CreateDiplomacySession(ProposalAction eAction, const Instance& kDeal,
                                               PlayerTypes eFromPlayer, PlayerTypes eToPlayer) {
    Statement::MakeDeal* pkStatement = Statement::MakeDeal::Create(eFromPlayer, eToPlayer, kDeal, eAction, ProposalAction::NONE);
    if (!Diplomacy::Manager::RequestSession(pkStatement))
        Reporting::Event::Send(0x34ef1bb7, static_cast<int>(eFromPlayer),
                              static_cast<int>(eToPlayer), static_cast<int>(eAction));
    return ProposalAction::PENDING;
}

// Linux XP2 RVA 0x2c75a60
void Test() {
    const auto localPlayer = Game::GetInstance().GetLocalPlayer();
    const auto otherPlayer = static_cast<PlayerTypes>(1);
    auto* deal = Manager::GetWorkingDeal(Direction::OUTGOING, localPlayer, otherPlayer);
    if (!deal) return;

    deal->ClearItems();
    auto* item = deal->AddItem(Item::Types::GOLD);
    if (item) item->SetAmount(100);
    Manager::SendWorkingDeal(ProposalAction::PROPOSED, localPlayer, otherPlayer,
                             ProposalAction::NONE, nullptr);
}

} // namespace GameCore::Diplomacy::Deal
