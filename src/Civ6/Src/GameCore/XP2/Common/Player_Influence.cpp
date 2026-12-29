#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/TreasuryAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditDiplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/CultureAccess.inl"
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
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"

namespace Serialization {

static const int CurrentVersion = 22;

// Linux XP2 RVA 0x2b1ed50
OStream& operator<<(OStream& stream, const GameCore::Player::Influence& value) {
    stream << CurrentVersion;

    const GameCore::PlayerTypes player = value.m_pPlayer != nullptr
        ? value.GetPlayer().GetID() : static_cast<GameCore::PlayerTypes>(-1);
    EnumToStream<GameCore::PlayerTypes>(stream, player);

    stream << value.m_xPointsEarned;
    stream << value.m_xBasePointsPerTurn;
    stream << value.m_bNotEarningPoints;
    stream << value.m_iPointsThreshold;
    stream << value.m_iTokensPerThreshold;
    stream << value.m_iTokensToGive;
    stream << value.m_iDuplicateFirstTokens;
    stream << value.m_iTokensOnFirstToMeet;
    stream << value.m_iTokensOnTradeRouteStarted;
    stream << value.m_aiTokensReceived;
    stream << value.m_aiVirtualTokensReceived;
    stream << value.m_disallowTokensFrom;
    WriteIndexHashArray(stream, value.m_axYieldPerGivenToken.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    stream << value.m_eSuzerain;
    stream << value.m_iSuzerainChangedCount;
    stream << value.m_iSuzerainUniqueBonusDisabledCount;
    stream << value.m_iLevyTurnCounter;
    WriteIndexHashArray(stream, value.m_axYieldModifierPerTributary.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axYieldPerTributary.get().begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    stream << value.m_aiOpenBordersCount;
    stream << value.m_aiLevyDiscountPercent;
    stream << value.m_aiCopyLuxuriesCount;
    stream << value.m_aiCopyStrategicsCount;
    stream << value.m_iDuplicateTokensWhenRivalGovernment;
    stream << value.m_iDuplicateTokensWhenTradeRouteTo;
    stream << value.m_iDuplicateTokensWhenSameReligion;
    stream << value.m_iSuzerainVisibilityCounter;
    stream << value.m_iLevyDiscountPercent;
    stream << value.m_aiTokensReceivedModifier;
    stream << value.m_aiMaxTokensReceived;
    return stream;
}

// Linux XP2 RVA 0x2b1eff0
IStream& operator>>(IStream& stream, GameCore::Player::Influence& value) {
    int iVersion;
    stream >> iVersion;

    GameCore::PlayerTypes ePlayer = static_cast<GameCore::PlayerTypes>(-1);
    EnumFromStream<GameCore::PlayerTypes>(stream, ePlayer);
    value.Initialize(&GameCore::Context::Globals::GetPlayer(ePlayer));

    if (iVersion >= 3) {
        stream >> value.m_xPointsEarned;
        stream >> value.m_xBasePointsPerTurn;
    } else {
        int i;
        stream >> i;
        value.m_xPointsEarned = FixedPointT<8>(i);
        stream >> i;
        value.m_xBasePointsPerTurn = FixedPointT<8>(i);
    }

    ReadVersioned(stream, value.m_bNotEarningPoints, iVersion, 15, false);
    stream >> value.m_iPointsThreshold;
    stream >> value.m_iTokensPerThreshold;
    stream >> value.m_iTokensToGive;
    stream >> value.m_iDuplicateFirstTokens;
    ReadVersioned(stream, value.m_iTokensOnFirstToMeet, iVersion, 20, 0);
    ReadVersioned(stream, value.m_iTokensOnTradeRouteStarted, iVersion, 21, 0);
    stream >> value.m_aiTokensReceived;
    if (iVersion >= 16) stream >> value.m_aiVirtualTokensReceived;
    stream >> value.m_disallowTokensFrom;
    ReadIndexHashArray(stream, value.m_axYieldPerGivenToken.edit().begin(),
                       GameCore::Definitions::GetYieldDefinitions());
    ReadVersioned(stream, value.m_eSuzerain.edit(), iVersion, 2,
                  static_cast<GameCore::PlayerTypes>(-1));
    ReadVersioned(stream, value.m_iSuzerainChangedCount.edit(), iVersion, 12, 0);
    ReadVersioned(stream, value.m_iSuzerainUniqueBonusDisabledCount.edit(), iVersion, 17, 0);
    ReadVersioned(stream, value.m_iLevyTurnCounter.edit(), iVersion, 2, -1);
    ReadIndexHashArrayVersioned(stream, value.m_axYieldModifierPerTributary.edit().begin(),
                                GameCore::Definitions::GetYieldDefinitions(), iVersion, 4, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axYieldPerTributary.edit().begin(),
                                GameCore::Definitions::GetYieldDefinitions(), iVersion, 5, 0);
    if (iVersion >= 6) stream >> value.m_aiOpenBordersCount;
    ReadVersioned(stream, value.m_aiLevyDiscountPercent.edit(), iVersion, 18,
                  value.m_aiLevyDiscountPercent.get());
    ReadVersioned(stream, value.m_aiCopyLuxuriesCount.edit(), iVersion, 13,
                  value.m_aiCopyLuxuriesCount.get());
    ReadVersioned(stream, value.m_aiCopyStrategicsCount.edit(), iVersion, 19,
                  value.m_aiCopyStrategicsCount.get());
    ReadVersioned(stream, value.m_iDuplicateTokensWhenRivalGovernment.edit(), iVersion, 7, 0);
    ReadVersioned(stream, value.m_iDuplicateTokensWhenTradeRouteTo.edit(), iVersion, 22, 0);
    ReadVersioned(stream, value.m_iDuplicateTokensWhenSameReligion.edit(), iVersion, 10, 0);
    const int iVisCount = value.HasSuzerain();
    ReadVersioned(stream, value.m_iSuzerainVisibilityCounter.edit(), iVersion, 8, iVisCount);
    ReadVersioned(stream, value.m_iLevyDiscountPercent, iVersion, 9, 0);
    if (iVersion > 10) stream >> value.m_aiTokensReceivedModifier;
    auto* maxTokensReceived = &value.m_aiMaxTokensReceived;
    if (iVersion >= 14) {
        stream >> *maxTokensReceived;
    } else {
        *maxTokensReceived = value.m_aiTokensReceived.get();
    }
    return stream;
}

} // namespace Serialization

#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"

#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Bonuses.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era_XP1.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Consumption.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "Civ6/Src/GameCore/Shared/Utilities.parts/CachedValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/CultureTourism.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsList.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/GrowthCity.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstanceID.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceYieldAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Population.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceLiberator.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceFounded.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceCulturalIdentity.inl"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionCombatBonus.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.inl"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Consumption.parts/Resource_Consumption.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Consumption.parts/ResourcePower.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelationship.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TradeParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/WaterDamageParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GrievanceParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GarrisonParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BuyPlotRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/EconomicParameters.inl"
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
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionCondemnFavor.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/VisibilityUpdates.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorOr.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.parts/Congress.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourcesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/TreasuryUnitMaintenance.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/EnvironmentalResistance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/ConductRaid.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/WallAttack.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/WMDBlastResistance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/DamageReduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/ForceRetreat.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageOperationEnd.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageEscape.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageEscaping.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/Espionage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageOperation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.inl"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceID.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceType.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceComponentID.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceCoordinates.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/FormationAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/GreatPersonAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/BarbarianTribeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/BuildCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/IgnoreRivers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionInitiation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/PlunderFaith.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionHealCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashMap.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.parts/Placement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionInCity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.parts/CivilizationLevel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era_XP1.parts/Era_XP1.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.parts/Government.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Consumption.parts/Resource_Consumption.auto.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelations.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/BeliefYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/BuildingFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.parts/Congress.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/CultureBombTrigger.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GreatWorkObjectTourismModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/ReligionBuildingYieldModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismIntoFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Reconstruction/auto/GameCore/Reporting/Notification/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.parts/Vertex.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/AttackRangeModifiers.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthReligionModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/MovementModifiers.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Node.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Operation.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/PreOperationState.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"

namespace GameCore { extern YieldTypes YIELD_GOLD; }

namespace GameCore::Player {

// Linux XP2 RVA 0x2b1f5f0
Influence::Influence()
    : m_syncArchive(*this, "PlayerInfluence", AutoVariable::GetSyncManager()),
      m_isInitialized("m_isInitialized", m_syncArchive, false, false),
      m_xPointsEarned("m_xPointsEarned", m_syncArchive),
      m_xBasePointsPerTurn("m_xBasePointsPerTurn", m_syncArchive),
      m_bNotEarningPoints("m_bNotEarningPoints", m_syncArchive, false, false),
      m_iPointsThreshold("m_iPointsThreshold", m_syncArchive),
      m_iTokensPerThreshold("m_iTokensPerThreshold", m_syncArchive),
      m_iTokensToGive("m_iTokensToGive", m_syncArchive),
      m_iDuplicateFirstTokens("m_iDuplicateFirstTokens", m_syncArchive),
      m_iTokensOnFirstToMeet("m_iTokensOnFirstToMeet", m_syncArchive),
      m_iTokensOnTradeRouteStarted("m_iTokensOnTradeRouteStarted", m_syncArchive),
      m_iDuplicateTokensWhenRivalGovernment("m_iDuplicateTokensWhenRivalGovernment", m_syncArchive),
      m_iDuplicateTokensWhenTradeRouteTo("m_iDuplicateTokensWhenTradeRouteTo", m_syncArchive),
      m_iDuplicateTokensWhenSameReligion("m_iDuplicateTokensWhenSameReligion", m_syncArchive),
      m_aiTokensReceived("m_aiTokensReceived", m_syncArchive),
      m_aiVirtualTokensReceived("m_aiVirtualTokensReceived", m_syncArchive),
      m_aiTokensReceivedModifier("m_aiTokensReceivedModifier", m_syncArchive),
      m_aiMaxTokensReceived("m_aiMaxTokensReceived", m_syncArchive),
      m_aiOpenBordersCount("m_aiOpenBordersCount", m_syncArchive),
      m_aiLevyDiscountPercent("m_aiLevyDiscountPercent", m_syncArchive),
      m_aiCopyLuxuriesCount("m_aiCopyLuxuriesCount", m_syncArchive),
      m_aiCopyStrategicsCount("m_aiCopyStrategicsCount", m_syncArchive),
      m_disallowTokensFrom("m_disallowTokensFrom", m_syncArchive),
      m_axYieldPerGivenToken("m_axYieldPerGivenToken", m_syncArchive),
      m_axYieldPerTributary("m_axYieldPerTributary", m_syncArchive),
      m_axYieldModifierPerTributary("m_axYieldModifierPerTributary", m_syncArchive),
      m_eSuzerain("m_eSuzerain", m_syncArchive, PlayerTypes::NO_PLAYER, false),
      m_iSuzerainChangedCount("m_iSuzerainChangedCount", m_syncArchive, 0, false),
      m_iSuzerainUniqueBonusDisabledCount("m_iSuzerainUniqueBonusDisabledCount", m_syncArchive, 0, false),
      m_iLevyTurnCounter("m_iLevyTurnCounter", m_syncArchive, -1, false),
      m_iSuzerainVisibilityCounter("m_iSuzerainVisibilityCounter", m_syncArchive, 0, false),
      m_iLevyDiscountPercent("m_iLevyDiscountPercent", m_syncArchive, 0, false),
      m_pPlayer(nullptr),
      m_bGivingTokensConsidered(true) {}

// Linux XP2 RVA 0x2b1f540
void Influence::Initialize(GameCore::Player::Instance * pPlayer) {
    if (m_isInitialized.get()) return;
    {
        GameCore::ParentPtr<GameCore::Player::Instance> player(pPlayer);
        m_pPlayer = player;
    }
    m_syncArchive.SetID(GameCore::Player::ComponentID(
        GetPlayer().GetID(), 0, GameCore::Player::ComponentID::PLAYER_INFLUENCE).GetBits());
    InitializeLogging();
    Reset();
    m_isInitialized = true;
}

// Linux XP2 RVA 0x2b20220
void Influence::InitializeLogging() const {
    ::String::Basic sLogHeader("Turn, Event, Origin Civ, Destination Civ, Total Tokens Given");
    Context::Globals::GetLogging()->SetLogFileName(
        GAME_INFLUENCE_LOGGING, L"Game_Influence.csv", 0, sLogHeader.c_str());
    Context::Globals::GetLogging()->SetTypeEnabled(GAME_INFLUENCE_LOGGING, true);
}

// Linux XP2 RVA 0x2b202b0
void Influence::Reset() {
    m_xPointsEarned = FixedPoint(0);
    m_xBasePointsPerTurn = FixedPoint(0);
    m_bNotEarningPoints = false;
    m_iPointsThreshold = 0;
    m_iTokensPerThreshold = 0;
    m_iTokensToGive = 0;
    m_iDuplicateFirstTokens = 0;
    m_iTokensOnFirstToMeet = 0;
    m_iTokensOnTradeRouteStarted = 0;
    m_iDuplicateTokensWhenRivalGovernment = 0;
    m_iDuplicateTokensWhenTradeRouteTo = 0;
    m_iDuplicateTokensWhenSameReligion = 0;

    m_aiTokensReceived.edit().clear();
    m_aiTokensReceived.edit().resize(64, 0);
    m_aiVirtualTokensReceived.edit().clear();
    m_aiVirtualTokensReceived.edit().resize(64, 0);
    m_aiMaxTokensReceived.edit().clear();
    m_aiMaxTokensReceived.edit().resize(64, 0);
    m_aiTokensReceivedModifier.edit().clear();
    m_aiTokensReceivedModifier.edit().resize(64, 0);
    m_aiOpenBordersCount.edit().clear();
    m_aiOpenBordersCount.edit().resize(64, 0);
    m_aiLevyDiscountPercent.edit().clear();
    m_aiCopyLuxuriesCount.edit().clear();
    m_aiCopyLuxuriesCount.edit().resize(64, 0);
    auto&& r_ = m_aiCopyStrategicsCount.edit();
    r_.clear();
    r_.resize(64, 0);
    m_disallowTokensFrom.edit().clear();
    m_disallowTokensFrom.edit().resize(64, false);

    m_axYieldPerGivenToken.edit().clear();
    m_axYieldPerTributary.edit().clear();
    m_axYieldModifierPerTributary.edit().clear();
    const unsigned yieldCount = Definitions::GetYieldDefinitions().GetCount();
    m_axYieldPerGivenToken.edit().resize(yieldCount, FixedPoint(0));
    m_axYieldPerTributary.edit().resize(yieldCount, FixedPoint(0));
    m_axYieldModifierPerTributary.edit().resize(yieldCount, FixedPoint(0));

    m_eSuzerain = PlayerTypes::NO_PLAYER;
    m_iSuzerainChangedCount = 0;
    m_iSuzerainUniqueBonusDisabledCount = 0;
    m_iLevyTurnCounter = -1;
    m_iSuzerainVisibilityCounter = 0;
    m_iLevyDiscountPercent = 0;
}

// Linux XP2 RVA 0x2b206f0
void Influence::Uninitialize() {
    if (!m_isInitialized.get()) return;
    m_aiTokensReceived.edit().clear();
    m_aiVirtualTokensReceived.edit().clear();
    m_aiTokensReceivedModifier.edit().clear();
    m_aiMaxTokensReceived.edit().clear();
    m_disallowTokensFrom.edit().clear();
    m_syncArchive.SetID(static_cast<std::uint64_t>(0xffffffffu));
    m_isInitialized = false;
}

// Linux XP2 RVA 0x2b21830
void Influence::SetDuplicateFirstTokens(int value) {
    if (CanGiveInfluence()) {
        if (0 > value) value = 0;
        m_iDuplicateFirstTokens = value;
    }
}

// Linux XP2 RVA 0x2b21870
void Influence::SetTokensOnFirstToMeet(int value) {
    if (CanGiveInfluence()) {
        if (0 > value) value = 0;
        m_iTokensOnFirstToMeet = value;
    }
}

// Linux XP2 RVA 0x2b218f0
void Influence::SetDuplicateTokensWhenRivalGovernment(int value) {
    if (CanGiveInfluence()) {
        if (0 > value) value = 0;
        m_iDuplicateTokensWhenRivalGovernment = value;
    }
}

// Linux XP2 RVA 0x2b21930
void Influence::SetDuplicateTokensWhenTradeRouteTo(int value) {
    if (CanGiveInfluence()) {
        if (0 > value) value = 0;
        m_iDuplicateTokensWhenTradeRouteTo = value;
    }
}

// Linux XP2 RVA 0x2b21970
void Influence::SetDuplicateTokensWhenSameReligion(int value) {
    if (CanGiveInfluence()) {
        if (0 > value) value = 0;
        m_iDuplicateTokensWhenSameReligion = value;
    }
}

// Linux XP2 RVA 0x2b22680
bool Influence::IsGivingTokensConsidered() const {
    return m_bGivingTokensConsidered;
}

// Linux XP2 RVA 0x2b24290
void Influence::AddLevyDiscountPercent(int iNewValue) {
    m_aiLevyDiscountPercent.edit().push_back(iNewValue);
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2b20950
GameCore::PlayerTypes GameCore::Player::Influence::GetSuzerain() const { return m_eSuzerain.get(); }

// Linux XP2 RVA 0x2b22e70
int GameCore::Player::Influence::GetLevyTurnCounter() const { return m_iLevyTurnCounter.get(); }

namespace GameCore::Player {

// Linux XP2 RVA 0x2b22e80
int Influence::GetLevyTurnLimit() const {
    const int duration = Context::Globals::GetParameters()->LEVY_MILITARY_TURN_DURATION();
    return Rules::Economic::Get().AdjustForGameSpeed(duration);
}

// Linux XP2 RVA 0x2b22de0
bool Influence::IsSuzerainUniqueBonusDisabled() const {
    return m_iSuzerainUniqueBonusDisabledCount.get() > 0;
}

// Linux XP2 RVA 0x2b22df0
void Influence::ChangeSuzerainUniqueBonusDisabledCount(int iChange) {
    if (!iChange) return;
    m_iSuzerainUniqueBonusDisabledCount += iChange;
    if (auto* game = Context::Globals::EditGame())
        game->GetSignals().OnPlayerSuzerainUniqueBonusDisableChanged.Dispatch(
            m_pPlayer.edit(), IsSuzerainUniqueBonusDisabled());
}

// Linux XP2 RVA 0x2b231a0
int Influence::GetCopyStrategicsCount(PlayerTypes toPlayer) const {
    if (toPlayer != PlayerTypes::NO_PLAYER) return m_aiCopyStrategicsCount.get()[unsigned(toPlayer)];
    return 0;
}

// Linux XP2 RVA 0x2b230a0
void Influence::IncrementCopyStrategicsCount(PlayerTypes toPlayer) {
    const bool hasPlayer = m_pPlayer != nullptr;
    const unsigned index = unsigned(toPlayer);
    if (hasPlayer && index <= 63 && toPlayer != GetPlayer().GetID()) {
        auto& count = m_aiCopyStrategicsCount.edit()[index];
        count = int(unsigned(count) + 1u);
    }
}

// Linux XP2 RVA 0x2b23120
void Influence::DecrementCopyStrategicsCount(PlayerTypes toPlayer) {
    const bool hasPlayer = m_pPlayer != nullptr;
    const unsigned index = unsigned(toPlayer);
    if (hasPlayer && index <= 63 && toPlayer != GetPlayer().GetID()) {
        auto& count = m_aiCopyStrategicsCount.edit()[index];
        count = int(unsigned(count) - 1u);
    }
}

// Linux XP2 RVA 0x2b242b0
void Influence::RemoveLevyDiscountPercent(int iRemoveValue) {
    auto& values = m_aiLevyDiscountPercent.edit();
    for (auto it = values.begin(); it != values.end(); ++it) {
        if (iRemoveValue == *it) {
            values.erase(it);
            return;
        }
    }
}

// Linux XP2 RVA 0x2b20960
bool Influence::CanGiveInfluence() const {
    if (!(m_pPlayer != nullptr)) return false;
    if (!GetPlayer().IsAlive()) return false;
    const auto* level = Definitions::GetCivilizationLevelDefinitions().Find(unsigned(GetPlayer().GetLevel()));
    if (level) return level->IsCanGiveInfluence();
    return false;
}

// Linux XP2 RVA 0x2b21ec0
bool Influence::CanReceiveInfluence() const {
    if (!(m_pPlayer != nullptr)) return false;
    if (!GetPlayer().IsAlive()) return false;
    const auto* level = Definitions::GetCivilizationLevelDefinitions().Find(unsigned(GetPlayer().GetLevel()));
    if (level) return level->IsCanReceiveInfluence();
    return false;
}

// Linux XP2 RVA 0x2b210a0
bool Influence::CanReceiveInfluenceFrom(PlayerTypes fromPlayer) const {
    const bool hasPlayer = m_pPlayer != nullptr;
    if (!hasPlayer || unsigned(fromPlayer) > 63) return false;
    if (GetPlayer().IsAlive() && CanReceiveInfluence()) return !m_disallowTokensFrom.get()[unsigned(fromPlayer)];
    return false;
}

// Linux XP2 RVA 0x2b22690
void Influence::BlockInfluenceFrom(PlayerTypes fromPlayer) {
    if (m_pPlayer != nullptr) {
        if (unsigned(fromPlayer) <= 63) {
            SetTokensReceived(fromPlayer, 0);
            m_disallowTokensFrom.edit()[unsigned(fromPlayer)] = true;
        }
    }
}

// Linux XP2 RVA 0x2b22a20
void Influence::UnblockInfluenceFrom(PlayerTypes fromPlayer) {
    if (m_pPlayer != nullptr) {
        if (unsigned(fromPlayer) <= 63) m_disallowTokensFrom.edit()[unsigned(fromPlayer)] = false;
    }
}

// Linux XP2 RVA 0x2b20f90
bool Influence::CanGiveTokensToAnyPlayer() const {
    if (!CanGiveInfluence()) return false;
    for (auto id : Manager::GetInstance().GetAliveIDs())
        if (CanGiveTokensToPlayer(id)) return true;
    return false;
}

// Linux XP2 RVA 0x2b21000
bool Influence::CanGiveTokensToPlayer(PlayerTypes toPlayer) const {
    if (GetPlayer().IsAlive() && Manager::GetInstance().IsAlive(toPlayer)) {
        if (CanGiveInfluence()) {
            if (Context::Globals::GetPlayer(toPlayer).GetInfluence().CanReceiveInfluenceFrom(GetPlayer().GetID())) {
                if (GetPlayer().GetDiplomacy().HasMet(toPlayer)) return true;
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2b21140
bool Influence::GiveTokenToPlayer(PlayerTypes toPlayer) {
    if (GetTokensToGive() <= 0) return false;
    if (!GiveFreeTokenToPlayer(toPlayer)) return false;
    ChangeTokensToGive(-1);
    return true;
}

// Linux XP2 RVA 0x2b21660
int Influence::CountTributaries() const {
    int count = 0;
    for (const auto* player : Context::Globals::GetPlayerManager().GetAlive())
        if (player && player->GetInfluence().GetSuzerain() == GetPlayer().GetID()) ++count;
    return count;
}

// Linux XP2 RVA 0x2b215d0
int Influence::CountTokensGivenToAnyPlayer() const {
    int count = 0;
    for (const auto* player : Context::Globals::GetPlayerManager().GetAlive())
        if (player) count += player->GetInfluence().GetTokensReceived(GetPlayer().GetID());
    return count;
}

// Linux XP2 RVA 0x2b21450
int Influence::GetTokensReceived(PlayerTypes fromPlayer) const {
    if (unsigned(fromPlayer) <= 63) return m_aiTokensReceived.get()[unsigned(fromPlayer)] + GetVirtualTokensReceived(fromPlayer);
    return 0;
}

// Linux XP2 RVA 0x2b21490
int Influence::GetVirtualTokensReceived(PlayerTypes fromPlayer) const {
    const unsigned index = unsigned(fromPlayer);
    if (index <= 63) {
        const int tokens = m_aiVirtualTokensReceived.get()[index];
        const int modifier = m_aiTokensReceivedModifier.get()[index];
        int bonus = 0;
        if (modifier > 0) {
            const unsigned total = unsigned(tokens) + unsigned(m_aiTokensReceived.get()[index]);
            bonus = int(total * unsigned(modifier)) / 100;
        }
        return int(unsigned(tokens) + unsigned(bonus));
    }
    return 0;
}

// Linux XP2 RVA 0x2b24e60
int Influence::GetMaxTokensReceived(PlayerTypes fromPlayer) const {
    const unsigned index = unsigned(fromPlayer);
    if (index >= 64) return 0;
    const int tokens = m_aiMaxTokensReceived.get()[index];
    const int modifier = m_aiTokensReceivedModifier.get()[index];
    return modifier > 0 ? tokens + int(unsigned(tokens) * unsigned(modifier)) / 100 : tokens;
}

// Linux XP2 RVA 0x2b21510
void Influence::ChangeTokensReceived(PlayerTypes fromPlayer, int iDelta) {
    if (fromPlayer != PlayerTypes::NO_PLAYER)
        SetTokensReceived(fromPlayer, m_aiTokensReceived.get()[unsigned(fromPlayer)] + iDelta);
}

// Linux XP2 RVA 0x2b22aa0
void Influence::ChangeVirtualTokensReceived(PlayerTypes fromPlayer, int iDelta) {
    if (fromPlayer != PlayerTypes::NO_PLAYER)
        SetVirtualTokensReceived(fromPlayer, m_aiVirtualTokensReceived.get()[unsigned(fromPlayer)] + iDelta);
}

// Linux XP2 RVA 0x2b22ce0
int Influence::GetTotalTokensReceived() const {
    int total = 0;
    for (auto id : Context::Globals::GetPlayerManager().GetAliveIDs()) total += GetTokensReceived(id);
    return total;
}

// Linux XP2 RVA 0x2b22d50
int Influence::GetEnemyNonVirtualTokensReceived(PlayerTypes ePlayer) const {
    int total = 0;
    for (auto id : Context::Globals::GetPlayerManager().GetAliveIDs())
        if (id != ePlayer) total += GetTokensReceived(id) - GetVirtualTokensReceived(id);
    return total;
}

// Linux XP2 RVA 0x2b22c70
int Influence::GetMostTokensReceived() const {
    int best = 0;
    for (auto id : Context::Globals::GetPlayerManager().GetAliveIDs()) {
        const int count = GetTokensReceived(id);
        if (best < count) best = count;
    }
    return best;
}

// Linux XP2 RVA 0x2b21a40
FixedPoint Influence::GetYieldPerGivenToken(YieldTypes yield) const {
    return unsigned(yield) < m_axYieldPerGivenToken.get().size() ? m_axYieldPerGivenToken.get()[unsigned(yield)] : FixedPoint(0);
}

// Linux XP2 RVA 0x2b21a90
void Influence::SetYieldPerGivenToken(YieldTypes yield, FixedPoint value) {
    if (unsigned(yield) < m_axYieldPerGivenToken.get().size())
        m_axYieldPerGivenToken.edit()[unsigned(yield)] = value;
}

// Linux XP2 RVA 0x2b219b0
FixedPoint Influence::GetYieldFromGivenTokens(YieldTypes yield) const {
    FixedPoint result(0);
    const auto rate = GetYieldPerGivenToken(yield);
    if (FixedPoint(0) < rate) {
        const int count = CountTokensGivenToAnyPlayer();
        if (count > 0) result += rate * FixedPoint(count);
    }
    return result;
}

// Linux XP2 RVA 0x2b21b70
FixedPoint Influence::GetYieldPerTributary(YieldTypes yield) const {
    return unsigned(yield) < m_axYieldPerTributary.get().size() ? m_axYieldPerTributary.get()[unsigned(yield)] : FixedPoint(0);
}

// Linux XP2 RVA 0x2b21bc0
void Influence::SetYieldPerTributary(YieldTypes yield, FixedPoint value) {
    if (unsigned(yield) < m_axYieldPerTributary.get().size())
        m_axYieldPerTributary.edit()[unsigned(yield)] = value;
}

// Linux XP2 RVA 0x2b21ae0
FixedPoint Influence::GetYieldFromTributaries(YieldTypes yield) const {
    FixedPoint result(0);
    const auto rate = GetYieldPerTributary(yield);
    if (FixedPoint(0) < rate) {
        const int count = CountTributaries();
        if (count > 0) result += rate * FixedPoint(count);
    }
    return result;
}

// Linux XP2 RVA 0x2b21ca0
FixedPoint Influence::GetYieldModifierPerTributary(YieldTypes yield) const {
    return unsigned(yield) < m_axYieldModifierPerTributary.get().size() ? m_axYieldModifierPerTributary.get()[unsigned(yield)] : FixedPoint(0);
}

// Linux XP2 RVA 0x2b21cf0
void Influence::SetYieldModifierPerTributary(YieldTypes yield, FixedPoint value) {
    if (unsigned(yield) < m_axYieldModifierPerTributary.get().size())
        m_axYieldModifierPerTributary.edit()[unsigned(yield)] = value;
}

// Linux XP2 RVA 0x2b21c10
FixedPoint Influence::GetYieldModifierFromTributaries(YieldTypes yield) const {
    FixedPoint result(0);
    const auto rate = GetYieldModifierPerTributary(yield);
    if (FixedPoint(0) < rate) {
        const int count = CountTributaries();
        if (count > 0) result += rate * FixedPoint(count);
    }
    return result;
}

// Linux XP2 RVA 0x2b216f0
void Influence::SetBasePointsPerTurn(FixedPoint value) {
    if (!(value >= FixedPoint(0))) value = 0;
    m_xBasePointsPerTurn = value;
    Reporting::Event::Send(0xd35e571du, int(GetPlayer().GetID()));
}

// Linux XP2 RVA 0x2b24310
void Influence::SetPointsEarned(FixedPoint value) {
    if (CanGiveInfluence()) {
        if (!(value >= FixedPoint(0))) value = 0;
        m_xPointsEarned = value;
        Reporting::Event::Send(0xd35e571du, int(GetPlayer().GetID()));
    }
}

// Linux XP2 RVA 0x2b21770
void Influence::SetTokensToGive(int value) {
    if (value < 0) value = 0;
    const bool gainedTokens = value > m_iTokensToGive.get();
    m_iTokensToGive = value;
    Reporting::Event::Send(0xd35e571du, int(GetPlayer().GetID()));
    CheckSendTokenNotification();
    if (gainedTokens) SetGivingTokensConsidered(false);
}

// Linux XP2 RVA 0x2b217f0
void Influence::SetGivingTokensConsidered(bool considered) {
    if (m_bGivingTokensConsidered == considered) return;
    m_bGivingTokensConsidered = considered;
    CheckSendTokenNotification();
    Processor::UpdateEndTurnBlockingState(EditPlayer());
}

// Linux XP2 RVA 0x2b20be0
void Influence::CheckSendTokenNotification() {
    const auto id = GetPlayer().GetID();
    Reporting::Notification::Send(id, 0x579b28d1u);
}

// Linux XP2 RVA 0x2b20ae0
void Influence::CheckForTokensEarned() {
    if (!CanGiveInfluence() || 0 >= GetPointsThreshold()) return;
    if (GetPointsEarned() >= FixedPoint(GetPointsThreshold())) {
        const int count = (GetPointsEarned() / FixedPoint(GetPointsThreshold())).Floor();
        ChangeTokensToGive(count * GetTokensPerThreshold());
        ChangePointsEarned(FixedPoint(-count * GetPointsThreshold()));
    }
}

// Linux XP2 RVA 0x2b20a00
FixedPoint Influence::GetPointsPerTurn() const {
    FixedPoint points(0);
    if (GetPlayer().GetCities().GetCount() > 0 && !m_bNotEarningPoints.get()) {
        points = m_xBasePointsPerTurn.get();
        points += GetPlayer().GetDiplomacy().GetEnvoyPointsBonusFromAlliances();
        const int bonus = Bonuses::Get(GetPlayer()).GetTotalBonus(GovernmentBonusTypes::GOVERNMENTBONUS_ENVOYS);
        const FixedPoint multiplier(float(bonus) * 0.01f);
        const FixedPoint bonusPoints = points * multiplier;
        points += bonusPoints;
    }
    return points;
}

// Linux XP2 RVA 0x2b23fb0
void Influence::ClearAllTokensReceived() {
    for (auto id : Context::Globals::GetPlayerManager().GetWasEverAliveIDs())
        if (id != GetPlayer().GetID()) SetTokensReceived(id, 0);
}

// Linux XP2 RVA 0x2b234a0
void Influence::OnGovernmentEnacted(Instance * player, GovernmentTypes newGovernment) {
    if (!player || player->GetID() != GetPlayer().GetID()) return;
    if (int(newGovernment) != -1) {
        const auto* government = Definitions::GetGovernmentDefinitions().At(unsigned(newGovernment));
        if (!government) return;
        ChangeBasePointsPerTurn(FixedPoint(government->GetInfluencePointsPerTurn()));
        ChangePointsThreshold(Rules::Economic::Get().AdjustForGameSpeed(government->GetInfluencePointsThreshold()));
        ChangeTokensPerThreshold(government->GetInfluenceTokensPerThreshold());
    }
    CheckForTokensEarned();
    CheckSendTokenNotification();
}

// Linux XP2 RVA 0x2b23570
void Influence::OnGovernmentRetracted(Instance * player, GovernmentTypes oldGovernment) {
    if (!player || player->GetID() != GetPlayer().GetID()) return;
    if (int(oldGovernment) != -1) {
        const auto* government = Definitions::GetGovernmentDefinitions().At(unsigned(oldGovernment));
        if (!government) return;
        ChangeBasePointsPerTurn(FixedPoint(-government->GetInfluencePointsPerTurn()));
        ChangePointsThreshold(-Rules::Economic::Get().AdjustForGameSpeed(government->GetInfluencePointsThreshold()));
        ChangeTokensPerThreshold(-government->GetInfluenceTokensPerThreshold());
    }
    CheckForTokensEarned();
    CheckSendTokenNotification();
}

// Linux XP2 RVA 0x2b22ea0
void Influence::IncrementOpenBordersCount(PlayerTypes other) {
    const auto index = static_cast<unsigned>(other);
    if (!(m_pPlayer != nullptr)) return;
    if (index > 63) return;
    auto& count = m_aiOpenBordersCount.edit()[index];
    count = static_cast<int>(static_cast<unsigned>(count) + 1u);
    if (!CanReceiveInfluence()) return;
    auto& player = Context::Globals::EditPlayer(other);
    if (m_aiOpenBordersCount.get()[index] > 0 &&
        !player.GetDiplomacy().HasOpenBordersFrom(GetPlayer().GetID()))
        player.EditDiplomacy().SetHasOpenBordersFrom(GetPlayer().GetID(), true);
}

// Linux XP2 RVA 0x2b22fa0
void Influence::DecrementOpenBordersCount(PlayerTypes other) {
    const auto index = static_cast<unsigned>(other);
    if (!(m_pPlayer != nullptr)) return;
    if (index > 63) return;
    auto& count = m_aiOpenBordersCount.edit()[index];
    count = static_cast<int>(static_cast<unsigned>(count) - 1u);
    if (!CanReceiveInfluence()) return;
    auto& player = Context::Globals::EditPlayer(other);
    if (m_aiOpenBordersCount.get()[index] <= 0 &&
        player.GetDiplomacy().HasOpenBordersFrom(GetPlayer().GetID()))
        player.EditDiplomacy().SetHasOpenBordersFrom(GetPlayer().GetID(), false);
}

// Linux XP2 RVA 0x2b207a0
void Influence::DoTurn() {
    if (0 < m_iSuzerainVisibilityCounter.get() && HasSuzerain()) {
        const PlayerTypes suzerain = GetSuzerain();
        const auto * capital = GetPlayer().GetCities().GetCapitalCity();
        if (capital && capital->IsOriginalCapital() &&
            capital->GetOriginalOwner() == GetPlayer().GetID() && capital->GetLocation().IsValid()) {
            auto * map = Context::Globals::GetMap();
            const auto * plot = map->GetPlot(capital->GetLocation().IsValid());
            if (plot) {
                auto&& v_ = Context::Globals::EditPlayerVisibility();
                v_.ChangeRadiusVisibilityCount(
                    suzerain, plot->GetIndex(), 3, -m_iSuzerainVisibilityCounter.get());
                m_iSuzerainVisibilityCounter = 0;
                Map::Player::Visibility::Manager::GetInstance().AddOutgoingVisibility(
                    GetPlayer().GetID(), suzerain);
            }
        }
    }
    if (CanGiveInfluence()) {
        ChangePointsEarned(GetPointsPerTurn());
        CheckForTokensEarned();
        CheckSendTokenNotification();
        ManageIndividualLevies();
    }
    if (HasLevyActive()) IncrementLevyTurnCounter();
}

} // namespace GameCore::Player

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b20ec0
void Influence::IncrementLevyTurnCounter() {
    if (!CanReceiveInfluence()) return;
    ++m_iLevyTurnCounter;
    if (GetLevyTurnLimit() <= m_iLevyTurnCounter.get()) {
        const PlayerTypes suzerain = GetSuzerain();
        if (suzerain == PlayerTypes::NO_PLAYER) return;
        auto&& v_ = Context::Globals::EditPlayer(suzerain);
        v_.EditInfluence().ReturnLeviedMilitary(GetPlayer().GetID());
    }
    Reporting::Event::Send(0xf2f69b23u, int(GetPlayer().GetID()));
}

// Linux XP2 RVA 0x2b22610
void Influence::ResetLevyTurnCounter() {
    if (!GetPlayer().IsAlive() || CanReceiveInfluence()) {
        m_iLevyTurnCounter = -1;
        Reporting::Event::Send(0xf2f69b23u, int(GetPlayer().GetID()));
    }
}

// Linux XP2 RVA 0x2b21d40
bool Influence::CanLevyMilitary(PlayerTypes subjectPlayer) const {
    bool bHasUnitsToLevy = false;
    const GameCore::Player::Instance & kSubjectPlayer = Context::Globals::GetPlayer(subjectPlayer);
    for (const auto & kUnit : kSubjectPlayer.GetUnits().GetList()) {
        if (kUnit.CanBeLevied(subjectPlayer)) {
            bHasUnitsToLevy = true;
            break;
        }
    }
    if (bHasUnitsToLevy) {
        if (kSubjectPlayer.GetInfluence().CanReceiveInfluence() &&
            !kSubjectPlayer.GetInfluence().HasLevyActive() &&
            kSubjectPlayer.GetInfluence().GetSuzerain() == GetPlayer().GetID()) {
            if (GetPlayer().IsAtWarWith(subjectPlayer)) return false;
            if (GetPlayer().GetTreasury().GetGoldBalance() > FixedPoint(GetLevyMilitaryCost(subjectPlayer)))
                return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2b21f60
int Influence::GetLevyMilitaryCost(PlayerTypes subjectPlayer) const {
    FixedPoint cost(0);
    GameCore::Player::Instance & kSubjectPlayer = Context::Globals::GetPlayer(subjectPlayer);
    for (const auto & kUnit : kSubjectPlayer.GetUnits().GetList()) {
        if (!kUnit.CanBeLevied(subjectPlayer)) continue;
        int productionCost = GetPlayer().GetUnits().GetCost(kUnit.GetType());
        cost += FixedPoint(Rules::Economic::Get().CalculatePurchaseCostFromProductionCost(
            productionCost, YIELD_GOLD));
    }
    FixedPoint percentOfPurchaseCost(Context::Globals::GetParameters()->LEVY_MILITARY_PERCENT_OF_UNIT_PURCHASE_COST());
    percentOfPurchaseCost = GetLevyDiscountPercent(percentOfPurchaseCost);
    cost = (cost * percentOfPurchaseCost) / FixedPoint(100);
    return cost.AsInt();
}

// Linux XP2 RVA 0x2b22120
FixedPoint Influence::GetLevyDiscountPercent(FixedPoint iOldValue) const {
    FixedPoint result(iOldValue);
    for (int discount : m_aiLevyDiscountPercent.get()) {
        FixedPoint xModifier = FixedPoint(100 - discount) / FixedPoint(100);
        result = xModifier * result;
    }
    return result;
}

// Linux XP2 RVA 0x2b221d0
void Influence::LevyMilitary(PlayerTypes subjectPlayer) {
    if (!CanLevyMilitary(subjectPlayer)) return;
    int levyCost = GetLevyMilitaryCost(subjectPlayer);
    EditPlayer().EditTreasury().ChangeGoldBalance(FixedPoint(-levyCost));

    GameCore::Player::Instance & kSubjectPlayer = Context::Globals::EditPlayer(subjectPlayer);
    eastl::vector<GameCore::Player::UnitID, eastl::allocator> unitsToLevy;
    for (const auto & kUnit : kSubjectPlayer.GetUnits().GetList())
        if (kUnit.CanBeLevied(subjectPlayer)) unitsToLevy.push_back(kUnit.GetComponentID());
    for (GameCore::Player::UnitID id : unitsToLevy)
        if (auto * unit = Unit::CManager::EditUnit(id))
            Unit::Manager::Edit().ChangeOwner(unit, GetPlayer().GetID(), true, true, nullptr);

    kSubjectPlayer.EditInfluence().IncrementLevyTurnCounter();
    EditPlayer().EditStats().ChangeGoldSpentLevying(levyCost);
    GameCore::Game::Instance * game = Context::Globals::GetGame();
    GameCore::Game::Signals & gameSignals = game->GetSignals();
    gameSignals.OnPlayerLevyMilitary.Dispatch(GetPlayer().GetID(), subjectPlayer);
}

// Linux XP2 RVA 0x2b22430
void Influence::ReturnLeviedMilitary(PlayerTypes subjectPlayer) {
    GameCore::Player::Instance & kSubjectPlayer = Context::Globals::EditPlayer(subjectPlayer);
    eastl::vector<GameCore::Player::UnitID, eastl::allocator> unitsToReturn;
    for (const auto & unit : GetPlayer().GetUnits().GetList())
        if (unit.IsLevied() && !unit.IsDelayedDeath() && unit.GetOriginalOwner() == subjectPlayer)
            unitsToReturn.push_back(unit.GetComponentID());
    for (GameCore::Player::UnitID id : unitsToReturn) {
        if (auto * unit = Unit::CManager::EditUnit(id)) {
            if (kSubjectPlayer.IsAlive())
                Unit::Manager::Edit().ChangeOwner(unit, subjectPlayer, false, true, nullptr);
            else
                Unit::Manager::Edit().Kill(unit, true, PlayerTypes::NO_PLAYER);
        }
    }
    kSubjectPlayer.EditInfluence().ResetLevyTurnCounter();
}

// Linux XP2 RVA 0x2b22710
void Influence::SetTokensReceived(PlayerTypes fromPlayer, int value) {
    if (unsigned(fromPlayer) > 63) return;
    const int oldValue = m_aiTokensReceived.get().at(unsigned(fromPlayer));
    const int delta = value - oldValue;
    const int modifier = m_aiTokensReceivedModifier.get().at(unsigned(fromPlayer));
    const int adjustedDelta = (modifier / 100 + 1) * delta;
    if (adjustedDelta != 0) {
        const PlayerTypes oldSuzerain = GetSuzerain();
        const bool levyActive = HasLevyActive();
        m_aiTokensReceived.edit()[unsigned(fromPlayer)] = value;
        UpdateSuzerain();

        auto & sender = Context::Globals::GetPlayer(fromPlayer);
        const auto createdReligion = sender.GetReligion().GetReligionTypeCreated();
        if (createdReligion != ReligionTypes::NO_RELIGION) {
            const auto* religion = sender.GetReligion().GetReligionCreated();
            if (religion && GetPlayer().GetCities().GetCapitalCity()) {
                auto& cityReligion = EditPlayer().EditCities().EditCapitalCity()->EditReligion();
                const FixedPoint pressure(religion->GetAwardsEnvoyReligiousPressure());
                if (pressure > FixedPoint(0)) {
                    cityReligion.AddReligiousPressure(City::ReligiousFollowerChangeReason(8),
                        createdReligion, pressure, fromPlayer);
                }
            }
        }
        if (adjustedDelta > 0 && GetPlayer().IsMinor() && GetPlayer().GetMinorCivBonus() != MinorCivBonusTypes::NO_MINOR_CIV_BONUS) {
            auto & congress = Congress::Edit(fromPlayer);
            congress.ChangeDiplomaticFavor(
                adjustedDelta * congress.GetSendInfluenceTokenFavorByBonusType(GetPlayer().GetMinorCivBonus()),
                FavorChangeReason::RESOLUTION);
        }
        Context::Globals::GetGame()->GetSignals().OnPlayerGaveInfluenceToken.Dispatch(
            &Context::Globals::GetPlayer(fromPlayer), m_pPlayer.edit(), adjustedDelta, oldSuzerain, levyActive);
        Manager::GetInstance().EditPlayer(fromPlayer).GetSignals().OnInfluenceGivenTo.Dispatch(
            m_pPlayer->GetID(), adjustedDelta);
        EditPlayer().GetSignals().OnInfluenceReceivedFrom.Dispatch(fromPlayer, adjustedDelta);
        Reporting::Event::Send(0x65c1d0a2u, int(GetPlayer().GetID()));
    }

    if (value > m_aiMaxTokensReceived.get().at(unsigned(fromPlayer)))
        m_aiMaxTokensReceived.edit()[unsigned(fromPlayer)] = value;
}

// Linux XP2 RVA 0x2b22ae0
void Influence::SetVirtualTokensReceived(PlayerTypes fromPlayer, int value) {
    if (unsigned(fromPlayer) > 63) return;
    const int oldValue = m_aiVirtualTokensReceived.get().at(unsigned(fromPlayer));
    const int delta = value - oldValue;
    const int modifier = m_aiTokensReceivedModifier.get().at(unsigned(fromPlayer));
    const int adjustedDelta = (modifier / 100 + 1) * delta;
    if (adjustedDelta == 0) return;

    const PlayerTypes oldSuzerain = GetSuzerain();
    const bool levyActive = HasLevyActive();
    m_aiVirtualTokensReceived.edit()[unsigned(fromPlayer)] = value;
    UpdateSuzerain();
    Context::Globals::GetGame()->GetSignals().OnPlayerGaveInfluenceToken.Dispatch(
        &Context::Globals::GetPlayer(fromPlayer), m_pPlayer.edit(), adjustedDelta, oldSuzerain, levyActive);
    Manager::GetInstance().EditPlayer(fromPlayer).GetSignals().OnInfluenceGivenTo.Dispatch(
        m_pPlayer->GetID(), adjustedDelta);
    EditPlayer().GetSignals().OnInfluenceReceivedFrom.Dispatch(fromPlayer, adjustedDelta);
    Reporting::Event::Send(0x65c1d0a2u, int(GetPlayer().GetID()));
}

// Linux XP2 RVA 0x2b231c0
void Influence::IncrementCopyLuxuriesCount(PlayerTypes toPlayer) {
    if (!(m_pPlayer != nullptr)) return;
    if (unsigned(toPlayer) > 63) return;
    if (toPlayer == GetPlayer().GetID()) return;
    const unsigned index = unsigned(toPlayer);
    const bool before = m_aiCopyLuxuriesCount.get()[index] > 0;
    auto& count = m_aiCopyLuxuriesCount.edit()[index];
    count = int(unsigned(count) + 1u);
    const bool after = m_aiCopyLuxuriesCount.get()[index] > 0;
    if (!before && after) {
        auto& recipient = Context::Globals::EditPlayer(toPlayer);
        for (auto* const resourceInfo : Definitions::GetResourceDefinitions()) {
            if (!resourceInfo) continue;
            auto resource = ResourceTypes(resourceInfo->GetCollectionIndex());
            if (!Definition::Utility::IsResourceLuxury(resource)) continue;
            const int owned = GetPlayer().GetResources().GetResourceAmount(
                resource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true);
            if (owned > 0) recipient.EditResources().BeginImportResource(resource, owned);
        }
    }
}

// Linux XP2 RVA 0x2b23330
void Influence::DecrementCopyLuxuriesCount(PlayerTypes toPlayer) {
    if (!(m_pPlayer != nullptr)) return;
    if (unsigned(toPlayer) > 63) return;
    if (toPlayer == GetPlayer().GetID()) return;
    const unsigned index = unsigned(toPlayer);
    const bool before = m_aiCopyLuxuriesCount.get()[index] > 0;
    auto& count = m_aiCopyLuxuriesCount.edit()[index];
    count = int(unsigned(count) - 1u);
    const bool after = m_aiCopyLuxuriesCount.get()[index] > 0;
    if (before && !after) {
        auto& recipient = Context::Globals::EditPlayer(toPlayer);
        for (auto* const resourceInfo : Definitions::GetResourceDefinitions()) {
            if (!resourceInfo) continue;
            auto resource = ResourceTypes(resourceInfo->GetCollectionIndex());
            if (!Definition::Utility::IsResourceLuxury(resource)) continue;
            const int owned = GetPlayer().GetResources().GetResourceAmount(
                resource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true);
            if (owned > 0) recipient.EditResources().EndImportResource(resource, owned);
        }
    }
}

// Linux XP2 RVA 0x2b23d00
void Influence::OnWarDeclared(GameCore::Player::Instance * offender,
                              GameCore::Player::Instance * defender, GameCore::WarTypes) {
    if (offender->IsFreeCities()) return;
    if (defender->IsFreeCities()) return;
    if (!offender) return;
    if (!defender) return;
    if (offender->GetID() == GetPlayer().GetID()) return;
    if (defender->GetID() == GetPlayer().GetID()) return;
    const WarTypes followWar = static_cast<WarTypes>(0x5064ce64u);
    if (offender->GetID() == GetSuzerain())
        EditPlayer().EditDiplomacy().DeclareWarOn(defender->GetID(), followWar, false, false, false);
    if (defender->GetID() == GetSuzerain())
        EditPlayer().EditDiplomacy().DeclareWarOn(offender->GetID(), followWar, false, false, false);
}

// Linux XP2 RVA 0x2b23e20
void Influence::OnPeaceDeclared(GameCore::Player::Instance * offender,
                                GameCore::Player::Instance * defender) {
    if (offender->IsFreeCities()) return;
    if (defender->IsFreeCities()) return;
    if (!offender) return;
    if (!defender) return;
    if (offender->GetID() == GetPlayer().GetID()) return;
    if (defender->GetID() == GetPlayer().GetID()) return;
    if (offender->GetID() == GetSuzerain()) EditPlayer().EditDiplomacy().MakePeaceWith(defender->GetID(), false);
    if (defender->GetID() == GetSuzerain()) EditPlayer().EditDiplomacy().MakePeaceWith(offender->GetID(), false);
}

// Linux XP2 RVA 0x2b23f30
void Influence::OnPlayerDestroyed(GameCore::Player::Instance * player) {
    if (!player || !Context::Globals::GetGame() || Context::Globals::GetGame()->IsUninitializing()) return;
    if (player->GetID() == GetPlayer().GetID()) ClearAllTokensReceived();
    else SetTokensReceived(player->GetID(), 0);
}

// Linux XP2 RVA 0x2b24030
void Influence::OnCityLiberated(PlayerTypes liberator, const GameCore::City::Instance * city) {
    if (!city || city->GetOwner() != GetPlayer().GetID() || !city->IsOriginalCapital() ||
        city->GetOriginalOwner() != GetPlayer().GetID()) return;
    ClearAllTokensReceived();
    if (!Context::Globals::GetPlayer(liberator).GetInfluence().CanGiveInfluence() ||
        !GetPlayer().GetInfluence().CanReceiveInfluence() || !Context::Globals::GetGame()) return;
    const EraTypes era = Game::Eras::Get().GetCurrentEra();
    if (era == EraTypes::NO_ERA) return;
    auto&& v_ = Definitions::GetEra_XP1Definitions();
    const auto * info = v_.Find(unsigned(era));
    SetTokensReceived(liberator, info->GetLiberatedEnvoys());
    EditPlayer().EditDiplomacy().MakePeaceWith(liberator, false);
}

// Linux XP2 RVA 0x2b24f90
void Influence::RemoveNonSuzerainTokens() {
    const PlayerTypes suzerain = GetSuzerain();
    const auto & playerIDs = Context::Globals::GetPlayerManager().GetWasEverAliveIDs();
    auto it = playerIDs.begin();
    const auto end = playerIDs.end();
    for (; it != end; ++it) {
        const PlayerTypes playerID = *it;
        const PlayerTypes owner = GetPlayer().GetID();
        if (playerID != suzerain && playerID != owner) SetTokensReceived(playerID, 0);
    }
}

// Linux XP2 RVA 0x2b21180
bool Influence::GiveFreeTokenToPlayer(PlayerTypes toPlayer) {
    if (!CanGiveTokensToPlayer(toPlayer)) return false;
    GameCore::Player::Instance & recipient = Context::Globals::EditPlayer(toPlayer);
    const PlayerTypes oldSuzerain = recipient.GetInfluence().GetSuzerain();
    const int numTokens = recipient.GetInfluence().GetTokensReceived(GetPlayer().GetID());
    if (numTokens <= recipient.GetInfluence().GetVirtualTokensReceived(GetPlayer().GetID())) {
        const int freeTokens = GetDuplicateFirstTokens();
        recipient.EditInfluence().ChangeTokensReceived(GetPlayer().GetID(), freeTokens);
    }
    if (recipient.GetInfluence().HasSuzerain()) {
        if (recipient.GetInfluence().GetSuzerain() != GetPlayer().GetID()) {
            const GameCore::Player::Instance & suzerain = Context::Globals::GetPlayer(recipient.GetInfluence().GetSuzerain());
            if (GetPlayer().GetCulture().GetCurrentGovernment() !=
                suzerain.GetCulture().GetCurrentGovernment()) {
                const int freeTokens = GetDuplicateTokensWhenRivalGovernment();
                recipient.EditInfluence().ChangeTokensReceived(GetPlayer().GetID(), freeTokens);
            }
        }
    }
    if (GameCore::Trade::Manager::Get().HasAnyRoute(GetPlayer().GetID(), toPlayer)) {
        const int freeTokens = GetDuplicateTokensWhenTradeRouteTo();
        recipient.EditInfluence().ChangeTokensReceived(GetPlayer().GetID(), freeTokens);
    }
    if (GetPlayer().GetReligion().GetReligionInMajorityOfCities() ==
            recipient.GetReligion().GetReligionInMajorityOfCities() &&
        GetPlayer().GetReligion().GetReligionInMajorityOfCities() != ReligionTypes::NO_RELIGION) {
        const int freeTokens = GetDuplicateTokensWhenSameReligion();
        recipient.EditInfluence().ChangeTokensReceived(GetPlayer().GetID(), freeTokens);
    }
    recipient.EditInfluence().ChangeTokensReceived(GetPlayer().GetID(), 1);
    LogTokenGiven(GetPlayer().GetID(), toPlayer, (oldSuzerain == GetPlayer().GetID()));
    return true;
}

// Linux XP2 RVA 0x2b23640
void Influence::OnPlayerResourcesChanged(GameCore::Player::Instance * player,
                                         ResourceTypes resource,
                                         ResourceOwnershipTypes ownershipType,
                                         int amountChanged) {
    if (!player || player->GetID() != GetPlayer().GetID() ||
        ownershipType != ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED || amountChanged == 0) return;

    if (HasSuzerain()) {
        auto & suzerain = Context::Globals::EditPlayer(GetSuzerain());
        const auto * consumption = Definitions::GetResource_ConsumptionDefinitions().Find(
            Definitions::GetResourceDefinitions().At(unsigned(resource))->GetTypeHash());
        if (consumption && consumption->IsAccumulate()) {
            if (amountChanged > 0) {
                suzerain.EditResources().ChangeResourceAmount(
                    resource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, amountChanged);
                player->EditResources().ChangeResourceAmount(
                    resource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, -amountChanged);
            }
        } else if (amountChanged > 0) {
            suzerain.EditResources().BeginImportResource(resource, amountChanged);
        } else {
            suzerain.EditResources().EndImportResource(resource, -amountChanged);
        }
    }
    if (Definition::Utility::IsResourceStrategic(resource)) {
        for (unsigned i = 0; i < m_aiCopyStrategicsCount.get().size(); ++i) {
            if (m_aiCopyStrategicsCount.get()[i] <= 0) continue;
            const auto * consumption = Definitions::GetResource_ConsumptionDefinitions().Find(
                Definitions::GetResourceDefinitions().At(unsigned(resource))->GetTypeHash());
            if (!consumption || !consumption->IsAccumulate()) continue;
            const PlayerTypes eStrategicRecipient = PlayerTypes(i);
            if (eStrategicRecipient == player->GetID()) continue;
            auto & kStrategicRecipient = Context::Globals::EditPlayer(eStrategicRecipient);
            if (amountChanged > 0) {
                kStrategicRecipient.EditResources().ChangeResourceAmount(
                    resource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, amountChanged);
            }
        }
    }
    if (Definition::Utility::IsResourceLuxury(resource)) {
        for (unsigned i = 0; i < m_aiCopyLuxuriesCount.get().size(); ++i) {
            if (m_aiCopyLuxuriesCount.get()[i] <= 0) continue;
            const PlayerTypes eLuxuryRecipient = PlayerTypes(i);
            if (eLuxuryRecipient == player->GetID()) continue;
            auto & recipient = Context::Globals::EditPlayer(eLuxuryRecipient);
            if (amountChanged > 0) recipient.EditResources().BeginImportResource(resource, amountChanged);
            else if (amountChanged < 0) recipient.EditResources().EndImportResource(resource, -amountChanged);
        }
    }
}

// Linux XP2 RVA 0x2b24b50
void Influence::ChangeTokensReceivedModifier(PlayerTypes fromPlayer, int iDelta) {
    if (unsigned(fromPlayer) > 63 || iDelta == 0) return;
    const int oldVirtualTokens = GetVirtualTokensReceived(fromPlayer);
    const PlayerTypes oldSuzerain = GetSuzerain();
    const bool levyActive = HasLevyActive();
    m_aiTokensReceivedModifier.edit()[unsigned(fromPlayer)] += iDelta;
    UpdateSuzerain();
    const int tokensChanged = GetVirtualTokensReceived(fromPlayer) - oldVirtualTokens;
    if (tokensChanged == 0) return;
    Context::Globals::GetGame()->GetSignals().OnPlayerGaveInfluenceToken.Dispatch(
        &Context::Globals::GetPlayer(fromPlayer), m_pPlayer.edit(), tokensChanged, oldSuzerain, levyActive);
    Manager::GetInstance().EditPlayer(fromPlayer).GetSignals().OnInfluenceGivenTo.Dispatch(
        m_pPlayer->GetID(), tokensChanged);
    EditPlayer().GetSignals().OnInfluenceReceivedFrom.Dispatch(fromPlayer, tokensChanged);
    Reporting::Event::Send(0x65c1d0a2u, int(GetPlayer().GetID()));
}

// Linux XP2 RVA 0x2b238e0
void Influence::OnPlayersMet(GameCore::Player::Instance * firstPlayer,
                             GameCore::Player::Instance * secondPlayer) {
    if (!firstPlayer || !secondPlayer) return;
    if (firstPlayer->GetID() == GetPlayer().GetID() ||
        secondPlayer->GetID() == GetPlayer().GetID()) {
        GameCore::Player::Instance * subordinatePlayer = nullptr;
        GameCore::Player::Instance * dominantPlayer = nullptr;
        if (firstPlayer->GetInfluence().CanReceiveInfluence() &&
            secondPlayer->GetInfluence().CanGiveInfluence()) {
            subordinatePlayer = firstPlayer;
            dominantPlayer = secondPlayer;
        } else if (firstPlayer->GetInfluence().CanGiveInfluence() &&
                   secondPlayer->GetInfluence().CanReceiveInfluence()) {
            subordinatePlayer = secondPlayer;
            dominantPlayer = firstPlayer;
        }
        if (subordinatePlayer && dominantPlayer) {
            if (dominantPlayer->GetInfluence().GetTokensToGive() > 0) {
                dominantPlayer->EditInfluence().SetGivingTokensConsidered(false);
                dominantPlayer->EditInfluence().CheckSendTokenNotification();
            }
            if (const auto * capital = subordinatePlayer->GetCities().GetCapitalCity()) {
                if (const auto * plot = capital->GetPlot()) {
                    const int visibilityRadius = 1;
                    const int visibilityPlotIndex = plot->GetIndex();
                    auto & visManager = Context::Globals::EditPlayerVisibility();
                    visManager.ChangeRadiusVisibilityCount(
                        dominantPlayer->GetID(), visibilityPlotIndex, visibilityRadius, 0);
                }
            }

            bool firstDominantMet = false;
            for (auto * const player : Context::Globals::GetPlayerManager().GetWasEverAlive()) {
                if (player && player->GetID() != dominantPlayer->GetID() &&
                    player->GetInfluence().CanGiveInfluence() &&
                    player->GetDiplomacy().HasMet(subordinatePlayer->GetID())) {
                    firstDominantMet = true;
                    break;
                }
            }
            if (!firstDominantMet &&
                subordinatePlayer->GetInfluence().GetTokensReceived(dominantPlayer->GetID()) == 0) {
                int numEnvoys = Context::Globals::GetParameters()->INFLUENCE_TOKENS_FREE_FOR_FIRST_PLAYER_MEET();
                numEnvoys += GetTokensOnFirstToMeet();
                if (numEnvoys > 0) {
                    for (int i = 0; i < numEnvoys; ++i)
                        dominantPlayer->EditInfluence().GiveFreeTokenToPlayer(subordinatePlayer->GetID());
                    Localization::String message = Localization::Lookup("LOC_NOTIFICATION_CITYSTATE_MET_FIRST_MESSAGE");
                    Localization::String summary = Localization::Lookup("LOC_NOTIFICATION_CITYSTATE_MET_FIRST_SUMMARY");
                    summary << subordinatePlayer->GetCivilizationDescription();
                    summary << numEnvoys;
                    GameCore::PlotCoord location;
                    if (subordinatePlayer->GetCities().GetCapitalCity())
                        location = subordinatePlayer->GetCities().GetCapitalCity()->GetLocation();
                    Reporting::Notification::Send(dominantPlayer->GetID(),
                        0x651da64au,
                        GameCore::Player::ComponentID(subordinatePlayer->GetID(), 0, GameCore::Player::ComponentID::PLAYER),
                        location, message, summary);
                }
            }
            const PlayerTypes suzerain = subordinatePlayer->GetInfluence().GetSuzerain();
            if (suzerain != PlayerTypes::NO_PLAYER && dominantPlayer->GetDiplomacy().IsAtWarWith(suzerain))
                subordinatePlayer->EditDiplomacy().DeclareWarOn(
                    dominantPlayer->GetID(), WarTypes(0x5064ce64u), false, false, false);
        }
    }
}

// Linux XP2 RVA 0x2b24460
void Influence::UpdateSuzerain() {
    PlayerTypes oldSuzerain = m_eSuzerain.get();
    PlayerTypes newSuzerain = PlayerTypes::NO_PLAYER;
    if (GetPlayer().IsAlive()) {
        if (!CanReceiveInfluence()) return;
        int highestTokenAmount = -1;
        for (const PlayerTypes playerID : Context::Globals::GetPlayerManager().GetAliveIDs()) {
            int tokenAmount = GetTokensReceived(playerID);
            if (tokenAmount < Context::Globals::GetParameters()->INFLUENCE_TOKENS_MINIMUM_FOR_SUZERAIN()) continue;
            if (tokenAmount > highestTokenAmount) {
                newSuzerain = playerID;
                highestTokenAmount = tokenAmount;
            } else if (tokenAmount == highestTokenAmount) {
                newSuzerain = PlayerTypes::NO_PLAYER;
            }
        }
    }
    if (oldSuzerain == newSuzerain) return;
    if (PlayerTypes::NO_PLAYER != oldSuzerain && !Manager::GetInstance().IsValid(oldSuzerain)) return;
    if (newSuzerain != PlayerTypes::NO_PLAYER && !Manager::GetInstance().IsValid(newSuzerain)) return;

    if (oldSuzerain != PlayerTypes::NO_PLAYER) {
        auto & oldPlayer = Context::Globals::EditPlayer(oldSuzerain);
        const auto & gameDiplomacy = Game::DiplomaticRelations::Get();
        for (auto * player : Context::Globals::GetPlayerManager().GetAlive()) {
            if (!player || player->GetID() == GetPlayer().GetID() || player->IsBarbarian() ||
                player->IsFreeCities() || !GetPlayer().IsAtWarWith(player->GetID()) ||
                oldSuzerain == player->GetID()) continue;
            if (player->IsMajor() && gameDiplomacy.StartedWarWith(player->GetID(), m_pPlayer->GetID())) continue;
            EditPlayer().EditDiplomacy().MakePeaceWith(player->GetID(), false);
            Game::DiplomaticRelations::Edit().EditWarChangedTurn(player->GetID(), m_pPlayer->GetID()) = -1;
        }
        Map::Player::Visibility::Manager::GetInstance().RemoveOutgoingVisibility(
            GetPlayer().GetID(), oldSuzerain);
        DecrementOpenBordersCount(oldSuzerain);
        if (HasLevyActive()) oldPlayer.EditInfluence().ReturnLeviedMilitary(GetPlayer().GetID());

        Localization::String message = Localization::Lookup("LOC_NOTIFICATION_CITYSTATE_USURPED_MESSAGE");
        Localization::String summary = Localization::Lookup("LOC_NOTIFICATION_CITYSTATE_USURPED_SUMMARY");
        summary << GetPlayer().GetCivilizationDescription();
        GameCore::PlotCoord location;
        if (GetPlayer().GetCities().GetCapitalCity() != nullptr)
            location = GetPlayer().GetCities().GetCapitalCity()->GetLocation();
        Reporting::Notification::Send(oldSuzerain, 0x167aade4u,
            GameCore::Player::ComponentID(GetPlayer().GetID(), 0, GameCore::Player::ComponentID::PLAYER),
            location, message, summary);
    }

    m_eSuzerain = newSuzerain;
    ++m_iSuzerainChangedCount;
    if (newSuzerain != PlayerTypes::NO_PLAYER) {
        auto & newPlayer = Context::Globals::EditPlayer(newSuzerain);
        for (auto * player : Context::Globals::GetPlayerManager().GetAlive()) {
            if (player && player->GetID() != GetPlayer().GetID() && !player->IsBarbarian() &&
                !player->IsFreeCities() && newPlayer.IsAtWarWith(player->GetID()))
                EditPlayer().EditDiplomacy().DeclareWarOn(
                    player->GetID(), WarTypes(0x5064ce64u), false, false, false);
        }
        Map::Player::Visibility::Manager::GetInstance().AddOutgoingVisibility(
            GetPlayer().GetID(), newSuzerain);
        IncrementOpenBordersCount(newSuzerain);
    }

    for (const auto * resourceInfo : Definitions::GetResourceDefinitions()) {
        if (!resourceInfo) continue;
        const ResourceTypes resource = ResourceTypes(resourceInfo->GetCollectionIndex());
        if (Definitions::GetResource_ConsumptionDefinitions().Find(
            resourceInfo->GetTypeHash()) && Definitions::GetResource_ConsumptionDefinitions().Find(
            resourceInfo->GetTypeHash())->IsAccumulate()) continue;
        if (oldSuzerain != PlayerTypes::NO_PLAYER) {
            auto & oldPlayer = Context::Globals::EditPlayer(oldSuzerain);
            const int owned = GetPlayer().GetResources().GetResourceAmount(
                resource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true);
            if (owned > 0) oldPlayer.EditResources().EndImportResource(resource, owned);
        }
        if (newSuzerain != PlayerTypes::NO_PLAYER) {
            auto & newPlayer = Context::Globals::EditPlayer(newSuzerain);
            const int owned = GetPlayer().GetResources().GetResourceAmount(
                resource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true);
            if (owned > 0) newPlayer.EditResources().BeginImportResource(resource, owned);
        }
    }
}

// Linux XP2 RVA 0x2b21550
void Influence::LogTokenGiven(PlayerTypes tokenSender, PlayerTypes tokenReceiver, bool hadUnique) const {
    ::String::Basic event("");
    event.Format("Token used by %d", tokenSender);
    LogEvent(event.c_str(), tokenSender, tokenReceiver);
    LogUnique(tokenSender, tokenReceiver, hadUnique);
}

// Linux XP2 RVA 0x2b24cc0
void Influence::LogEvent(const char* sEvent, PlayerTypes tokenSender, PlayerTypes tokenReceiver) const {
    auto* log = Context::Globals::GetLogging()->GetLogFile(0x8d28d491u);
    if (!log || !log->IsEnabled()) return;
    const int turn = Context::Globals::GetGame()->GetCurrentGameTurn();
    Context::Globals::GetPlayer(tokenSender);
    const int tokens = Context::Globals::GetPlayer(tokenReceiver).GetInfluence().GetTokensReceived(tokenSender);
    ::String::Basic line("");
    line.Format("%d, %s, %d, %d, %d", turn, sEvent, tokenSender, tokenReceiver, tokens);
    log->Message(line.c_str());
}

// Linux XP2 RVA 0x2b24dc0
void Influence::LogUnique(PlayerTypes tokenSender, PlayerTypes tokenReceiver, bool hadUnique) const {
    if (Context::Globals::GetPlayer(tokenReceiver).GetInfluence().GetSuzerain() == tokenSender && !hadUnique) {
        ::String::Basic event("");
        event.Format("Unique Bonus received by %d", tokenSender);
        LogEvent(event.c_str(), tokenSender, tokenReceiver);
    }
}

} // namespace GameCore::Player

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Player {

void Influence::OnTradeRouteStarted(GameCore::Player::CityID origin,
                                    GameCore::Player::CityID destination) {
    if (!origin.IsValid() || !destination.IsValid()) return;
    auto & owner = Manager::Edit().EditPlayer(origin.GetOwner());
    auto & recipient = Manager::Edit().EditPlayer(destination.GetOwner());
    if (owner.GetID() != GetPlayer().GetID() || !owner.GetInfluence().CanGiveInfluence() ||
        !recipient.GetInfluence().CanReceiveInfluenceFrom(owner.GetID())) return;
    if (owner.GetInfluence().GetTokensOnTradeRouteStarted() < 0) return;
    for (int i = 0; i < owner.GetInfluence().GetTokensOnTradeRouteStarted(); ++i)
        owner.EditInfluence().GiveFreeTokenToPlayer(recipient.GetID());
}

// Linux XP2 RVA 0x2b20c20
void Influence::ManageIndividualLevies() {
    eastl::vector<GameCore::Player::UnitID, eastl::allocator> unitsToReturn;
    for (const auto & unit : GetPlayer().GetUnits().GetList()) {
        if (unit.IsLevied() && !unit.IsDelayedDeath() && unit.GetOriginalOwner() != unit.GetOwner()) {
            const auto * pLevyTurn = unit.GetDynamicProperties().FindVariant(0xa61b2d8cu);
            const auto * pLevyDuration = unit.GetDynamicProperties().FindVariant(0x22d3a66au);
            if (pLevyTurn && pLevyDuration &&
                static_cast<int>(*pLevyTurn) + static_cast<int>(*pLevyDuration) <=
                    Context::Globals::GetGame()->GetCurrentGameTurn())
                unitsToReturn.push_back(unit.GetComponentID());
        }
    }
    for (GameCore::Player::UnitID id : unitsToReturn) {
        if (auto * unit = Unit::CManager::EditUnit(id)) {
            if (Context::Globals::IsPlayerAlive(unit->GetOriginalOwner()))
                Unit::Manager::Edit().ChangeOwner(unit, unit->GetOriginalOwner(), false, true, nullptr);
            else
                Unit::Manager::Edit().Kill(unit, true, PlayerTypes::NO_PLAYER);
        }
    }
    Reporting::Event::Send(0xf2f69b23u, int(GetPlayer().GetID()));
}

// Linux XP2 RVA 0x2b218b0
void Influence::SetTokensOnTradeRouteStarted(int value) {
    if (CanGiveInfluence()) {
        if (value < 0) value = 0;
        m_iTokensOnTradeRouteStarted = value;
    }
}

// Linux XP2 RVA 0x2b243a0
void Influence::SetPointsThreshold(int value) {
    if (value < 0) value = 0;
    m_iPointsThreshold = value;
    Reporting::Event::Send(0xd35e571du, int(GetPlayer().GetID()));
}

// Linux XP2 RVA 0x2b24400
void Influence::SetTokensPerThreshold(int value) {
    if (value < 0) value = 0;
    m_iTokensPerThreshold = value;
    Reporting::Event::Send(0xd35e571du, int(GetPlayer().GetID()));
}

// Linux XP2 RVA 0x2b24ed0
void Influence::GrantPlayerSuzerainship(PlayerTypes fromPlayer) {
    auto * sender = Manager::GetInstance().EditValidPlayer(fromPlayer);
    if (!sender) return;
    sender->EditDiplomacy().MakePeaceWith(GetPlayer().GetID(), true);
    int minimumTokensRequired = Context::Globals::GetParameters()->INFLUENCE_TOKENS_MINIMUM_FOR_SUZERAIN();
    const int mostTokensReceived = GetMostTokensReceived();
    const int tokensRequired = minimumTokensRequired > mostTokensReceived
        ? minimumTokensRequired : mostTokensReceived + 1;
    if (!CanReceiveInfluence() ||
        !Context::Globals::GetPlayer(fromPlayer).GetInfluence().CanGiveTokensToAnyPlayer()) return;
    SetTokensReceived(fromPlayer, tokensRequired);
}

} // namespace GameCore::Player
