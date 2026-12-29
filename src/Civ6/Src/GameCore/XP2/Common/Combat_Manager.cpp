#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Reconstruction/inc/GameCore/Combat/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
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
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.inl"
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
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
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
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Reconstruction/auto/GameCore/Reporting/Notification/Functions.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/CultureAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClassName.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectDistrict.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.parts/WMDEffects.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/AttackType.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.parts/CaptureCombat.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CombatParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditDiplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditEspionage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditTreasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditReligion.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Results.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/ResultsFinalDamage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/ResultsDamage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/MemberDamage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Member.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Rules/Movement/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Movement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Reconstruction/inc/GameCore/Reporting/Status/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Espionage.h"
#include "Reconstruction/inc/GameCore/Rules/Espionage/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Combat/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include <climits>
#include <cstring>
#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitRetreat_XP1.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/InitializationParameters.hpp"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCapture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.parts/BoostSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/CollectionIndexData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/DiplomaticEvaluators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/Diplomatic.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticActionHandler.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticState.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiCongressSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiUnitEfficiency.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiProjectModifiers.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/StateVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.parts/City.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.parts/TriggeredTreeInfo.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/GameValues.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/PlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/MapAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/PlayerID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingExclusions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingGrantFortification.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingRegionalRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.parts/Building_XP2Maintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.parts/BuildingPower.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.parts/Building_XP2.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictOnePerCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTravel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictHolyCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictCapture.inl"
#include "Reconstruction/src/GameCore/Definition/GrievanceEra.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/EraReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClassDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTerritory.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementBuild.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectSpaceRace.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCombatRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitSettlement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitEvangelize.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitProductionTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitRetreat_XP1.parts/UnitRetreat_XP1.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.parts/WMD.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/InstanceLocation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.parts/MovementAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelationship.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TradeParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/WaterDamageParameters.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersUnitProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CostEscalation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/OuterDefenseCooldown.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/VisibilityUpdates.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWonder.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWorking.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorOr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_CulturalIdentity.parts/CulturalIdentity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.parts/Eras.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/TreasuryAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceID.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/OffMapSpy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/TreasuryUnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_BitField.parts/DynamicBitField.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityBuild.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityEvaluationJob.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/CitySiteEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/Diplomatic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticActionHandler.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticState.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticTransition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/MayhemTracker.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/StateVector.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/TriggeredTransition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.inl"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.parts/Command.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.parts/Request.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Member.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Results.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.parts/Building_XP2.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClass.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCapture.parts/UnitCapture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitRetreat_XP1.parts/UnitRetreat_XP1.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.parts/WMD.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.parts/Movement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelations.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/NuclearReactors.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/LayeredPlotCoord.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Direction.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/BeliefYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/BuildingFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/CapturedSpy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/CityWithSources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/CultureBombTrigger.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/DistrictID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.parts/Eras.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.parts/GreatPeoplePoints.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GreatWorkObjectTourismModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/MissionHistoryRecord.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/ReligionBuildingYieldModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismIntoFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.parts/YieldChangePerEarnedGreatPersonClassOnResourceType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Combat.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Espionage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Player.inl"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Units_Shared.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitReplace.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/InitializationParameters.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.parts/CombatProposals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_DatabaseUtility.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_MetaDataProvider.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.parts/ProposedCombat.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TextProvider.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Coordinates.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Hexspace_Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Repository.h"

namespace GameCore::Combat {

// Linux XP2 RVA 0x28c9640
void SendUnitDeathNotification(const Unit::Instance* pkUnit,
        const Unit::Instance* pkKillerUnit, const PlotCoord& kLocation,
        Localization::String& szDeathReportString) {
    Localization::String szSummary;
    {
        szSummary = Localization::Lookup("LOC_NOTIFICATION_UNIT_DIED");
    }
    szDeathReportString << Unit::CManager::GetTypeName(pkUnit);
    Reporting::Notification::Send(pkUnit->GetOwner(),
        0x3f11d594, kLocation,
        szSummary, szDeathReportString);
    Context::Globals::GetGame()->GetSignals().OnUnitKilledInCombat.Dispatch(pkUnit, pkKillerUnit);
}

} // namespace GameCore::Combat

// XP2 keeps the unwind path through FreeLinearBlock in the local
// cityPopulation vector destructor (0x28df910).

namespace GameCore::AI {
extern AiEvent AI_EVENT_UNIT_CAPTURED;
}

namespace GameCore {
extern YieldTypes YIELD_CULTURE, YIELD_FAITH, YIELD_GOLD, YIELD_SCIENCE;
}

namespace GameCore::Combat {

// Linux XP2 RVA 0x28cdef0
bool Manager::GenerateCombatResults(Results* pkCombatResults, bool bUseAverageDamage, bool bAbridgedResults) {
    if (pkCombatResults) {
        if (pkCombatResults->GetType() == CombatTypes::NO_COMBAT)
            SetCombatTypeFromMembers(pkCombatResults);
        bool generated = false;
        switch (pkCombatResults->GetType()) {
        case CombatTypes::COMBAT_MELEE:
            generated = GenerateMeleeCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
            break;
        case CombatTypes::COMBAT_RANGED:
            generated = GenerateRangedCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
            break;
        case CombatTypes::COMBAT_BOMBARD:
            generated = GenerateBombardCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
            break;
        case CombatTypes::COMBAT_AIR:
            generated = GenerateAirCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
            break;
        case CombatTypes::COMBAT_ICBM:
            generated = GenerateICBMCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
            break;
        case CombatTypes::COMBAT_RELIGIOUS:
            generated = GenerateReligiousCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
            break;
        default: break;
        }
        CombatMemberTypes combatTypes[] = {
            MEMBER_ATTACKER, MEMBER_DEFENDER, MEMBER_INTERCEPTOR, MEMBER_ANTI_AIR
        };
        for (CombatMemberTypes eCombatType : combatTypes) {
            auto* member = pkCombatResults->EditCombatMember(eCombatType);
            if (!member || !member->IsUnit() || member->GetFinalDamageTo() < member->GetMaxHitPoints()) continue;
            const auto* unit = Unit::CManager::GetUnit(member->GetUnitID());
            if (!unit) continue;
            auto&& v_ = Definitions::GetUnitDefinitions();
            const auto* definition = v_.At(static_cast<uint>(unit->GetType()));
            if (!definition) continue;
            for (const auto* retreat : Definitions::GetUnitRetreat_XP1Definitions()) {
                if (retreat->GetUnitTypeHash() != definition->GetTypeHash()) continue;
                member->SetFlag(Member::FLAG_WOULD_HAVE_DIED, true);
                if (!FindRetreatWhenKilledPlot(unit, true).IsValid()) break;
                const int overkill = member->GetDamageTo() + unit->GetDamage() - member->GetMaxHitPoints();
                member->SetDamageTo(member->GetDamageTo() - overkill - 1);
                member->SetFinalDamageTo(member->GetMaxHitPoints() - 1);
                for (CombatMemberTypes eOtherCombatType : combatTypes) {
                    if (eCombatType == eOtherCombatType ||
                        !pkCombatResults->EditCombatMember(eOtherCombatType)->IsValid()) continue;
                    auto* source = pkCombatResults->EditCombatMember(eOtherCombatType);
                    // XP2 subtracts overkill again after reading the updated damage.
                    source->SetDamageFrom(member->GetDamageTo() - overkill - 1);
                    break;
                }
                break;
            }
        }
        return generated;
    }
    return false;
}

static void ResolveInterceptorKilledByAttacker(Unit::Instance* pkAttacker,
        Unit::Instance* pkInterceptor, const Results& kResults, uint uiParentEventID) {
    const int iAttackerDamage = kResults.GetDamageFrom(MEMBER_INTERCEPTOR);
    const int iInterceptorDamage = kResults.GetDamageTo(MEMBER_INTERCEPTOR);
    Reporting::Event::Send(0x754cbd1bu,
        pkInterceptor->GetComponentID(), pkAttacker->GetComponentID());

    RelicSource eRelicSource = pkInterceptor->GetReligion().IsRelicUponDeath();
    if (eRelicSource == RelicSource::RELIC_SOURCE_GOVERNOR)
        Context::Globals::EditPlayer(pkInterceptor->GetOwner()).EditReligion().CreateRelic(
            pkInterceptor->GetLocation(), eRelicSource);

    Localization::String szString;
    {
        const Localization::String szLookup =
            Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DESTROYED_ENEMY");
        szString = szLookup;
    }
    szString << Unit::CManager::GetTypeName(pkAttacker) << iAttackerDamage
        << Unit::CManager::GetTypeName(pkInterceptor);
    Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);

    {
        const Localization::String szLookup =
            Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DIED_INTERCEPTING");
        szString = szLookup;
    }
    szString << Unit::CManager::GetOwnerCivilizationAdjective(pkInterceptor)
        << Unit::CManager::GetTypeName(pkInterceptor) << iInterceptorDamage;
    szString << Unit::CManager::GetOwnerCivilizationAdjective(pkAttacker)
        << Unit::CManager::GetTypeName(pkAttacker) << iAttackerDamage;
    Reporting::Status::Send(uiParentEventID, pkInterceptor->GetOwner(), szString);
    SendUnitDeathNotification(pkInterceptor, pkAttacker, kResults.GetLocation(), szString);
}

static void ResolveAttackerKilledByInterceptor(Unit::Instance* pkAttacker,
        Unit::Instance* pkInterceptor, const Results& kResults, uint uiParentEventID) {
    const int iInterceptorDamage = kResults.GetDamageTo(MEMBER_INTERCEPTOR);
    RelicSource eRelicSource = pkAttacker->GetReligion().IsRelicUponDeath();
    if (eRelicSource == RelicSource::RELIC_SOURCE_GOVERNOR)
        Context::Globals::EditPlayer(pkAttacker->GetOwner()).EditReligion().CreateRelic(
            pkAttacker->GetLocation(), eRelicSource);

    Reporting::Event::Send(0x754cbd1bu,
        pkAttacker->GetComponentID(), pkInterceptor->GetComponentID());
    Localization::String szString;
    {
        const Localization::String szLookup =
            Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DIED_ATTACKING_INTERCEPTED");
        szString = szLookup;
    }
    szString << Unit::CManager::GetTypeName(pkAttacker)
        << Unit::CManager::GetTypeName(pkInterceptor) << iInterceptorDamage;
    Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);
    SendUnitDeathNotification(pkAttacker, pkInterceptor, kResults.GetLocation(), szString);

    {
        szString = Localization::Lookup("LOC_COMBAT_YOU_KILLED_ENEMY_UNIT");
    }
    szString << Unit::CManager::GetOwnerCivilizationAdjective(pkInterceptor)
        << Unit::CManager::GetTypeName(pkInterceptor);
    szString << Unit::CManager::GetOwnerCivilizationAdjective(pkAttacker)
        << Unit::CManager::GetTypeName(pkAttacker);
    szString << iInterceptorDamage;
    Reporting::Status::Send(uiParentEventID, pkInterceptor->GetOwner(), szString);
}

static void ResolveNonFatalAttackerInterception(Unit::Instance* pkAttacker,
        Unit::Instance* pkInterceptor, const Results& kResults, uint uiParentEventID) {
    const int iAttackerDamage = kResults.GetDamageFrom(MEMBER_INTERCEPTOR);
    const int iInterceptorDamage = kResults.GetDamageTo(MEMBER_INTERCEPTOR);
    Localization::String szStringAttacker;
    Localization::String szStringInterceptor;

    {
        const Localization::String szLookup =
            Localization::Lookup("LOC_COMBAT_YOUR_UNIT_WITHDREW_INTERCEPTED");
        szStringAttacker = szLookup;
    }
    szStringAttacker << Unit::CManager::GetOwnerCivilizationAdjective(pkAttacker)
        << Unit::CManager::GetTypeName(pkAttacker) << iAttackerDamage;
    szStringAttacker << Unit::CManager::GetOwnerCivilizationAdjective(pkInterceptor)
        << Unit::CManager::GetTypeName(pkInterceptor) << iInterceptorDamage;
    Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szStringAttacker);

    {
        const Localization::String szLookup =
            Localization::Lookup("LOC_COMBAT_ENEMY_UNIT_WITHDREW_INTERCEPTING");
        szStringInterceptor = szLookup;
    }
    szStringInterceptor << Unit::CManager::GetTypeName(pkInterceptor) << iAttackerDamage
        << Unit::CManager::GetTypeName(pkAttacker) << iInterceptorDamage;
    Reporting::Status::Send(uiParentEventID, pkInterceptor->GetOwner(), szStringInterceptor);

    if (!Context::Globals::GetConfiguration()->IsAnyMultiplayer()) return;
    Localization::String szMessage = Localization::Lookup("LOC_NOTIFICATION_UNIT_ATTACKED_MESSAGE");
    Localization::String szSummary = Localization::Lookup("LOC_NOTIFICATION_UNIT_ATTACKED_SUMMARY");
    szSummary << Unit::CManager::GetTypeName(pkInterceptor)
        << Context::Globals::GetPlayer(pkAttacker->GetOwner()).GetCivilizationDescription();
    Reporting::Notification::Send(pkInterceptor->GetOwner(),
        0x1ed7d191u, pkInterceptor->GetLocation(),
        szMessage, szSummary);

}

// Linux XP2 RVA 0x28dc2f0
static void ResolveAttackerKilledByAntiAir(Unit::Instance* pkAttacker,
        Unit::Instance* pkAntiAir, const Results& kResults, uint uiParentEventID) {
    RelicSource eRelicSource = pkAttacker->GetReligion().IsRelicUponDeath();
    if (eRelicSource == RelicSource::RELIC_SOURCE_GOVERNOR)
        Context::Globals::EditPlayer(pkAttacker->GetOwner()).EditReligion().CreateRelic(
            pkAttacker->GetLocation(), eRelicSource);

    Reporting::Event::Send(0x754cbd1bu,
        pkAttacker->GetComponentID(), pkAntiAir->GetComponentID());
    Localization::String szStringAntiAir;
    Localization::String szStringAttacker;
    {
        const Localization::String szLookup =
            Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DIED_ATTACKING_ANTI_AIR");
        szStringAttacker = szLookup;
    }
    szStringAttacker << Unit::CManager::GetTypeName(pkAttacker)
        << Unit::CManager::GetTypeName(pkAntiAir);
    Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szStringAttacker);
    SendUnitDeathNotification(pkAttacker, pkAntiAir, kResults.GetLocation(), szStringAttacker);

    {
        szStringAntiAir = Localization::Lookup("LOC_COMBAT_YOU_KILLED_ENEMY_UNIT");
    }
    szStringAntiAir << Unit::CManager::GetOwnerCivilizationAdjective(pkAntiAir)
        << Unit::CManager::GetTypeName(pkAntiAir);
    szStringAntiAir << Unit::CManager::GetOwnerCivilizationAdjective(pkAttacker)
        << Unit::CManager::GetTypeName(pkAttacker);
    szStringAntiAir << kResults.GetDamageTo(MEMBER_ANTI_AIR);
    Reporting::Status::Send(uiParentEventID, pkAntiAir->GetOwner(), szStringAntiAir);

    if (Context::Globals::GetConfiguration()->IsAnyMultiplayer()) {
        Localization::String szMessage = Localization::Lookup("LOC_NOTIFICATION_UNIT_ATTACKED_MESSAGE");
        Localization::String szSummary = Localization::Lookup("LOC_NOTIFICATION_UNIT_ATTACKED_SUMMARY");
        szSummary << Unit::CManager::GetTypeName(pkAntiAir)
            << Context::Globals::GetPlayer(pkAttacker->GetOwner()).GetCivilizationDescription();
        Reporting::Notification::Send(pkAntiAir->GetOwner(),
            0x1ed7d191u, pkAntiAir->GetLocation(),
            szMessage, szSummary);
    }
}

static void ResolveNonFatalAttackerAntiAir(Unit::Instance* pkAttacker,
        Unit::Instance* pkAntiAir, const Results& kResults, uint uiParentEventID) {
    Localization::String szStringAttacker;
    {
        const Localization::String szLookup =
            Localization::Lookup("LOC_COMBAT_YOUR_UNIT_WITHDREW_ANTI_AIR");
        szStringAttacker = szLookup;
    }
    szStringAttacker << Unit::CManager::GetOwnerCivilizationAdjective(pkAttacker)
        << Unit::CManager::GetTypeName(pkAttacker)
        << kResults.GetDamageFrom(MEMBER_ANTI_AIR);
    szStringAttacker << Unit::CManager::GetOwnerCivilizationAdjective(pkAntiAir)
        << Unit::CManager::GetTypeName(pkAntiAir);
    szStringAttacker << Unit::CManager::GetTypeName(pkAttacker)
        << Unit::CManager::GetTypeName(pkAntiAir)
        << kResults.GetDamageFrom(MEMBER_ANTI_AIR);
    Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szStringAttacker);

    Localization::String szStringAntiAir;
    {
        const Localization::String szLookup =
            Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DAMAGED_ENEMY");
        szStringAntiAir = szLookup;
    }
    szStringAntiAir << Unit::CManager::GetTypeName(pkAntiAir)
        << Unit::CManager::GetTypeName(pkAttacker)
        << kResults.GetDamageFrom(MEMBER_ANTI_AIR);
    Reporting::Status::Send(uiParentEventID, pkAntiAir->GetOwner(), szStringAntiAir);

    if (!Context::Globals::GetConfiguration()->IsAnyMultiplayer()) return;
    Localization::String szMessage = Localization::Lookup("LOC_NOTIFICATION_UNIT_ATTACKED_MESSAGE");
    Localization::String szSummary = Localization::Lookup("LOC_NOTIFICATION_UNIT_ATTACKED_SUMMARY");
    szSummary << Unit::CManager::GetTypeName(pkAntiAir)
        << Context::Globals::GetPlayer(pkAttacker->GetOwner()).GetCivilizationDescription();
    Reporting::Notification::Send(pkAntiAir->GetOwner(),
        0x1ed7d191u, pkAntiAir->GetLocation(),
        szMessage, szSummary);

}

// Linux XP2 RVA 0x28c9750
void Manager::Initialize(Game::Instance* pkGame) {
    (void)pkGame;
    Context::Globals::GetLogging()->SetLogFileName(
        COMBAT_LOGGING, L"CombatLog.csv", 0,
        "Game Turn, Attacking Civ, DefendingCiv, AttackerObjType, DefenderObjType, Attacker Type, Defender Type, AttackerID, DefenderID, AttackerStr, DefenderStr, AttackerStrMod, DefenderStrMod, AttackerDmg, DefenderDmg");
}

// Linux XP2 RVA 0x28d56d0
bool Manager::TryForcedRetreat(Unit::Instance* pkAttacker, Unit::Instance* pkDefender,
        const Results& kResults, uint uiParentEventID) {
    bool bCanRetreat = false;
    if (!pkAttacker || !pkDefender) return false;
    auto* pkMap = Context::Globals::GetMap();
    if (pkMap && pkDefender->IsCombat() &&
            kResults.GetDamageTo(MEMBER_DEFENDER) > kResults.GetDamageTo(MEMBER_ATTACKER)) {

        const PlotCoord kOriginalDefenderLoc = pkDefender->GetLocation();
        const auto eAttackerDirection = pkMap->GetDirectionToPlot(pkDefender->GetLocation(),
            pkAttacker->GetLocation());
        const auto eRetreatDirection = Map::Hexspace::Direction::TurnAround(
            static_cast<int>(eAttackerDirection));
        PlotCoord pDestinationLoc;
        if (pkMap->GetAdjacentPlot(pkDefender->GetLocation(), eRetreatDirection)) {
            auto* pkDefenderFormation = pkDefender->EditFormation();
            if (!pkDefenderFormation) return false;
            if (Formation::Movement::TestMoveTo(
                    pkDefenderFormation, pkMap->GetAdjacentPlot(pkDefender->GetLocation(), eRetreatDirection), NO_OPTIONS) > 0) {
                pDestinationLoc = pkMap->GetAdjacentPlot(pkDefender->GetLocation(), eRetreatDirection)->GetLocation();
            } else {
                const auto eRightRetreat = Map::Hexspace::Direction::TurnRight(
                    static_cast<int>(eRetreatDirection));
                const auto eLeftRetreat = Map::Hexspace::Direction::TurnLeft(
                    static_cast<int>(eRetreatDirection));
                auto* pAltPlot = pkMap->GetAdjacentPlot(pkDefender->GetLocation(), eRightRetreat);
                if (pAltPlot && Formation::Movement::TestMoveTo(
                        pkDefenderFormation, pAltPlot, NO_OPTIONS) > 0) {
                    pDestinationLoc = pAltPlot->GetLocation();
                }
                if (!pDestinationLoc.IsValid()) {
                    pAltPlot = pkMap->GetAdjacentPlot(pkDefender->GetLocation(), eLeftRetreat);
                    if (pAltPlot && Formation::Movement::TestMoveTo(
                            pkDefenderFormation, pAltPlot, NO_OPTIONS) > 0)
                        pDestinationLoc = pAltPlot->GetLocation();
                }
            }
            if (pDestinationLoc.IsValid()) {
                Unit::Placement::Set(pkDefenderFormation, pDestinationLoc, 1, 0);
                Unit::Placement::CompleteMovement(pkDefenderFormation);
                auto* pkAttackerFormation = pkAttacker->EditFormation();
                Unit::Placement::Set(pkAttackerFormation, kOriginalDefenderLoc, 1, 0);
                if (pkAttackerFormation->CanCapture()) {
                    const auto& plotUnits = pkMap->GetUnits().GetUnits(kOriginalDefenderLoc,
                        pkAttackerFormation->GetLocationLayer());
                    for (int i = static_cast<int>(plotUnits.size() - 1); i >= 0; --i) {
                        auto* plotUnit = Unit::CManager::EditUnit(plotUnits[i]);
                        if (!plotUnit) continue;
                        if (plotUnit->IsDelayedDeath() || plotUnit->IsCombat() ||
                                plotUnit->GetDefinition()->IsSpy()) continue;
                        if (!Context::Globals::GetPlayer(pkAttackerFormation->GetOwner()).IsAtWarWith(
                                plotUnit->GetOwner())) continue;
                        auto* capturingUnit = pkAttackerFormation->EditCombatUnit();
                        if (!capturingUnit) continue;
                        if (TryCaptureUnit(plotUnit, capturingUnit, plotUnit->GetLocation(), UnitTypes::NO_UNIT,
                                false, Player::CityID()) == CaptureResultTypes::CAPTURE_RESULT_FAILED) {
                            Unit::Manager::Edit().Kill(plotUnit, true, pkAttackerFormation->GetOwner());
                            Localization::String szSummary;
                            szSummary = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DESTROYED_ENEMY");
                            szSummary << Unit::CManager::GetTypeName(pkAttacker)
                                << Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS()
                                << Unit::CManager::GetTypeName(plotUnit);
                            Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szSummary);

                            Localization::String szMessage;
                            szMessage = Localization::Lookup("LOC_NOTIFICATION_UNIT_DIED");
                            szSummary = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DIED_DEFENDING");
                            szSummary << Unit::CManager::GetOwnerCivilizationAdjective(plotUnit)
                                << Unit::CManager::GetTypeName(plotUnit);
                            szSummary << Unit::CManager::GetOwnerCivilizationAdjective(capturingUnit)
                                << Unit::CManager::GetTypeName(capturingUnit) << 0;
                            Reporting::Notification::Send(plotUnit->GetOwner(),
                                0x3f11d594u, kOriginalDefenderLoc,
                                szMessage, szSummary);
                            if (plotUnit->GetReligion().GetReligiousStrength() > 0) {
                                auto& kPlayer = Context::Globals::EditPlayer(
                                    pkAttackerFormation->GetOwner());
                                kPlayer.EditReligion().ApplyReligiousCombatImpact(
                                    ReligionTypes::NO_RELIGION, plotUnit->GetReligion().GetReligionType(),
                                    pkAttackerFormation->GetLocation(), pkAttackerFormation->GetOwner(), true);
                            }
                        }
                    }
                }
                Unit::Placement::CompleteMovement(pkAttacker->EditFormation());
                bCanRetreat = true;
            } else {
                const int pushbackStrMod = Context::Globals::GetParameters()->
                    COMBAT_PUSHBACK_STRENGTH_MODIFIER();
                const FixedPoint xAttackerStr(kResults.GetCombatStrength(MEMBER_ATTACKER));
                const FixedPoint xAttackerStrMod = FixedPoint(pushbackStrMod) +
                    FixedPoint(kResults.GetStrengthModifier(MEMBER_ATTACKER));
                const FixedPoint xDefenderStr(kResults.GetCombatStrength(MEMBER_DEFENDER));
                const FixedPoint xDefenderStrMod(kResults.GetStrengthModifier(MEMBER_DEFENDER));
                const FixedPoint xAdditionalDamage(Rules::Combat::Get().CalculateUnitVsUnitDamage(
                    xDefenderStr, xDefenderStrMod, xAttackerStr, xAttackerStrMod, false));
                const FixedPoint xModifiedDamage = xAdditionalDamage -
                    FixedPoint(kResults.GetDamageTo(MEMBER_DEFENDER));
                Unit::Manager::Edit().ChangeDamage(pkDefender, xModifiedDamage.Round(),
                    pkAttacker->GetOwner());
            }
        }
    }
    return bCanRetreat;
}

// Linux XP2 RVA 0x28cc560
bool Manager::TestAttackInto(const Unit::Instance* pkUnit, const Map::Plot::Instance* pkPlot) {
    if (pkPlot) {
        const int x = pkPlot->GetX();
        return TestAttackInto(pkUnit, x, pkPlot->GetY());
    }
    return false;
}

// Linux XP2 RVA 0x28c9d30
Unit::Instance* Manager::GetBestReligiousDefender(const PlotCoord& kLocation, PlayerTypes eDefendingPlayer,
        PlayerTypes eAttackingPlayer, const Unit::Instance* pkAttacker, uint uiOptions) {
    const uint layer = pkAttacker ? pkAttacker->GetLocationLayer() : 3;
    const auto& units = Map::GetInstance().GetUnits().GetUnits(kLocation, layer);
    return GetBestReligiousDefender(units, eDefendingPlayer, eAttackingPlayer, pkAttacker, uiOptions);
}

// Linux XP2 RVA 0x28ca910
void Manager::AwardPostCombatEffects(const Results& kResults) {
    Unit::Instance* pkVictor = nullptr;
    Unit::Instance* pkDefeated = nullptr;
    PlotCoord kVictorLocation;
    int iDefeatedStrength = -100;
    int iDefeatedReligiousStrength = -100;
    Unit::Instance* pkAttacker = nullptr;
    Unit::Instance* pkDefender = nullptr;
    switch (kResults.GetType()) {
    case CombatTypes::COMBAT_MELEE:
    case CombatTypes::COMBAT_RANGED:
        if (kResults.GetVersusType() == CombatVersusTypes::COMBAT_UNIT_VS_UNIT) {
            pkAttacker = kResults.GetUnit(MEMBER_ATTACKER);
            pkDefender = kResults.GetUnit(MEMBER_DEFENDER);
        }
        break;
    case CombatTypes::COMBAT_RELIGIOUS:
    case CombatTypes::COMBAT_AIR:
    case CombatTypes::COMBAT_BOMBARD:
        if (kResults.GetVersusType() == CombatVersusTypes::COMBAT_UNIT_VS_UNIT) {
            pkAttacker = kResults.GetUnit(MEMBER_ATTACKER);
            pkDefender = kResults.GetUnit(MEMBER_DEFENDER);
        }
        break;
    default:
        break;
    }

    if (pkAttacker != nullptr && pkDefender != nullptr) {
        if (pkAttacker->IsDead()) {
            pkVictor = pkDefender;
            pkDefeated = pkAttacker;
            kVictorLocation = pkVictor->GetLocation();
            iDefeatedStrength = pkDefeated->GetCombat(false);
            iDefeatedReligiousStrength =
                pkDefeated->GetReligion().GetReligiousStrength();
            Player::Instance& kPlayer = Context::Globals::GetPlayer(pkVictor->GetOwner());
            Player::Instance& kOtherPlayer = Context::Globals::GetPlayer(pkDefeated->GetOwner());

            const auto& kGreatPersonClassDefinitions =
                Definitions::GetGreatPersonClassDefinitions();
            for (auto it = kGreatPersonClassDefinitions.begin();
                    it != kGreatPersonClassDefinitions.end(); ++it) {
                const GreatPersonClassTypes eGreatPerson =
                    static_cast<GreatPersonClassTypes>((*it)->GetCollectionIndex());
                const int iAmount = kPlayer.GetGreatPeoplePoints().IsGreatPersonClassNoPoints(eGreatPerson)
                    ? 0 : pkVictor->GetBonusPointsPerKill(eGreatPerson);
                if (iAmount != 0) {
                    kPlayer.EditGreatPeoplePoints().ChangePointsTotal(
                        eGreatPerson, FixedPoint(iAmount));
                    const bool bVisible = Context::Globals::GetLocalPlayerVisibility()
                        .IsVisible(kVictorLocation);
                    if (bVisible) {
                        const char* szGreatPerson = (*it)->GetName();
                        Localization::String szString =
                            Localization::Lookup("LOC_KILL_GREATPERSON_BONUS");
                        szString << iAmount << szGreatPerson;
                        Reporting::Event::Send(0x45b517d6u,
                            pkVictor->GetComponentID(), kVictorLocation, szString);
                    }
                }

                int iPoints = pkVictor->GetBonusPointsPerKillStrength(eGreatPerson) *
                    iDefeatedStrength / 100;
                iPoints = Rules::Economic::Get().AdjustForGameSpeed(iPoints);
                if (iPoints > 0 &&
                    Game::GreatPeople::Get().CanEverEarnClass(pkVictor->GetOwner(),
                        eGreatPerson, true, nullptr) && pkVictor) {
                    if (kOtherPlayer.IsMajor() || kOtherPlayer.IsMinor()) {
                        kPlayer.EditGreatPeoplePoints().ChangePointsTotal(
                            eGreatPerson, FixedPoint(iPoints));
                        const bool bVisible = Context::Globals::GetLocalPlayerVisibility()
                            .IsVisible(kVictorLocation);
                        if (bVisible) {
                            const char* szGreatPerson = (*it)->GetName();
                            Localization::String szString =
                                Localization::Lookup("LOC_KILL_GREATPERSON_BONUS");
                            szString << iPoints << szGreatPerson;
                            Reporting::Event::Send(0x45b517d6u,
                                pkVictor->GetComponentID(), kVictorLocation, szString);
                        }
                    }
                }
            }

            const int iPostCombatHealAmount =
                pkVictor->GetCombatModifiers().GetPostCombatHeal();
            if (iPostCombatHealAmount > 0)
                pkVictor->ChangeDamage(-iPostCombatHealAmount);

            const Map::Plot::Instance* pkCombatPlot = pkVictor->GetPlot();
            if (pkCombatPlot) {
                auto* pkCity = City::CManager::EditCity(
                    pkCombatPlot->GetCityAttributes().GetOwningCity());
                if (pkCity) {
                    int iLoyaltyChange = 0;
                    if (pkCity->GetOwner() == pkVictor->GetOwner()) {
                        iLoyaltyChange = kPlayer.GetCulturalIdentity()
                            .GetPostCombatLocalLoyalty();
                    } else if (pkCity->GetOwner() == pkDefeated->GetOwner()) {
                        iLoyaltyChange = kPlayer.GetCulturalIdentity()
                            .GetPostCombatForeignLoyalty();
                    }
                    if (kOtherPlayer.GetEras().HasGoldenAge() == true && iLoyaltyChange != 0)
                        iLoyaltyChange += kPlayer.GetCulturalIdentity()
                            .GetAdditionalGoldenAgePostCombatLoyalty();
                    if (iLoyaltyChange != 0) {
                        pkCity->EditCulturalIdentity().ChangeLoyalty(
                            FixedPoint(iLoyaltyChange));
                        const bool bVisible = Context::Globals::GetLocalPlayerVisibility()
                            .IsVisible(kVictorLocation);
                        if (bVisible) {
                            Localization::String szString;
                            if (iLoyaltyChange > 0) {
                                szString = Localization::Lookup("LOC_POST_COMBAT_LOYALTY_PLUS");
                                szString << iLoyaltyChange;
                            } else {
                                szString = Localization::Lookup("LOC_POST_COMBAT_LOYALTY_MINUS");
                                szString << iLoyaltyChange;
                            }
                            Reporting::Event::Send(0x45b517d6u,
                                pkVictor->GetComponentID(), pkCity->GetLocation(), szString);
                        }
                    }
                }
            }
        } else if (pkDefender->IsDead()) {
            pkVictor = pkAttacker;
            pkDefeated = pkDefender;
            kVictorLocation = pkVictor->GetLocation();
            iDefeatedStrength = pkDefeated->GetCombat(false);
            iDefeatedReligiousStrength =
                pkDefeated->GetReligion().GetReligiousStrength();
            Player::Instance& kPlayer = Context::Globals::GetPlayer(pkVictor->GetOwner());
            Player::Instance& kOtherPlayer = Context::Globals::GetPlayer(pkDefeated->GetOwner());

            const auto& kGreatPersonClassDefinitions =
                Definitions::GetGreatPersonClassDefinitions();
            for (auto it = kGreatPersonClassDefinitions.begin();
                    it != kGreatPersonClassDefinitions.end(); ++it) {
                const GreatPersonClassTypes eGreatPerson =
                    static_cast<GreatPersonClassTypes>((*it)->GetCollectionIndex());
                Player::Instance& kPlayer = Context::Globals::GetPlayer(pkVictor->GetOwner());
                Player::Instance& kOtherPlayer = Context::Globals::GetPlayer(pkDefeated->GetOwner());
                const int iAmount = kPlayer.GetGreatPeoplePoints().IsGreatPersonClassNoPoints(eGreatPerson)
                    ? 0 : pkVictor->GetBonusPointsPerKill(eGreatPerson);
                auto* pkGame = Context::Globals::GetGame();
                if (iAmount > 0 && pkGame) {
                    if (Game::GreatPeople::Get().CanEverEarnClass(pkVictor->GetOwner(),
                            eGreatPerson, true, nullptr)) {
                        kPlayer.EditGreatPeoplePoints().ChangePointsTotal(
                            eGreatPerson, FixedPoint(iAmount));
                        const bool bVisible = Context::Globals::GetLocalPlayerVisibility()
                            .IsVisible(kVictorLocation);
                        if (bVisible) {
                            const char* szGreatPerson = (*it)->GetName();
                            Localization::String szString =
                                Localization::Lookup("LOC_KILL_GREATPERSON_BONUS");
                            szString << iAmount << szGreatPerson;
                            Reporting::Event::Send(0x45b517d6u,
                                pkVictor->GetComponentID(), kVictorLocation, szString);
                        }
                    }
                }

                int iPoints = pkVictor->GetBonusPointsPerKillStrength(eGreatPerson) *
                    iDefeatedStrength / 100;
                iPoints = Rules::Economic::Get().AdjustForGameSpeed(iPoints);
                if (iPoints > 0 &&
                    Game::GreatPeople::Get().CanEverEarnClass(pkVictor->GetOwner(),
                        eGreatPerson, true, nullptr)) {
                    if (kOtherPlayer.IsMajor() || kOtherPlayer.IsMinor()) {
                        kPlayer.EditGreatPeoplePoints().ChangePointsTotal(
                            eGreatPerson, FixedPoint(iPoints));
                        const bool bVisible = Context::Globals::GetLocalPlayerVisibility()
                            .IsVisible(kVictorLocation);
                        if (bVisible) {
                            const char* szGreatPerson = (*it)->GetName();
                            Localization::String szString =
                                Localization::Lookup("LOC_KILL_GREATPERSON_BONUS");
                            szString << iPoints << szGreatPerson;
                            // XP2 attributes this strength award to the defeated defender.
                            Reporting::Event::Send(0x45b517d6u,
                                pkDefender->GetComponentID(), kVictorLocation, szString);
                        }
                    }
                }
            }

            const int iPostCombatHealAmount =
                pkVictor->GetCombatModifiers().GetPostCombatHeal();
            if (iPostCombatHealAmount > 0)
                pkVictor->ChangeDamage(-iPostCombatHealAmount);

            const Map::Plot::Instance* pkCombatPlot = pkVictor->GetPlot();
            auto* pkCity = City::CManager::EditCity(
                pkCombatPlot->GetCityAttributes().GetOwningCity());
            if (pkCity) {
                int iLoyaltyChange = 0;
                if (pkCity->GetOwner() == pkVictor->GetOwner()) {
                    iLoyaltyChange = kPlayer.GetCulturalIdentity()
                        .GetPostCombatLocalLoyalty();
                } else if (pkCity->GetOwner() == pkDefeated->GetOwner()) {
                    iLoyaltyChange = kPlayer.GetCulturalIdentity()
                        .GetPostCombatForeignLoyalty();
                }
                if (kOtherPlayer.GetEras().HasGoldenAge() == true && iLoyaltyChange != 0)
                    iLoyaltyChange += kPlayer.GetCulturalIdentity()
                        .GetAdditionalGoldenAgePostCombatLoyalty();
                if (iLoyaltyChange != 0) {
                    pkCity->EditCulturalIdentity().ChangeLoyalty(
                        FixedPoint(iLoyaltyChange));
                    const bool bVisible = Context::Globals::GetLocalPlayerVisibility()
                        .IsVisible(kVictorLocation);
                    if (bVisible) {
                        Localization::String szString;
                        if (iLoyaltyChange > 0) {
                            szString = Localization::Lookup("LOC_POST_COMBAT_LOYALTY_PLUS");
                            szString << iLoyaltyChange;
                        } else {
                            szString = Localization::Lookup("LOC_POST_COMBAT_LOYALTY_MINUS");
                            szString << iLoyaltyChange;
                        }
                        Reporting::Event::Send(0x45b517d6u,
                            pkVictor->GetComponentID(), pkCity->GetLocation(), szString);
                    }
                }
            }
        }

        if (pkAttacker->IsDead() || pkDefender->IsDead()) {
            if (kResults.GetType() == CombatTypes::COMBAT_RELIGIOUS ||
                pkDefender->GetReligion().GetReligiousStrength() > 0 ||
                pkVictor->GetReligion().IsLandVictorySpread()) {
                Player::Instance& kPlayer = Context::Globals::GetPlayer(pkVictor->GetOwner());
                Player::Instance& kPlayerDefeated =
                    Context::Globals::GetPlayer(pkDefeated->GetOwner());
                if (kPlayerDefeated.IsMajor() || kPlayerDefeated.IsMinor()) {
                    ReligionTypes eVictorReligion = pkVictor->GetReligion().GetReligionType();
                    if (eVictorReligion == ReligionTypes::NO_RELIGION)
                        eVictorReligion = kPlayer.GetReligion().GetReligionTypeCreated();
                    if (eVictorReligion == ReligionTypes::NO_RELIGION)
                        eVictorReligion = kPlayer.GetReligion().GetReligionInMajorityOfCities();
                    kPlayer.EditReligion().ApplyReligiousCombatImpact(eVictorReligion,
                        pkDefeated->GetReligion().GetReligionType(), kVictorLocation,
                        pkVictor->GetOwner(), false);
                }
            }

            const Map::Plot::Instance* pkPlot =
                Context::Globals::GetMap()->GetPlot(kResults.GetLocation());
            auto* pInstance = Context::Globals::GetGame();
            auto* gameEffects = pInstance->GetGameEffects();
            auto& combatProposals = gameEffects->GetCombatProposals();
            GameEffects::ProposedCombat combat(pkAttacker, pkDefender, pkPlot, kResults.GetType());
            const uint handle = combatProposals.ProposeCombat(combat);
            const GameEffects::ProposedCombat* combatReference = combatProposals.GetCombatInfo(handle);
            if (combatReference) {
                const auto& kEras = Definitions::GetEraDefinitions();
                const int iVictorChronologyIndex = kEras.At(
                    static_cast<uint>(pkVictor->GetEra()))->GetChronologyIndex();
                const int iDefeatedChronologyIndex = kEras.At(
                    static_cast<uint>(pkDefeated->GetEra()))->GetChronologyIndex();
                for (const auto& postCombatYield : combatReference->GetPostCombatYields(pkVictor->GetOwner())) {
                    if (postCombatYield.m_bReligiousCombat) {
                        if (iDefeatedReligiousStrength > 0)
                            iDefeatedStrength = iDefeatedReligiousStrength;
                        else
                            iDefeatedStrength = -100;
                    }
                    if (postCombatYield.m_bOnlyWhenDefeatedEarlierEraUnit) {
                        if (iVictorChronologyIndex <= iDefeatedChronologyIndex)
                            continue;
                    }
                    const YieldTypes eYield = postCombatYield.m_eYield;
                    const int iPercentOfStrength = postCombatYield.m_iPercentDefeatedStrength;
                    int iAmount = iPercentOfStrength * iDefeatedStrength / 100;
                    iAmount = Rules::Economic::Get().AdjustForGameSpeed(iAmount);
                    if (iAmount > 0) {
                        Player::Instance& kPlayer =
                            Context::Globals::GetPlayer(pkVictor->GetOwner());
                        Localization::String szString;
                        if (eYield == YIELD_CULTURE) {
                            kPlayer.EditCulture().ChangeCurrentCulturalProgress(FixedPoint(iAmount));
                            szString = Localization::Lookup("LOC_KILL_CULTURE");
                            szString << iAmount;
                        } else if (eYield == YIELD_FAITH) {
                            kPlayer.EditReligion().ChangeFaithBalance(FixedPoint(iAmount));
                            szString = Localization::Lookup("LOC_KILL_FAITH");
                            szString << iAmount;
                        } else if (eYield == YIELD_GOLD) {
                            kPlayer.EditTreasury().ChangeGoldBalance(FixedPoint(iAmount));
                            szString = Localization::Lookup("LOC_KILL_GOLD");
                            szString << iAmount;
                        } else if (eYield == YIELD_SCIENCE) {
                            kPlayer.EditTechs().ChangeCurrentResearchProgress(FixedPoint(iAmount));
                            szString = Localization::Lookup("LOC_KILL_SCIENCE");
                            szString << iAmount;
                        }
                        const bool bVisible = Context::Globals::GetLocalPlayerVisibility()
                            .IsVisible(kVictorLocation);
                        if (bVisible)
                            Reporting::Event::Send(Reporting::Event::Type(0x45b517d6u,
                                    static_cast<uint>(eYield)),
                                pkVictor->GetComponentID(), kVictorLocation, szString);
                    }
                }
            }
            combatProposals.ForgetCombat(handle);
        }
    }

    CombatMemberTypes combatTypes[] = {
        MEMBER_ATTACKER, MEMBER_DEFENDER, MEMBER_INTERCEPTOR, MEMBER_ANTI_AIR
    };
    for (const CombatMemberTypes eCombatType : combatTypes) {
        const Combat::Member* pMember = kResults.GetCombatMember(eCombatType);
        if (pMember && pMember->IsUnit() && pMember->GetFlag(Member::FLAG_WOULD_HAVE_DIED)) {
            Unit::Instance* pUnit = Unit::CManager::EditUnit(pMember->GetUnitID());
            if (pUnit) {
                const PlotCoord iRetreatPlot = FindRetreatWhenKilledPlot(pUnit, false);
                if (iRetreatPlot.IsValid()) Unit::Placement::Set(pUnit, iRetreatPlot, 0, 0);
            }
        }
    }
}

// Linux XP2 RVA 0x28cbbe0
void Manager::ResolveCombat(Results& kResults) {
    const auto& visibility = Context::Globals::GetLocalPlayerVisibility();
    auto* pkAttacker = kResults.GetUnit(MEMBER_ATTACKER);
    if (pkAttacker)
        Reporting::Event::Send(0xc1300ee7u, pkAttacker->GetComponentID(),
            static_cast<int>(visibility.GetRevealedState(pkAttacker)));
    auto* pkDefender = kResults.GetUnit(MEMBER_DEFENDER);
    if (pkDefender)
        Reporting::Event::Send(0xc1300ee7u, pkDefender->GetComponentID(),
            static_cast<int>(visibility.GetRevealedState(pkDefender)));
    auto* pkInterceptor = kResults.GetUnit(MEMBER_INTERCEPTOR);
    if (pkInterceptor)
        Reporting::Event::Send(0xc1300ee7u, pkInterceptor->GetComponentID(),
            static_cast<int>(visibility.GetRevealedState(pkInterceptor)));

    auto* pkAttackingDistrict = kResults.GetDistrict(MEMBER_ATTACKER);
    // Both district lookups in XP2 pass MEMBER_ATTACKER (0x28cbcf8 and 0x28cbd07).
    auto* pkDefendingDistrict = kResults.GetDistrict(MEMBER_ATTACKER);
    uint uiParentEventID = 0;
    bool bVisualize = false;
    if (visibility.IsVisible(kResults.GetLocation())) {
        bVisualize = true;
    } else {
        if (kResults.GetUnit(MEMBER_ATTACKER) &&
            visibility.IsVisible(kResults.GetUnit(MEMBER_ATTACKER)->GetLocation()))
            bVisualize = true;
        else if (kResults.GetUnit(MEMBER_DEFENDER) &&
                 visibility.IsVisible(kResults.GetUnit(MEMBER_DEFENDER)->GetLocation()))
            bVisualize = true;
        if (kResults.GetType() == CombatTypes::COMBAT_ICBM && !pkAttacker) {
            auto* pkDistrict = kResults.GetDistrict(MEMBER_ATTACKER);
            if (pkDistrict && visibility.IsVisible(pkDistrict->GetLocation())) {
                bVisualize = true;
            }
        }
    }
    kResults.SetVisualizeCombat(bVisualize);
    kResults.SetAttackerAdvancedVisualization(bVisualize);

    Data::TypedVariantMap report;
    kResults.Write(report);
    uiParentEventID = Reporting::Event::Send(0x8256dbe1u, report);
    switch (kResults.GetType()) {
    case CombatTypes::COMBAT_MELEE:
        ResolveMeleeCombat(kResults, uiParentEventID);
        break;
    case CombatTypes::COMBAT_RANGED:
        ResolveRangedCombat(kResults, uiParentEventID);
        break;
    case CombatTypes::COMBAT_BOMBARD:
        ResolveRangedCombat(kResults, uiParentEventID);
        break;
    case CombatTypes::COMBAT_AIR:
        ResolveAirCombat(kResults, uiParentEventID);
        break;
    case CombatTypes::COMBAT_ICBM:
        ResolveICBMCombat(kResults, uiParentEventID);
        break;
    case CombatTypes::COMBAT_RELIGIOUS:
        ResolveReligiousCombat(kResults, uiParentEventID);
        break;
    default:
        break;
    }

    if (pkAttacker) {
        pkAttacker->ChangeAttacksRemaining(-1);
        if (!pkAttacker->GetCanMoveAfterAttacking()) {
            if (pkAttacker->GetAttacksRemaining() <= 0) {
                pkAttacker->EditFormation()->FinishMoves();
            }
            pkAttacker->EditFormation()->SyncMovesRemaining();
        }
        if (pkAttacker->GetCombatModifiers().CanForceRetreat()) {
            if (pkDefender) TryForcedRetreat(pkAttacker, pkDefender, kResults, uiParentEventID);
        }
    }
    AwardPostCombatEffects(kResults);
    ApplyWarWeariness(kResults);

    if (pkDefender && pkDefender->GetActivityType() == UnitActivityTypes::ACTIVITY_SENTRY) {
        Unit::Operations::Manager::Edit().Clear(pkDefender);
        Unit::Operations::Manager::Edit().SetActivityType(pkDefender, UnitActivityTypes::ACTIVITY_AWAKE);
    }

    auto* log = Context::Globals::GetLogging()->GetLogFile(COMBAT_LOGGING);
    if (log && log->IsEnabled()) {
        if (kResults.GetCombatMember(MEMBER_ATTACKER) &&
            kResults.GetCombatMember(MEMBER_DEFENDER)) {
            const char* attackerName = nullptr;
            const char* defenderName = nullptr;
            if (pkAttacker) attackerName = pkAttacker->GetDefinition()->GetTypeName();
            if (pkDefender) defenderName = pkDefender->GetDefinition()->GetTypeName();
            if (pkAttackingDistrict) attackerName = pkAttackingDistrict->GetDefinition()->GetTypeName();
            if (pkDefendingDistrict) defenderName = pkDefendingDistrict->GetDefinition()->GetTypeName();
            Player::ComponentID attackerId = kResults.GetCombatMember(MEMBER_ATTACKER)->GetID();
            Player::ComponentID defenderId = kResults.GetCombatMember(MEMBER_DEFENDER)->GetID();
            log->Message("%d, %d, %d, %d:%d, %d:%d, %s, %s, %d, %d, %d, %d, %d, %d",
                Context::Globals::GetGame()->GetCurrentGameTurn(),
                static_cast<int>(attackerId.GetPlayer()), static_cast<int>(defenderId.GetPlayer()),
                static_cast<int>(attackerId.GetType()), static_cast<int>(defenderId.GetType()),
                static_cast<int>(attackerId.GetID()), static_cast<int>(defenderId.GetID()),
                attackerName ? attackerName : "UNKNOWN", defenderName ? defenderName : "UNKNOWN",
                kResults.GetCombatMember(MEMBER_ATTACKER)->GetCombatStrength(),
                kResults.GetCombatMember(MEMBER_DEFENDER)->GetCombatStrength(),
                kResults.GetCombatMember(MEMBER_ATTACKER)->GetStrengthModifier(),
                kResults.GetCombatMember(MEMBER_DEFENDER)->GetStrengthModifier(),
                kResults.GetDamageTo(MEMBER_ATTACKER), kResults.GetDamageTo(MEMBER_DEFENDER));
        }
    }
    Game::Stats::Edit().OnCombatOccuredBeforeSignal(kResults);
    Context::Globals::GetGame()->GetSignals().OnCombatOccurred.Dispatch(kResults);
    if (pkAttacker && pkDefender)
        Context::Globals::GetPlayer(pkDefender->GetOwner()).GetSignals().OnUnitDamagedBy.Dispatch(pkAttacker);
}

// Linux XP2 RVA 0x28c9e70
Unit::Instance* Manager::GetBestDefender(const PlotCoord& kLocation, PlayerTypes eDefendingPlayer,
        PlayerTypes eAttackingPlayer, const Unit::Instance* pkAttackingUnit, uint uiOptions) {
    const auto* map = Context::Globals::GetMap();
    bool canBypassCombatUnits = false;
    uint layer = 0;
    if (pkAttackingUnit) {
        canBypassCombatUnits = pkAttackingUnit->GetCombatModifiers().CanBypassCombatUnits();
        layer = pkAttackingUnit->GetLocationLayer();
    }
    const auto& units = map->GetUnits().GetUnits(kLocation, layer);
    const auto* visibility = eAttackingPlayer == PlayerTypes::NO_PLAYER
        ? nullptr : &Context::Globals::GetPlayerVisibility(eAttackingPlayer);
    Unit::Instance* best = nullptr;
    for (auto it = units.begin(); it != units.end(); ++it) {
        auto* unit = Unit::CManager::EditUnit(*it);
        if (!unit || unit->IsDelayedDeath()) continue;
        if (eDefendingPlayer != PlayerTypes::NO_PLAYER && unit->GetOwner() != eDefendingPlayer) continue;
        if (unit->GetOwner() == eAttackingPlayer) continue;
        if (eAttackingPlayer != PlayerTypes::NO_PLAYER && (uiOptions & MUST_BE_AT_WAR) &&
            !IsEnemy(unit->GetOwner(), eAttackingPlayer)) continue;
        if (((uiOptions & CAN_BE_NON_COMBAT) || ((uiOptions & BYPASS_COMBAT_UNIT) && canBypassCombatUnits) &&
             !unit->IsCombat()) && unit != pkAttackingUnit) {
            if (visibility && !IsUnitVisible(eAttackingPlayer, unit, uiOptions)) continue;
            if ((uiOptions & MUST_BE_ABLE_TO_MOVE) && (!unit->CanMove() || unit->IsCargo())) continue;
            if ((uiOptions & MUST_NOT_BE_AIR_UNIT) && unit->GetDomain() == DomainTypes::DOMAIN_AIR) continue;
            if (pkAttackingUnit) {
                if (pkAttackingUnit->GetReligion().GetReligiousStrength() > 0 &&
                    unit->GetReligion().GetReligiousStrength() > 0) return unit;
                if ((uiOptions & BYPASS_COMBAT_UNIT) && canBypassCombatUnits &&
                    (unit->GetFormationClass() == FormationClassTypes::FORMATION_CLASS_SUPPORT ||
                     (unit->IsEmbarked() && !unit->GetCombatModifiers().CanFightWhileEmbarked()))) return unit;
            }
            if (Rules::Combat::Get().IsBetterDefenderThan(unit, best, pkAttackingUnit)) best = unit;
        }
    }
    return best;
}

// Linux XP2 RVA 0x28cc7e0
Unit::Instance* Manager::GetBestDefender(const PlotCoord& kLocation, PlayerTypes eDefendingPlayer,
        const District::Instance* pkAttackingDistrict, uint uiOptions) {
    const auto* map = Context::Globals::GetMap();
    const auto& units = map->GetUnits().GetUnits(kLocation, uint{0});
    PlayerTypes attackingPlayer = PlayerTypes::NO_PLAYER;
    const Map::Player::Visibility::Instance* visibility = nullptr;
    bool skipWarCheck = true;
    if (pkAttackingDistrict) {
        attackingPlayer = pkAttackingDistrict->GetOwner();
        if (attackingPlayer != PlayerTypes::NO_PLAYER) {
            visibility = &Context::Globals::GetPlayerVisibility(attackingPlayer);
            skipWarCheck = false;
        }
    }
    Unit::Instance* best = nullptr;
    for (auto it = units.begin(); it != units.end(); ++it) {
        auto* unit = Unit::CManager::EditUnit(*it);
        if (!unit || unit->IsDelayedDeath()) continue;
        if (eDefendingPlayer != PlayerTypes::NO_PLAYER && unit->GetOwner() != eDefendingPlayer) continue;
        if (unit->GetOwner() == attackingPlayer) continue;
        if ((uiOptions & MUST_BE_AT_WAR) && !skipWarCheck && !IsEnemy(unit->GetOwner(), attackingPlayer)) continue;
        if (!(uiOptions & CAN_BE_NON_COMBAT) && !unit->IsCombat()) continue;
        if (visibility && !visibility->IsVisible(unit)) continue;
        if ((uiOptions & MUST_BE_ABLE_TO_MOVE) && (!unit->CanMove() || unit->IsCargo())) continue;
        if (Rules::Combat::Get().IsBetterDefenderThan(unit, best, pkAttackingDistrict)) best = unit;
    }
    return best;
}

// Linux XP2 RVA 0x28cd470
Unit::Instance* Manager::GetBestInterceptor(const PlotCoord& kLocation, const Unit::Instance* pkDefender,
        PlayerTypes eDefendingPlayer, PlayerTypes eAttackingPlayer, const Unit::Instance* pkAttacker,
        uint uiOptions) {
    const auto* map = Context::Globals::GetMap();
    const uint layer = pkAttacker ? pkAttacker->GetLocationLayer() : 0;
    const auto& units = map->GetUnits().GetUnits(kLocation, layer);
    const auto* visibility = eAttackingPlayer != PlayerTypes::NO_PLAYER && (uiOptions & USE_ATTACKER_VISIBLITY)
        ? &Context::Globals::GetPlayerVisibility(eAttackingPlayer) : nullptr;
    Unit::Instance* best = nullptr;
    for (auto it = units.begin(); it != units.end(); ++it) {
        auto* unit = Unit::CManager::EditUnit(*it);
        if (!unit || unit->IsDelayedDeath()) continue;
        if (unit->GetOwner() == eAttackingPlayer) continue;
        if (unit->GetDomain() != DomainTypes::DOMAIN_AIR) continue;
        if (unit->GetActivityType() != UnitActivityTypes::ACTIVITY_INTERCEPT) continue;
        if (eDefendingPlayer != PlayerTypes::NO_PLAYER && unit->GetOwner() != eDefendingPlayer) continue;
        if (eAttackingPlayer != PlayerTypes::NO_PLAYER && (uiOptions & MUST_BE_AT_WAR) &&
            !IsEnemy(unit->GetOwner(), eAttackingPlayer)) continue;
        if ((!(uiOptions & CAN_BE_NON_COMBAT) && !unit->IsCombat()) || unit == pkAttacker) continue;
        if (visibility && !visibility->IsVisible(unit)) continue;
        if ((uiOptions & MUST_BE_ABLE_TO_MOVE) && (!unit->CanMove() || unit->IsCargo())) continue;
        if (Rules::Combat::Get().IsBetterInterceptorThan(unit, best, pkAttacker) && pkDefender != unit)
            best = unit;
    }
    if (best) return best;
    for (int direction = 0; direction < 6; ++direction) {
        const auto& adjacentUnits = map->GetUnits().GetUnits(
            map->GetAdjacentPlotLocation(kLocation, static_cast<DirectionTypes>(direction)), layer);
        for (auto it = adjacentUnits.begin(); it != adjacentUnits.end(); ++it) {
            auto* unit = Unit::CManager::EditUnit(*it);
            if (!unit || unit->IsDelayedDeath()) continue;
            if (unit->GetOwner() == eAttackingPlayer) continue;
            if (unit->GetDomain() != DomainTypes::DOMAIN_AIR) continue;
            if (unit->GetActivityType() != UnitActivityTypes::ACTIVITY_INTERCEPT) continue;
            if (eDefendingPlayer != PlayerTypes::NO_PLAYER && unit->GetOwner() != eDefendingPlayer) continue;
            if (eAttackingPlayer != PlayerTypes::NO_PLAYER && (uiOptions & MUST_BE_AT_WAR) &&
                !IsEnemy(unit->GetOwner(), eAttackingPlayer)) continue;
            if ((!(uiOptions & CAN_BE_NON_COMBAT) && !unit->IsCombat()) || unit == pkAttacker) continue;
            if (visibility && !visibility->IsVisible(unit)) continue;
            if ((uiOptions & MUST_BE_ABLE_TO_MOVE) && (!unit->CanMove() || unit->IsCargo())) continue;
            if (Rules::Combat::Get().IsBetterInterceptorThan(unit, best, pkAttacker) && pkDefender != unit)
                best = unit;
        }
    }
    return best;
}

// Linux XP2 RVA 0x28cf430
PlotCoord Manager::FindRetreatWhenKilledPlot(const Unit::Instance* pkUnit, bool bExclusionTest) {
    const auto* map = Context::Globals::GetMap();
    if (!pkUnit || !map) return PlotCoord();
    if (!pkUnit->GetPlot()) return PlotCoord();
    const auto* player = Player::Manager::Get().GetValidPlayer(pkUnit->GetOwner());
    const auto& retreatDefinitions = Definitions::GetUnitRetreat_XP1Definitions();
    const auto& buildingDefinitions = Definitions::GetBuildingDefinitions();
    const auto& improvementDefinitions = Definitions::GetImprovementDefinitions();
    const auto& unitDefinitions = Definitions::GetUnitDefinitions();
    const auto* unitDefinition = unitDefinitions.At(static_cast<uint>(pkUnit->GetType()));
    if (!player || !unitDefinition) return PlotCoord();

    const PlotCoord origin = pkUnit->GetPlot()->GetLocation();
    PlotCoord best;
    int nearestDistance = INT_MAX;
    for (const auto* retreat : retreatDefinitions) {
        if (retreat->GetUnitTypeHash() != unitDefinition->GetTypeHash()) continue;
        if (retreat->GetBuildingType()) {
            const auto buildingIndex = buildingDefinitions.FindIndex(retreat->GetBuildingTypeHash());
            if (buildingIndex != static_cast<uint>(-1)) {
                const auto building = static_cast<BuildingTypes>(buildingIndex);
                for (const auto& city : player->GetCities()) {
                    if (!city.GetBuildings().HasBuilding(building)) continue;
                    const auto* plot = map->GetPlot(city.GetBuildings().GetBuildingLocation(building));
                    if (plot->GetLocation() != origin &&
                        Unit::Placement::IsValidLocation(pkUnit, plot->GetLocation(), 8, nullptr,
                            INT_MAX, {}) == 1) {
                        if (bExclusionTest) return plot->GetLocation();
                        const int distance = map->GetPlotDistance(plot->GetLocation(), origin);
                        if (distance < nearestDistance) {
                            nearestDistance = distance;
                            best = plot->GetLocation();
                        }
                    }
                }
            }
        }
        if (retreat->GetImprovementType()) {
            const auto improvementIndex = improvementDefinitions.FindIndex(retreat->GetImprovementTypeHash());
            if (improvementIndex == static_cast<uint>(-1)) continue;
            const auto improvement = static_cast<ImprovementTypes>(improvementIndex);
            for (const int& plotIndex : player->GetImprovements().GetImprovementPlots()) {
                const auto* plot = map->GetPlot(plotIndex);
                if (plot && plot->GetLocation() != origin &&
                    plot->GetImprovementType() == improvement && !plot->IsImprovementPillaged() &&
                    Unit::Placement::IsValidLocation(pkUnit, plot->GetLocation(), 8, nullptr,
                        INT_MAX, {}) == 1) {
                    if (bExclusionTest) return plot->GetLocation();
                    const int distance = map->GetPlotDistance(plot->GetLocation(), origin);
                    if (distance < nearestDistance) {
                        nearestDistance = distance;
                        best = plot->GetLocation();
                    }
                }
            }
        }
    }
    if (!best.IsValid()) return PlotCoord();
    return best;
}

// Linux XP2 RVA 0x28cd390
CombatTypes Manager::GetCombatTypeFromMembers(Results& kCombatResults) {
    if (auto* attacker = kCombatResults.GetUnit(MEMBER_ATTACKER)) {
        if (attacker->GetDomain() == DomainTypes::DOMAIN_AIR) return CombatTypes::COMBAT_AIR;
        if (kCombatResults.GetWMDType() != WMDTypes::NO_WMD) return CombatTypes::COMBAT_ICBM;
        if (auto* unit = kCombatResults.GetUnit(MEMBER_DEFENDER)) return GetCombatType(attacker, unit);
        if (auto* district = kCombatResults.GetDistrict(MEMBER_DEFENDER)) return GetCombatType(attacker, district);
    } else if (auto* district = kCombatResults.GetDistrict(MEMBER_ATTACKER)) {
        if (kCombatResults.GetWMDType() != WMDTypes::NO_WMD) return CombatTypes::COMBAT_ICBM;
        return GetCombatType(district, kCombatResults.GetUnit(MEMBER_DEFENDER));
    }
    return CombatTypes::NO_COMBAT;
}

// Linux XP2 RVA 0x28cf1a0
void Manager::SetCombatTypeFromMembers(Results* pkCombatResults) {
    if (pkCombatResults) pkCombatResults->SetType(GetCombatTypeFromMembers(*pkCombatResults));
}

// Linux XP2 RVA 0x28cf1c0
bool Manager::GenerateMeleeCombatResults(Results* pkCombatResults, bool bUseAverageDamage, bool bAbridgedResults) {
    if (!pkCombatResults) return false;
    switch (pkCombatResults->GetVersusType()) {
    case CombatVersusTypes::COMBAT_UNIT_VS_UNIT:
        return GenerateMeleeUnitVsUnitCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
    case CombatVersusTypes::COMBAT_UNIT_VS_DISTRICT:
        return GenerateMeleeUnitVsDistrictCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
    default: return false;
    }
}

// Linux XP2 RVA 0x28d5540
void Manager::ResolveMeleeCombat(const Results& kResults, uint uiParentEventID) {
    switch (kResults.GetVersusType()) {
    case CombatVersusTypes::COMBAT_UNIT_VS_UNIT:
        ResolveMeleeUnitVsUnitCombat(kResults, uiParentEventID);
        return;
    case CombatVersusTypes::COMBAT_UNIT_VS_DISTRICT:
        ResolveMeleeUnitVsDistrictCombat(kResults, uiParentEventID);
        return;
    default: return;
    }
}

// Linux XP2 RVA 0x28cf220
bool Manager::GenerateRangedCombatResults(Results* pkCombatResults, bool bUseAverageDamage, bool bAbridgedResults) {
    if (!pkCombatResults) return false;
    switch (pkCombatResults->GetVersusType()) {
    case CombatVersusTypes::COMBAT_UNIT_VS_UNIT:
        return GenerateRangedUnitVsUnitCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
    case CombatVersusTypes::COMBAT_UNIT_VS_DISTRICT:
        return GenerateRangedUnitVsDistrictCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
    case CombatVersusTypes::COMBAT_DISTRICT_VS_UNIT:
        GenerateRangedDistrictVsUnitCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
        return true;
    default: return false;
    }
}

// Linux XP2 RVA 0x28d5590
void Manager::ResolveRangedCombat(const Results& kResults, uint uiParentEventID) {
    switch (kResults.GetVersusType()) {
    case CombatVersusTypes::COMBAT_UNIT_VS_UNIT:
        ResolveRangedUnitVsUnitCombat(kResults, uiParentEventID);
        return;
    case CombatVersusTypes::COMBAT_UNIT_VS_DISTRICT:
        ResolveRangedUnitVsDistrictCombat(kResults, uiParentEventID);
        return;
    case CombatVersusTypes::COMBAT_DISTRICT_VS_UNIT:
        ResolveRangedDistrictVsUnitCombat(kResults, uiParentEventID);
        return;
    default: return;
    }
}

// Linux XP2 RVA 0x28cf290
bool Manager::GenerateBombardCombatResults(Results* pkCombatResults, bool bUseAverageDamage, bool bAbridgedResults) {
    if (!pkCombatResults) return false;
    switch (pkCombatResults->GetVersusType()) {
    case CombatVersusTypes::COMBAT_UNIT_VS_UNIT:
        return GenerateBombardUnitVsUnitCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
    case CombatVersusTypes::COMBAT_UNIT_VS_DISTRICT:
        return GenerateBombardUnitVsDistrictCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
    default: return false;
    }
}

// Linux XP2 RVA 0x28cf2f0
bool Manager::GenerateAirCombatResults(Results* pkCombatResults, bool bUseAverageDamage, bool bAbridgedResults) {
    if (!pkCombatResults) return false;
    switch (pkCombatResults->GetWMDType() != WMDTypes::NO_WMD
            ? CombatVersusTypes::COMBAT_UNIT_VS_LOCATION : pkCombatResults->GetVersusType()) {
    case CombatVersusTypes::COMBAT_UNIT_VS_UNIT:
        return GenerateAirUnitVsUnitCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
    case CombatVersusTypes::COMBAT_UNIT_VS_DISTRICT:
        return GenerateAirUnitVsDistrictCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
    case CombatVersusTypes::COMBAT_UNIT_VS_LOCATION:
        GenerateAirUnitVsLocationCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
        return true;
    default: return false;
    }
}

// Linux XP2 RVA 0x28d9280
void Manager::ResolveRangedUnitVsDistrictCombat(const Results& kResults, uint uiParentEventID) {
    Unit::Instance* pkAttacker = kResults.GetUnit(CombatMemberTypes::MEMBER_ATTACKER);
    District::Instance* pkDefender = kResults.GetDistrict(CombatMemberTypes::MEMBER_DEFENDER);
    const Map::Plot::Instance* pkTargetPlot = Context::Globals::GetMap()->GetPlot(kResults.GetLocation());
    if (!pkTargetPlot && pkDefender)
        pkTargetPlot = Context::Globals::GetMap()->GetPlot(pkDefender->GetLocation());
    if (!pkAttacker || !pkDefender || !pkTargetPlot) return;

    const uint uiEventID = uiParentEventID;
    const int iDamageToDistrict = kResults.GetDamageTo(CombatMemberTypes::MEMBER_DEFENDER);
    const int iDamageToDistrictDefenses = kResults.GetDefenseDamageTo(CombatMemberTypes::MEMBER_DEFENDER);
    const int iDamageToAttacker = kResults.GetDamageTo(CombatMemberTypes::MEMBER_ATTACKER);
    const DefenseTypes eDefenseType = kResults.GetDefenseType();
    (void)iDamageToAttacker;
    (void)eDefenseType;

    Localization::String szString;
    if (iDamageToDistrictDefenses > 0 &&
        pkDefender->GetCity()->GetCombat().GetOuterDefenseHitPoints() > 0) {
        City::Manager::ChangeDamage(pkDefender, iDamageToDistrictDefenses,
            DefenseTypes::DISTRICT_DEFENSE_OUTER, pkAttacker->GetOwner());
        City::Manager::ChangeDamage(pkDefender, iDamageToDistrict,
            DefenseTypes::DISTRICT_DEFENSE_GARRISON, pkAttacker->GetOwner());

        {
            szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_ATTACKED_ENEMY_DISTRICT_DEFENSES");
        }
        szString << Unit::CManager::GetTypeName(pkAttacker)
            << City::CManager::GetTypeName(pkDefender)
            << iDamageToDistrict << iDamageToDistrictDefenses;
        Reporting::Status::Send(uiEventID, pkAttacker->GetOwner(), szString);

        {
            szString = Localization::Lookup("LOC_COMBAT_YOUR_DISTRICT_DEFENSE_WAS_ATTACKED_BY_ENEMY");
        }
        szString << City::CManager::GetTypeName(pkDefender)
            << Unit::CManager::GetTypeName(pkAttacker)
            << iDamageToDistrict << iDamageToDistrictDefenses;
        Reporting::Status::Send(uiEventID, pkDefender->GetOwner(), szString);
    } else {
        City::Manager::ChangeDamage(pkDefender, iDamageToDistrict,
            DefenseTypes::DISTRICT_DEFENSE_GARRISON, pkAttacker->GetOwner());

        {
            szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_ATTACKED_ENEMY_DISTRICT");
        }
        szString << Unit::CManager::GetTypeName(pkAttacker)
            << City::CManager::GetTypeName(pkDefender) << iDamageToDistrict;
        Reporting::Status::Send(uiEventID, pkAttacker->GetOwner(), szString);

        {
            szString = Localization::Lookup("LOC_COMBAT_YOUR_DISTRICT_WAS_ATTACKED_BY_ENEMY");
        }
        szString << City::CManager::GetTypeName(pkDefender)
            << Unit::CManager::GetTypeName(pkAttacker) << iDamageToDistrict;
        Reporting::Status::Send(uiEventID, pkDefender->GetOwner(), szString);
    }

    pkAttacker->EditExperience().ChangeExperience(
        kResults.GetExperience(CombatMemberTypes::MEMBER_ATTACKER));
    AwardJointWarExperience(pkAttacker->GetOwner(), pkDefender->GetOwner(),
        kResults.GetLocation(), kResults.GetExperience(CombatMemberTypes::MEMBER_ATTACKER));
    Unit::Operations::Manager::Edit().Clear(pkAttacker);
    pkAttacker->SetEligibleToHeal(pkAttacker->GetHealthModifiers().CanHealAfterAction());
}

// Linux XP2 RVA 0x28d96d0
void Manager::ResolveRangedDistrictVsUnitCombat(const Results& kResults, uint uiParentEventID) {
    District::Instance* pkAttacker = kResults.GetDistrict(CombatMemberTypes::MEMBER_ATTACKER);
    Unit::Instance* pkDefender = kResults.GetUnit(CombatMemberTypes::MEMBER_DEFENDER);
    const Map::Plot::Instance* pkTargetPlot = Context::Globals::GetMap()->GetPlot(kResults.GetLocation());
    if (!pkTargetPlot && pkDefender)
        pkTargetPlot = Context::Globals::GetMap()->GetPlot(pkDefender->GetLocation());
    if (pkAttacker && pkDefender && pkTargetPlot) {
        pkAttacker->ChangeRemainingAttackCount(-1);
        int iDamageToDefender = kResults.GetDamageTo(CombatMemberTypes::MEMBER_DEFENDER);
        int iDamageToAttacker = kResults.GetDamageTo(CombatMemberTypes::MEMBER_ATTACKER);
        Unit::Manager::Edit().ChangeDamage(pkDefender, iDamageToDefender, pkAttacker->GetOwner());
        pkDefender->EditExperience().ChangeExperience(kResults.GetExperience(CombatMemberTypes::MEMBER_DEFENDER));
        AwardJointWarExperience(pkDefender->GetOwner(), pkAttacker->GetOwner(), kResults.GetLocation(),
            kResults.GetExperience(CombatMemberTypes::MEMBER_DEFENDER));

        if (pkDefender->IsDead()) {
            const RelicSource eRelicSource = pkDefender->GetReligion().IsRelicUponDeath();
            if (eRelicSource == RelicSource::RELIC_SOURCE_GOVERNOR)
                Context::Globals::EditPlayer(pkDefender->GetOwner()).EditReligion().CreateRelic(
                    pkDefender->GetLocation(), eRelicSource);
            Reporting::Event::Send(0x754cbd1bu,
                pkDefender->GetComponentID(), pkAttacker->GetComponentID());
            Localization::String szString;
            szString = Localization::Lookup("LOC_COMBAT_YOUR_DISTRICT_DESTROYED_ENEMY");
            szString << City::CManager::GetName(pkAttacker->GetCity())
                     << Unit::CManager::GetTypeName(pkDefender) << iDamageToAttacker;
            Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);

            szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DIED_DEFENDING");
            szString << Unit::CManager::GetOwnerCivilizationAdjective(pkDefender) << Unit::CManager::GetTypeName(pkDefender);
            szString << City::CManager::GetOwnerCivilizationAdjective(pkAttacker) << City::CManager::GetTypeName(pkAttacker);
            szString << iDamageToAttacker;
            Reporting::Status::Send(uiParentEventID, pkDefender->GetOwner(), szString);
            SendUnitDeathNotification(pkDefender, nullptr, kResults.GetLocation(), szString);
        } else {
            Localization::String szString;
            szString = Localization::Lookup("LOC_COMBAT_YOUR_DISTRICT_BOMBARDED_ENEMY");
            szString << City::CManager::GetName(pkAttacker->GetCity())
                     << Unit::CManager::GetTypeName(pkDefender) << iDamageToDefender;
            Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);

            szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_WAS_BOMBARDED_BY_ENEMY_DISTRICT");
            szString << Unit::CManager::GetTypeName(pkDefender)
                     << City::CManager::GetTypeName(pkAttacker) << iDamageToDefender;
            Reporting::Status::Send(uiParentEventID, pkDefender->GetOwner(), szString);

            if (Context::Globals::GetConfiguration()->IsAnyMultiplayer()) {
                Localization::String szMessage = Localization::Lookup("LOC_NOTIFICATION_UNIT_ATTACKED_MESSAGE");
                Localization::String szSummary = Localization::Lookup("LOC_NOTIFICATION_UNIT_ATTACKED_SUMMARY");
                szSummary << Unit::CManager::GetTypeName(pkDefender)
                          << Context::Globals::GetPlayer(pkAttacker->GetOwner()).GetCivilizationDescription();
                Reporting::Notification::Send(pkDefender->GetOwner(),
                    0x1ed7d191u, pkDefender->GetLocation(),
                    szMessage, szSummary);
            }
        }

        Unit::Operations::Manager::Edit().Clear(pkDefender);
        Reporting::Event::Send(Reporting::Event::Type(0x47261a7du, 0x599feed4u),
            pkAttacker->GetComponentID());
    }
}

// Linux XP2 RVA 0x28d89a0
void Manager::ResolveRangedUnitVsUnitCombat(const Results& kResults, uint uiParentEventID) {
    Unit::Instance* pkAttacker = kResults.GetUnit(CombatMemberTypes::MEMBER_ATTACKER);
    Unit::Instance* pkDefender = kResults.GetUnit(CombatMemberTypes::MEMBER_DEFENDER);
    const Map::Plot::Instance* pkTargetPlot = Context::Globals::GetMap()->GetPlot(kResults.GetLocation());
    if (!pkTargetPlot && pkDefender)
        pkTargetPlot = Context::Globals::GetMap()->GetPlot(pkDefender->GetLocation());
    if (!pkAttacker || !pkDefender || !pkTargetPlot) return;

    const int iDamageToDefender = kResults.GetDamageTo(CombatMemberTypes::MEMBER_DEFENDER);
    const int iDamageToAttacker = kResults.GetDamageTo(CombatMemberTypes::MEMBER_ATTACKER);
    Unit::Manager::Edit().ChangeDamage(pkDefender, iDamageToDefender, pkAttacker->GetOwner());
    pkAttacker->EditExperience().ChangeExperience(
        kResults.GetExperience(CombatMemberTypes::MEMBER_ATTACKER));
    pkDefender->EditExperience().ChangeExperience(
        kResults.GetExperience(CombatMemberTypes::MEMBER_DEFENDER));
    AwardJointWarExperience(pkDefender->GetOwner(), pkAttacker->GetOwner(),
        kResults.GetLocation(), kResults.GetExperience(CombatMemberTypes::MEMBER_DEFENDER));
    AwardJointWarExperience(pkAttacker->GetOwner(), pkDefender->GetOwner(),
        kResults.GetLocation(), kResults.GetExperience(CombatMemberTypes::MEMBER_ATTACKER));

    if (pkDefender->IsDead()) {
        Game::Instance* pInstance = Context::Globals::GetGame();
        GameEffects::Instance* gameEffects = pInstance->GetGameEffects();
        GameEffects::CombatProposals& combatProposals = gameEffects->GetCombatProposals();
        GameEffects::ProposedCombat combat(pkAttacker, pkDefender, pkTargetPlot,
            CombatTypes::COMBAT_MELEE);
        const uint handle = combatProposals.ProposeCombat(combat);
        const GameEffects::ProposedCombat* combatReference = combatProposals.GetCombatInfo(handle);
        const bool bCanCaptureCombatUnits = combatReference->CanCaptureCombatUnits();
        bool bUnitCaptured = false;
        if (bCanCaptureCombatUnits && pkDefender->GetDomain() == pkAttacker->GetDomain()) {
            if (TryCaptureUnit(pkDefender, pkAttacker, pkTargetPlot->GetLocation(),
                    combatReference->GetCaptureUnitType(), bCanCaptureCombatUnits,
                    Player::CityID()) ==
                    CaptureResultTypes::CAPTURE_RESULT_CAPTURED) {
                bUnitCaptured = true;
                Localization::String szString;
                szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_CAPTURED_ENEMY_UNIT");
                szString << Unit::CManager::GetTypeName(pkAttacker)
                    << Unit::CManager::GetTypeName(pkDefender);
                Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);

                szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_WAS_CAPTURED_BY_ENEMY_UNIT");
                szString << Unit::CManager::GetTypeName(pkDefender)
                    << Unit::CManager::GetTypeName(pkAttacker);
                Reporting::Status::Send(uiParentEventID, pkDefender->GetOwner(), szString);
            }
        }
        if (!bUnitCaptured) {
            const RelicSource eRelicSource = pkDefender->GetReligion().IsRelicUponDeath();
            if (eRelicSource == RelicSource::RELIC_SOURCE_GOVERNOR)
                Context::Globals::EditPlayer(pkDefender->GetOwner()).EditReligion().CreateRelic(
                    pkDefender->GetLocation(), eRelicSource);
            Reporting::Event::Send(0x754cbd1bu,
                pkDefender->GetComponentID(), pkAttacker->GetComponentID());
            Localization::String szString;
            szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DESTROYED_ENEMY");
            szString << Unit::CManager::GetTypeName(pkAttacker) << iDamageToAttacker
                << Unit::CManager::GetTypeName(pkDefender);
            Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);

            szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DIED_DEFENDING");
            szString << Unit::CManager::GetOwnerCivilizationAdjective(pkDefender)
                << Unit::CManager::GetTypeName(pkDefender);
            szString << Unit::CManager::GetOwnerCivilizationAdjective(pkAttacker)
                << Unit::CManager::GetTypeName(pkAttacker);
            szString << iDamageToAttacker;
            Reporting::Status::Send(uiParentEventID, pkDefender->GetOwner(), szString);
            SendUnitDeathNotification(pkDefender, pkAttacker, kResults.GetLocation(), szString);
        }
        combatProposals.ForgetCombat(handle);
    } else {
        Localization::String szString;
        szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_BOMBARDED_ENEMY");
        szString << Unit::CManager::GetTypeName(pkAttacker)
            << Unit::CManager::GetTypeName(pkDefender) << iDamageToDefender;
        Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);

        szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_WAS_BOMBARDED_BY_ENEMY");
        szString << Unit::CManager::GetTypeName(pkDefender)
            << Unit::CManager::GetTypeName(pkAttacker) << iDamageToDefender;
        Reporting::Status::Send(uiParentEventID, pkDefender->GetOwner(), szString);

        if (Context::Globals::GetConfiguration()->IsAnyMultiplayer()) {
            Localization::String szMessage = Localization::Lookup(
                "LOC_NOTIFICATION_UNIT_ATTACKED_MESSAGE");
            Localization::String szSummary = Localization::Lookup(
                "LOC_NOTIFICATION_UNIT_ATTACKED_SUMMARY");
            szSummary << Unit::CManager::GetTypeName(pkDefender)
                << Context::Globals::GetPlayer(pkAttacker->GetOwner()).GetCivilizationDescription();
            Reporting::Notification::Send(pkDefender->GetOwner(),
                0x1ed7d191u, pkDefender->GetLocation(),
                szMessage, szSummary);
        }
    }

    Unit::Operations::Manager::Edit().Clear(pkAttacker);
    Unit::Operations::Manager::Edit().Clear(pkDefender);
    pkAttacker->SetEligibleToHeal(pkAttacker->GetHealthModifiers().CanHealAfterAction());
}

} // namespace GameCore::Combat

#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_Destroy.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.h"
#include "Reconstruction/inc/GameCore/Rules/Players/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Player.h"
#include "Reconstruction/inc/GameCore/Rules/Units/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Units.h"

namespace GameCore::Combat {

// Linux XP2 RVA 0x28d8380
District::Instance* Manager::Capture(District::Instance* pkDistrict,
        PlayerTypes eCapturingPlayer, Unit::Instance* pkCapturingUnit) {
    City::Instance* pkCity = pkDistrict->EditCity();
    bool bIsCityCapture = pkDistrict->IsCityCenter();

    KillCaptureGarrisonUnits(pkDistrict, eCapturingPlayer, pkCapturingUnit, bIsCityCapture);
    RemoveDefensiveBuildings(pkDistrict);
    DestroyBuildingsOnCapture(pkDistrict);

    if (bIsCityCapture) {
        PlayerTypes ePreviousOwner = pkCity->GetOwner();
        bool bWasCapital = pkCity->IsCapital();
        bool bWasOriginalCapital = pkCity->IsOriginalCapital();
        (void)bWasCapital;
        (void)bWasOriginalCapital;
        for (const auto& cityDistrictId : pkCity->GetDistricts()) {
            auto* pkCityDistrict = pkCity->EditDistricts().EditDistrictByID(cityDistrictId);
            if (pkCityDistrict && pkCityDistrict != pkDistrict && !pkCityDistrict->IsPillaged() &&
                pkCityDistrict->GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON) > 0) {
                KillCaptureGarrisonUnits(pkCityDistrict, eCapturingPlayer, pkCapturingUnit,
                    bIsCityCapture);
            }
        }

        bool bOccupiedBeforeCapture = pkCity->IsOccupied(true);
        PlayerTypes eOwnerBeforeOccupation = pkCity->GetOwnerBeforeOccupation();
        PlayerTypes eOriginalOwner = pkCity->GetOriginalOwner();
        PlayerTypes eOwnerBeforeCapture = pkCity->GetOwner();
        PlotCoord kOriginalLocation = pkCity->GetLocation();
        City::Commands::Request aiCityDispositionCommand;
        const Player::Instance& kCapturingPlayer =
            Player::Manager::GetInstance().GetPlayer(eCapturingPlayer);

        if (!kCapturingPlayer.IsMajor()) {
            City::Manager::Destroy(pkDistrict, false);
            return nullptr;
        } else {
            Context::Globals::GetGame()->GetSignals().OnPreCityConquered.Dispatch(
                eCapturingPlayer, pkCity, pkCapturingUnit);
            pkCity = City::Manager::Transfer(pkCity, eCapturingPlayer, CityTransferTypes::BY_COMBAT);
            Context::Globals::GetGame()->GetSignals().OnCityConquered.Dispatch(
                ePreviousOwner, pkCity);

            if (pkCapturingUnit &&
                kCapturingPlayer.GetUnits().IsUpgradeMilitaryFormationOnCityConquest()) {
                const MilitaryFormationTypes eMilitaryFormation = pkCapturingUnit->GetMilitaryFormation();
                if (eMilitaryFormation == MilitaryFormationTypes::STANDARD_MILITARY_FORMATION &&
                    Rules::Units::Get().CanFormMilitaryFormation(eCapturingPlayer,
                        pkCapturingUnit->GetDomain(), MilitaryFormationTypes::CORPS_MILITARY_FORMATION,
                        pkCapturingUnit)) {
                    pkCapturingUnit->SetMilitaryFormation(MilitaryFormationTypes::CORPS_MILITARY_FORMATION);
                } else if (eMilitaryFormation == MilitaryFormationTypes::CORPS_MILITARY_FORMATION &&
                    Rules::Units::Get().CanFormMilitaryFormation(eCapturingPlayer,
                        pkCapturingUnit->GetDomain(), MilitaryFormationTypes::ARMY_MILITARY_FORMATION,
                        pkCapturingUnit)) {
                    pkCapturingUnit->SetMilitaryFormation(MilitaryFormationTypes::ARMY_MILITARY_FORMATION);
                }
            }

            pkCity->SetOwnerBeforeOccupation(eOwnerBeforeOccupation);
            int iNumOptions = 1;
            if (!Context::Globals::GetParameters()->COMBAT_KEEP_ALL_CITIES_ON_CAPTURE()) {
                iNumOptions = 2;
                if (eOwnerBeforeOccupation == eCapturingPlayer) --iNumOptions;
                if (eOriginalOwner != eCapturingPlayer) ++iNumOptions;
                if (Rules::Players::Get().CanRaze(pkCity, eCapturingPlayer)) ++iNumOptions;
            }

            if (Context::Globals::GetPlayer(eCapturingPlayer).IsHuman()) {
                if (iNumOptions >= 2) {
                    pkCity->SetJustConqueredFrom(eOwnerBeforeCapture);
                    Reporting::Notification::Send(pkCity->GetOwner(),
                        0xdac0133bu, pkCity->GetLocation());
                } else if (Context::Globals::GetParameters()->COMBAT_KEEP_ALL_CITIES_ON_CAPTURE()) {
                    Context::Globals::EditPlayer(pkCity->GetOwner()).EditDiplomacy().SetOccupyingOriginalCity(
                        pkCity->GetOwnerBeforeOccupation(), true);
                    Context::Globals::GetGame()->GetSignals().OnCityOccupied.Dispatch(
                        pkCity->GetOwnerBeforeOccupation(), pkCity);
                }
            } else {
                pkCity->SetJustConqueredFrom(eOwnerBeforeCapture);
                const AI::CityDisposition aiCityDisposition =
                    Player::Manager::GetInstance().GetPlayer(eCapturingPlayer)
                        .GetDiplomaticAI().DisposeOfCapturedCity(pkCity);
                switch (aiCityDisposition) {
                case AI::CityDisposition::OCCUPY:
                    City::Commands::Destroy::MakeRequest(
                        City::Commands::Destroy::DirectiveTypes::KEEP, &aiCityDispositionCommand);
                    break;
                case AI::CityDisposition::LIBERATE_PREVIOUS_OWNER:
                    City::Commands::Destroy::MakeRequest(
                        City::Commands::Destroy::DirectiveTypes::LIBERATE_PREVIOUS_OWNER, &aiCityDispositionCommand);
                    break;
                case AI::CityDisposition::LIBERATE_ORIGINAL_OWNER:
                    City::Commands::Destroy::MakeRequest(
                        City::Commands::Destroy::DirectiveTypes::LIBERATE_FOUNDER, &aiCityDispositionCommand);
                    break;
                case AI::CityDisposition::RAZE:
                    City::Commands::Destroy::MakeRequest(
                        City::Commands::Destroy::DirectiveTypes::RAZE, &aiCityDispositionCommand);
                    break;
                default:
                    break;
                }
            }

            if (bOccupiedBeforeCapture) {
                if (eOwnerBeforeOccupation == eCapturingPlayer)
                    pkCity->SetOccupied(false);
            } else {
                pkCity->SetOwnerBeforeOccupation(ePreviousOwner);
            }
            Context::Globals::EditPlayer(eCapturingPlayer).EditDiplomacy().CheckIfOccupyingCities(
                eOwnerBeforeOccupation);
        }

        if (pkCity && City::Commands::Manager::Edit().CanStart(pkCity, pkDistrict,
                aiCityDispositionCommand, false, nullptr)) {
            const PlotCoord kLocation = pkCity->GetLocation();
            City::Commands::Manager::Edit().Start(pkCity, pkDistrict, aiCityDispositionCommand);
            pkCity = City::CManager::EditCityAt(kLocation);
        }

        if (pkCapturingUnit && pkCity && pkCity->GetOwner() == pkCapturingUnit->GetOwner() &&
            pkCity->IsOccupied(false)) {
            if (pkCity->HasCityBuildAI()) pkCity->EditCityBuildAI().AssignDefender(pkCapturingUnit);
        }

        if (pkCity) return &pkCity->EditDistrict();
        return nullptr;
    }

    if (pkDistrict->IsDefensible()) {
        City::Instance* pkCity = pkDistrict->EditCity();
        pkCity->EditDistricts().SetPillaged(pkDistrict->GetType(), pkDistrict->GetLocation(), true,
            PlayerTypes::NO_PLAYER, CityTransferTypes::NO_TRANSFER_TYPE);
    }
    return pkDistrict;
}

// Linux XP2 RVA 0x28d9cf0
void Manager::ResolveAirUnitVsLocationCombat(const Results& kResults, uint uiParentEventID) {
    Unit::Instance* pkAttacker = kResults.GetUnit(MEMBER_ATTACKER);
    Unit::Instance* pkInterceptor = kResults.GetUnit(MEMBER_INTERCEPTOR);
    Unit::Instance* pkAntiAir = kResults.GetUnit(MEMBER_ANTI_AIR);
    const Map::Plot::Instance* pkTargetPlot =
        Context::Globals::GetMap()->GetPlot(kResults.GetLocation());
    if (!pkAttacker || !pkTargetPlot) return;

    bool bAttackerKilledByInterceptor = false;
    bool bAttackerKilledByAA = false;
    {
        int iAttackerMaxDamage = pkAttacker->GetMaxDamage();
        int iStartingDamage = pkAttacker->GetDamage();
        int iDamageAfterInteceptor = iStartingDamage + kResults.GetDamageFrom(MEMBER_INTERCEPTOR);
        int iDamageAfterAA = iDamageAfterInteceptor + kResults.GetDamageFrom(MEMBER_ANTI_AIR);
        int iCheck = kResults.GetFinalDamageTo(MEMBER_ATTACKER);
        (void)iCheck;
        if (iDamageAfterInteceptor >= iAttackerMaxDamage)
            bAttackerKilledByInterceptor = true;
        else if (iDamageAfterAA >= iAttackerMaxDamage)
            bAttackerKilledByAA = true;
    }

    Unit::Manager::Edit().ChangeDamage(pkAttacker,
        kResults.GetDamageTo(MEMBER_ATTACKER), PlayerTypes::NO_PLAYER);
    if (pkInterceptor) {
        Unit::Manager::Edit().ChangeDamage(pkInterceptor,
            kResults.GetDamageTo(MEMBER_INTERCEPTOR), pkInterceptor->GetOwner());
        pkInterceptor->EditExperience().ChangeExperience(
            kResults.GetExperience(MEMBER_INTERCEPTOR));
        AwardJointWarExperience(pkInterceptor->GetOwner(), pkAttacker->GetOwner(),
            kResults.GetLocation(), kResults.GetExperience(MEMBER_INTERCEPTOR));
        if (pkInterceptor->IsDead()) {
            ResolveInterceptorKilledByAttacker(pkAttacker, pkInterceptor,
                kResults, uiParentEventID);
        } else if (bAttackerKilledByInterceptor) {
            ResolveAttackerKilledByInterceptor(pkAttacker, pkInterceptor,
                kResults, uiParentEventID);
        } else {
            ResolveNonFatalAttackerInterception(pkAttacker, pkInterceptor,
                kResults, uiParentEventID);
        }
    }

    if (pkAntiAir && !bAttackerKilledByInterceptor) {
        if (bAttackerKilledByAA)
            ResolveAttackerKilledByAntiAir(pkAttacker, pkAntiAir, kResults, uiParentEventID);
        else
            ResolveNonFatalAttackerAntiAir(pkAttacker, pkAntiAir, kResults, uiParentEventID);
    }

    const int iDamageToAttackerFromInterceptor = kResults.GetDamageFrom(MEMBER_INTERCEPTOR);
    const int iDamageToInterceptor = kResults.GetDamageTo(MEMBER_INTERCEPTOR);
    (void)iDamageToAttackerFromInterceptor;
    (void)iDamageToInterceptor;
    PlayerTypes eDefendingPlayer =
        Context::Globals::EditMap()->EditPlot(kResults.GetLocation())->GetOwner();
    if (kResults.GetWMDType() != WMDTypes::NO_WMD && kResults.GetWMDStatus() == WMD_OK) {
        DetonateWMD(pkAttacker->GetOwner(), kResults.GetWMDType(), kResults.GetLocation());
        Localization::String szString;
        szString = Localization::Lookup("LOC_COMBAT_YOUR_WMD_SUCCEEDED");
        szString << Unit::CManager::GetTypeName(pkAttacker);
        Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);

        szString = Localization::Lookup("LOC_COMBAT_ENEMY_WMD_SUCCEEDED");
        szString << Unit::CManager::GetOwnerCivilizationAdjective(pkAttacker)
                 << Unit::CManager::GetTypeName(pkAttacker);
        Reporting::Status::Send(uiParentEventID, eDefendingPlayer, szString);
    } else if (kResults.GetWMDStatus() == WMD_FAIL_ATTACKER_LOW_HEALTH) {
        auto&& v_ = Context::Globals::GetPlayer(pkAttacker->GetOwner());
        v_.EditWMDs().ChangeWeaponCount(
            kResults.GetWMDType(), -1);
        Localization::String szString;
        szString = Localization::Lookup("LOC_COMBAT_YOUR_WMD_FAILED_HIGH_DAMAGE");
        szString << Unit::CManager::GetTypeName(pkAttacker);
        Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);

        szString = Localization::Lookup("LOC_COMBAT_ENEMY_WMD_FAILED_HIGH_DAMAGE");
        szString << Unit::CManager::GetOwnerCivilizationAdjective(pkAttacker)
                 << Unit::CManager::GetTypeName(pkAttacker) << kResults.GetDamageTo(MEMBER_ATTACKER);
        Reporting::Status::Send(uiParentEventID, eDefendingPlayer, szString);
    }

    eDefendingPlayer = PlayerTypes::NO_PLAYER;
    if (kResults.GetLocationIsPillaged()) {
        bool bPillageComplete = false;
        Player::Instance& pkPlayer =
            Context::Globals::GetPlayer(pkAttacker->GetOwner());
        Map::Plot::Instance* pkPlot = Context::Globals::EditMap()->EditPlot(kResults.GetLocation());
        eDefendingPlayer = pkPlot->GetOwner();
        ImprovementTypes eImprovement = pkPlot->GetImprovementType();
        BuildingTypes eBuildingToPillage = BuildingTypes::NO_BUILDING;
        DistrictTypes eDistrictToPillage = DistrictTypes::NO_DISTRICT;
        if (eImprovement != ImprovementTypes::NO_IMPROVEMENT) {
            Context::Globals::EditMap()->GetImprovementBuilder().SetImprovementPillaged(
                pkPlot, true, pkAttacker->GetOwner());
            pkPlayer.EditStats().ChangeNumPillagedTiles(1);
            bPillageComplete = true;
        } else {
            District::Instance* pkDistrict = City::CManager::EditDistrictAt(pkPlot->GetLocation());
            if (pkDistrict) {
                City::Instance* pkCity = pkDistrict->EditCity();
                eBuildingToPillage = pkDistrict->GetFirstPillagableBuilding();
                if (eBuildingToPillage != BuildingTypes::NO_BUILDING) {
                    pkCity->EditBuildings().SetPillaged(eBuildingToPillage, true, false,
                        pkAttacker->GetOwner());
                    bPillageComplete = true;
                } else if (pkDistrict->IsComplete() && !pkDistrict->IsPillaged() &&
                        !Definitions::GetDistrictDefinitions().At(static_cast<uint32_t>(pkDistrict->GetType()))->IsInternalOnly()) {
                    eDistrictToPillage = pkDistrict->GetType();
                    pkCity->EditDistricts().SetPillaged(pkDistrict->GetType(), pkDistrict->GetLocation(),
                        true, pkAttacker->GetOwner(), CityTransferTypes::NO_TRANSFER_TYPE);
                    bPillageComplete = true;
                }
            }
        }
        if (bPillageComplete) {
            Context::Globals::GetGame()->GetSignals().OnPillage.Dispatch(pkAttacker,
                eImprovement, eBuildingToPillage, eDistrictToPillage, pkPlot->GetIndex());
        }
    }

    pkAttacker->EditExperience().ChangeExperience(kResults.GetExperience(MEMBER_ATTACKER));
    if (eDefendingPlayer != PlayerTypes::NO_PLAYER)
        AwardJointWarExperience(pkAttacker->GetOwner(), eDefendingPlayer,
            kResults.GetLocation(), kResults.GetExperience(MEMBER_ATTACKER));
    Unit::Operations::Manager::Edit().Clear(pkAttacker);
    pkAttacker->SetEligibleToHeal(pkAttacker->GetHealthModifiers().CanHealAfterAction());
}

// Linux XP2 RVA 0x28d55f0
void Manager::ResolveAirCombat(const Results& kResults, uint uiParentEventID) {
    switch (kResults.GetWMDType() != WMDTypes::NO_WMD
            ? CombatVersusTypes::COMBAT_UNIT_VS_LOCATION : kResults.GetVersusType()) {
    case CombatVersusTypes::COMBAT_UNIT_VS_UNIT:
        ResolveAirUnitVsUnitCombat(kResults, uiParentEventID);
        return;
    case CombatVersusTypes::COMBAT_UNIT_VS_DISTRICT:
        ResolveAirUnitVsDistrictCombat(kResults, uiParentEventID);
        return;
    case CombatVersusTypes::COMBAT_UNIT_VS_LOCATION:
        ResolveAirUnitVsLocationCombat(kResults, uiParentEventID);
        return;
    default: return;
    }
}

// Linux XP2 RVA 0x28da4f0
void Manager::ResolveAirUnitVsUnitCombat(const Results& kResults, uint uiParentEventID) {
    Unit::Instance* pkAttacker = kResults.GetUnit(MEMBER_ATTACKER);
    Unit::Instance* pkDefender = kResults.GetUnit(MEMBER_DEFENDER);
    Unit::Instance* pkInterceptor = kResults.GetUnit(MEMBER_INTERCEPTOR);
    Unit::Instance* pkAntiAir = kResults.GetUnit(MEMBER_ANTI_AIR);
    const Map::Plot::Instance* pkTargetPlot =
        Context::Globals::GetMap()->GetPlot(kResults.GetLocation());
    if (!pkTargetPlot && pkDefender)
        pkTargetPlot = Context::Globals::GetMap()->GetPlot(pkDefender->GetLocation());
    if (!pkAttacker || !pkDefender || !pkTargetPlot) return;

    const int iDamageToDefender = kResults.GetDamageTo(MEMBER_DEFENDER);
    const int iDamageToAttacker = kResults.GetDamageTo(MEMBER_ATTACKER);
    bool bAttackerKilledByInterceptor = false;
    bool bAttackerKilledByAA = false;
    bool bAttackerKilledByDefender = false;
    {
        int iAttackerMaxDamage = pkAttacker->GetMaxDamage();
        int iStartingDamage = pkAttacker->GetDamage();
        int iDamageAfterInterceptor = iStartingDamage + kResults.GetDamageFrom(MEMBER_INTERCEPTOR);
        int iDamageAfterAA = iDamageAfterInterceptor + kResults.GetDamageFrom(MEMBER_ANTI_AIR);
        int iDamageAfterDefender = iDamageAfterAA + kResults.GetDamageFrom(MEMBER_DEFENDER);
        int iCheck = kResults.GetFinalDamageTo(MEMBER_ATTACKER);
        (void)iCheck;
        if (iDamageAfterInterceptor >= iAttackerMaxDamage)
            bAttackerKilledByInterceptor = true;
        else if (iDamageAfterAA >= iAttackerMaxDamage)
            bAttackerKilledByAA = true;
        else if (iDamageAfterDefender >= iAttackerMaxDamage)
            bAttackerKilledByDefender = true;
    }

    Unit::Manager::Edit().ChangeDamage(pkDefender, iDamageToDefender, pkAttacker->GetOwner());
    Unit::Manager::Edit().ChangeDamage(pkAttacker, iDamageToAttacker, pkDefender->GetOwner());

    if (pkInterceptor) {
        Unit::Manager::Edit().ChangeDamage(pkInterceptor,
            kResults.GetDamageTo(MEMBER_INTERCEPTOR), pkInterceptor->GetOwner());
        pkInterceptor->EditExperience().ChangeExperience(kResults.GetExperience(MEMBER_INTERCEPTOR));
        AwardJointWarExperience(pkInterceptor->GetOwner(), pkAttacker->GetOwner(),
            kResults.GetLocation(), kResults.GetExperience(MEMBER_INTERCEPTOR));
        if (pkInterceptor->IsDead())
            ResolveInterceptorKilledByAttacker(pkAttacker, pkInterceptor, kResults, uiParentEventID);
        else if (bAttackerKilledByInterceptor)
            ResolveAttackerKilledByInterceptor(pkAttacker, pkInterceptor, kResults, uiParentEventID);
        else
            ResolveNonFatalAttackerInterception(pkAttacker, pkInterceptor, kResults, uiParentEventID);
    }

    if (pkAntiAir && !bAttackerKilledByInterceptor) {
        if (bAttackerKilledByAA)
            ResolveAttackerKilledByAntiAir(pkAttacker, pkAntiAir, kResults, uiParentEventID);
        else
            ResolveNonFatalAttackerAntiAir(pkAttacker, pkAntiAir, kResults, uiParentEventID);
    }

    if (!bAttackerKilledByInterceptor && !bAttackerKilledByAA) {
        if (bAttackerKilledByDefender) {
            const RelicSource eRelicSource = pkAttacker->GetReligion().IsRelicUponDeath();
            if (eRelicSource == RelicSource::RELIC_SOURCE_GOVERNOR)
                Context::Globals::EditPlayer(pkAttacker->GetOwner()).EditReligion().CreateRelic(
                    pkAttacker->GetLocation(), eRelicSource);
            Reporting::Event::Send(0x754cbd1bu,
                pkAttacker->GetComponentID(), pkDefender->GetComponentID());
            Localization::String szString;
            szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DIED_ATTACKING");
            szString << Unit::CManager::GetTypeName(pkAttacker)
                << Unit::CManager::GetTypeName(pkDefender) << iDamageToDefender;
            Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);
            SendUnitDeathNotification(pkAttacker, pkDefender, kResults.GetLocation(), szString);
            szString = Localization::Lookup("LOC_COMBAT_YOU_KILLED_ENEMY_UNIT");
            szString << Unit::CManager::GetOwnerCivilizationAdjective(pkDefender)
                << Unit::CManager::GetTypeName(pkDefender);
            szString << Unit::CManager::GetOwnerCivilizationAdjective(pkAttacker)
                << Unit::CManager::GetTypeName(pkAttacker);
            szString << kResults.GetDamageFrom(MEMBER_DEFENDER);
            Reporting::Status::Send(uiParentEventID, pkDefender->GetOwner(), szString);
        } else if (pkDefender->IsDead()) {
            const RelicSource eRelicSource = pkDefender->GetReligion().IsRelicUponDeath();
            if (eRelicSource == RelicSource::RELIC_SOURCE_GOVERNOR)
                Context::Globals::EditPlayer(pkDefender->GetOwner()).EditReligion().CreateRelic(
                    pkDefender->GetLocation(), eRelicSource);
            Reporting::Event::Send(0x754cbd1bu,
                pkDefender->GetComponentID(), pkAttacker->GetComponentID());
            Localization::String szString;
            szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DESTROYED_ENEMY");
            szString << Unit::CManager::GetTypeName(pkAttacker)
                << kResults.GetDamageFrom(MEMBER_DEFENDER)
                << Unit::CManager::GetTypeName(pkDefender);
            Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);
            szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DIED_DEFENDING");
            szString << Unit::CManager::GetOwnerCivilizationAdjective(pkDefender)
                << Unit::CManager::GetTypeName(pkDefender);
            szString << Unit::CManager::GetOwnerCivilizationAdjective(pkAttacker)
                << Unit::CManager::GetTypeName(pkAttacker);
            szString << kResults.GetDamageFrom(MEMBER_DEFENDER);
            Reporting::Status::Send(uiParentEventID, pkDefender->GetOwner(), szString);
            SendUnitDeathNotification(pkDefender, pkAttacker, kResults.GetLocation(), szString);
        } else {
            Localization::String szStringAttacker;
            Localization::String szStringDefender;
            if (kResults.GetAttackIsRanged()) {
                szStringAttacker = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_STRAFED_ENEMY");
                szStringAttacker << Unit::CManager::GetTypeName(pkAttacker)
                    << Unit::CManager::GetTypeName(pkDefender) << iDamageToDefender;
                szStringDefender = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_WAS_STRAFED_BY_ENEMY");
                szStringDefender << Unit::CManager::GetTypeName(pkDefender)
                    << Unit::CManager::GetTypeName(pkAttacker) << iDamageToDefender;
            } else if (kResults.GetAttackIsBombard()) {
                szStringAttacker = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_BOMBARDED_ENEMY");
                szStringAttacker << Unit::CManager::GetTypeName(pkAttacker)
                    << Unit::CManager::GetTypeName(pkDefender) << iDamageToDefender;
                szStringDefender = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_WAS_BOMBARDED_BY_ENEMY");
                szStringDefender << Unit::CManager::GetTypeName(pkDefender)
                    << Unit::CManager::GetTypeName(pkAttacker) << iDamageToDefender;
            } else if (kResults.GetType() == CombatTypes::COMBAT_AIR) {
                if (!kResults.GetDefenderRetaliates()) {
                    if (pkAttacker->GetBombardCombat() > 0) {
                        szStringAttacker = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_BOMBARDED_ENEMY");
                        szStringAttacker << Unit::CManager::GetTypeName(pkAttacker)
                            << Unit::CManager::GetTypeName(pkDefender) << iDamageToDefender;
                        szStringDefender = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_WAS_BOMBARDED_BY_ENEMY");
                        szStringDefender << Unit::CManager::GetTypeName(pkDefender)
                            << Unit::CManager::GetTypeName(pkAttacker) << iDamageToDefender;
                    } else {
                        szStringAttacker = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_STRAFED_ENEMY");
                        szStringAttacker << Unit::CManager::GetTypeName(pkAttacker)
                            << Unit::CManager::GetTypeName(pkDefender) << iDamageToDefender;
                        szStringDefender = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_WAS_STRAFED_BY_ENEMY");
                        szStringDefender << Unit::CManager::GetTypeName(pkDefender)
                            << Unit::CManager::GetTypeName(pkAttacker) << iDamageToDefender;
                    }
                } else {
                    szStringAttacker = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_WITHDREW");
                    szStringAttacker << Unit::CManager::GetTypeName(pkAttacker)
                        << kResults.GetDamageFrom(MEMBER_DEFENDER)
                        << Unit::CManager::GetTypeName(pkDefender) << iDamageToDefender;
                    szStringDefender = Localization::Lookup("LOC_COMBAT_ENEMY_UNIT_WITHDREW");
                    szStringDefender << Unit::CManager::GetTypeName(pkDefender) << iDamageToDefender
                        << Unit::CManager::GetTypeName(pkAttacker)
                        << kResults.GetDamageFrom(MEMBER_DEFENDER);
                }
            }
            Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szStringAttacker);
            Reporting::Status::Send(uiParentEventID, pkDefender->GetOwner(), szStringDefender);
            if (Context::Globals::GetConfiguration()->IsAnyMultiplayer()) {
                Localization::String szMessage =
                    Localization::Lookup("LOC_NOTIFICATION_UNIT_ATTACKED_MESSAGE");
                Localization::String szSummary =
                    Localization::Lookup("LOC_NOTIFICATION_UNIT_ATTACKED_SUMMARY");
                szSummary << Unit::CManager::GetTypeName(pkDefender)
                    << Context::Globals::GetPlayer(pkAttacker->GetOwner()).GetCivilizationDescription();
                Reporting::Notification::Send(pkDefender->GetOwner(),
                    0x1ed7d191u, pkDefender->GetLocation(),
                    szMessage, szSummary);
            }
        }
    }

    pkAttacker->EditExperience().ChangeExperience(kResults.GetExperience(MEMBER_ATTACKER));
    pkDefender->EditExperience().ChangeExperience(kResults.GetExperience(MEMBER_DEFENDER));
    AwardJointWarExperience(pkDefender->GetOwner(), pkAttacker->GetOwner(),
        kResults.GetLocation(), kResults.GetExperience(MEMBER_DEFENDER));
    AwardJointWarExperience(pkAttacker->GetOwner(), pkDefender->GetOwner(),
        kResults.GetLocation(), kResults.GetExperience(MEMBER_ATTACKER));
    Unit::Operations::Manager::Edit().Clear(pkAttacker);
    Unit::Operations::Manager::Edit().Clear(pkDefender);
    Formation::Instance* pkAttackerFormation = pkAttacker->EditFormation();
    pkAttacker->SetEligibleToHeal(pkAttacker->GetHealthModifiers().CanHealAfterAction());
    pkAttackerFormation->FinishMoves();
    pkAttackerFormation->SyncMovesRemaining();
}

// Linux XP2 RVA 0x28d63e0
void Manager::ResolveMeleeUnitVsUnitCombat(const Results& kResults, uint uiParentEventID) {
    Unit::Instance* pkAttacker = kResults.GetUnit(MEMBER_ATTACKER);
    Unit::Instance* pkDefender = kResults.GetUnit(MEMBER_DEFENDER);
    const Map::Plot::Instance* pkTargetPlot =
        Context::Globals::GetMap()->GetPlot(kResults.GetLocation());
    if (pkDefender && !pkTargetPlot)
        pkTargetPlot = Context::Globals::GetMap()->GetPlot(pkDefender->GetLocation());

    bool bCombatUnitCaptured = false;
    if (pkAttacker && pkDefender && pkTargetPlot && pkDefender->IsCombat()) {
        int iDamageToAttacker = kResults.GetDamageTo(MEMBER_ATTACKER);
        int iDamageToDefender = kResults.GetDamageTo(MEMBER_DEFENDER);
        Unit::Manager::Edit().ChangeDamage(pkDefender, iDamageToDefender,
            pkAttacker->GetOwner());
        Unit::Manager::Edit().ChangeDamage(pkAttacker, iDamageToAttacker,
            pkDefender->GetOwner());
        pkDefender->EditExperience().ChangeExperience(kResults.GetExperience(MEMBER_DEFENDER));
        pkAttacker->EditExperience().ChangeExperience(kResults.GetExperience(MEMBER_ATTACKER));
        AwardJointWarExperience(pkDefender->GetOwner(), pkAttacker->GetOwner(),
            kResults.GetLocation(), kResults.GetExperience(MEMBER_DEFENDER));
        AwardJointWarExperience(pkAttacker->GetOwner(), pkDefender->GetOwner(),
            kResults.GetLocation(), kResults.GetExperience(MEMBER_ATTACKER));

        if (pkAttacker->IsDead()) {
            RelicSource eRelicSource = pkAttacker->GetReligion().IsRelicUponDeath();
            if (eRelicSource == RelicSource::RELIC_SOURCE_GOVERNOR)
                Context::Globals::EditPlayer(pkAttacker->GetOwner()).EditReligion().CreateRelic(
                    pkAttacker->GetLocation(), eRelicSource);

            Reporting::Event::Send(0x754cbd1bu,
                pkAttacker->GetComponentID(), pkDefender->GetComponentID());
            Localization::String szString;
            szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DIED_ATTACKING");
            szString << Unit::CManager::GetTypeName(pkAttacker)
                << Unit::CManager::GetTypeName(pkDefender) << iDamageToAttacker;
            Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);
            SendUnitDeathNotification(pkAttacker, pkDefender, kResults.GetLocation(), szString);
            szString = Localization::Lookup("LOC_COMBAT_YOU_KILLED_ENEMY_UNIT");
            szString << Unit::CManager::GetOwnerCivilizationAdjective(pkDefender)
                << Unit::CManager::GetTypeName(pkDefender);
            szString << Unit::CManager::GetOwnerCivilizationAdjective(pkAttacker)
                << Unit::CManager::GetTypeName(pkAttacker);
            szString << iDamageToAttacker;
            Reporting::Status::Send(uiParentEventID, pkDefender->GetOwner(), szString);
        } else if (pkDefender->IsDead()) {
            RelicSource eRelicSource = pkDefender->GetReligion().IsRelicUponDeath();
            if (eRelicSource == RelicSource::RELIC_SOURCE_GOVERNOR)
                Context::Globals::EditPlayer(pkDefender->GetOwner()).EditReligion().CreateRelic(
                    pkDefender->GetLocation(), eRelicSource);

            Reporting::Event::Send(0x754cbd1bu,
                pkDefender->GetComponentID(), pkAttacker->GetComponentID());
            Game::Instance* pInstance = Context::Globals::GetGame();
            GameEffects::Instance* gameEffects = pInstance->GetGameEffects();
            GameEffects::CombatProposals& combatProposals = gameEffects->GetCombatProposals();
            GameEffects::ProposedCombat combat(pkAttacker, pkDefender, pkTargetPlot,
                CombatTypes::COMBAT_MELEE);
            const uint uiCombatHandle = combatProposals.ProposeCombat(combat);
            const GameEffects::ProposedCombat* pkCombat =
                combatProposals.GetCombatInfo(uiCombatHandle);
            bool bCanCaptureCombatUnits = pkCombat->CanCaptureCombatUnits();
            if (bCanCaptureCombatUnits && pkDefender->GetDomain() == pkAttacker->GetDomain()) {
                if (TryCaptureUnit(pkDefender, pkAttacker, pkTargetPlot->GetLocation(),
                        pkCombat->GetCaptureUnitType(), bCanCaptureCombatUnits, Player::CityID()) ==
                        CaptureResultTypes::CAPTURE_RESULT_CAPTURED) {
                    bCombatUnitCaptured = true;
                    Localization::String szString;
                    szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_CAPTURED_ENEMY_UNIT");
                    szString << Unit::CManager::GetTypeName(pkAttacker)
                        << Unit::CManager::GetTypeName(pkDefender);
                    Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);
                    szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_WAS_CAPTURED_BY_ENEMY_UNIT");
                    szString << Unit::CManager::GetTypeName(pkDefender)
                        << Unit::CManager::GetTypeName(pkAttacker);
                    Reporting::Status::Send(uiParentEventID, pkDefender->GetOwner(), szString);
                }
            }
            if (!bCombatUnitCaptured) {
                Localization::String szString;
                szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DESTROYED_ENEMY");
                szString << Unit::CManager::GetTypeName(pkAttacker) << iDamageToAttacker
                    << Unit::CManager::GetTypeName(pkDefender);
                Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);
                szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DIED_DEFENDING");
                szString << Unit::CManager::GetOwnerCivilizationAdjective(pkDefender)
                    << Unit::CManager::GetTypeName(pkDefender);
                szString << Unit::CManager::GetOwnerCivilizationAdjective(pkAttacker)
                    << Unit::CManager::GetTypeName(pkAttacker);
                szString << iDamageToAttacker;
                Reporting::Status::Send(uiParentEventID, pkDefender->GetOwner(), szString);
                SendUnitDeathNotification(pkDefender, pkAttacker, kResults.GetLocation(), szString);
            }
            combatProposals.ForgetCombat(uiCombatHandle);
        } else {
            Localization::String szString;
            szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_WITHDREW");
            szString << Unit::CManager::GetTypeName(pkAttacker) << iDamageToAttacker
                << Unit::CManager::GetTypeName(pkDefender) << iDamageToDefender;
            Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);
            szString = Localization::Lookup("LOC_COMBAT_ENEMY_UNIT_WITHDREW");
            szString << Unit::CManager::GetTypeName(pkDefender) << iDamageToDefender
                << Unit::CManager::GetTypeName(pkAttacker) << iDamageToAttacker;
            Reporting::Status::Send(uiParentEventID, pkDefender->GetOwner(), szString);
            if (Context::Globals::GetConfiguration()->IsAnyMultiplayer()) {
                Localization::String szMessage = Localization::Lookup(
                    "LOC_NOTIFICATION_UNIT_ATTACKED_MESSAGE");
                Localization::String szSummary = Localization::Lookup(
                    "LOC_NOTIFICATION_UNIT_ATTACKED_SUMMARY");
                szSummary << Unit::CManager::GetTypeName(pkDefender)
                    << Context::Globals::GetPlayer(pkAttacker->GetOwner()).GetCivilizationDescription();
                Reporting::Notification::Send(pkDefender->GetOwner(),
                    0x1ed7d191u, pkDefender->GetLocation(),
                    szMessage, szSummary);
            }
        }
    }

    if (pkAttacker) Unit::Operations::Manager::Edit().Clear(pkAttacker);
    if (pkDefender) Unit::Operations::Manager::Edit().Clear(pkDefender);
    if (!pkAttacker || pkAttacker->IsDead()) return;
    if (pkAttacker->IsSuicide()) {
        Unit::Manager::Edit().Kill(pkAttacker, true, PlayerTypes::NO_PLAYER);
    } else {
        Formation::Instance* pkAttackerFormation = pkAttacker->EditFormation();
        if (pkTargetPlot) {
            const Map::Plot::Instance* pkFromPlot =
                Context::Globals::GetMap()->GetPlot(pkAttacker->GetLocation());
            FixedPoint xMovementCost = Formation::Movement::MovementCost(pkAttackerFormation,
                pkFromPlot, pkTargetPlot, pkTargetPlot,
                pkAttackerFormation->GetBaseMoves((pkTargetPlot->IsWater()
                ? DomainTypes::DOMAIN_SEA : DomainTypes::NO_DOMAIN)),
                FixedPoint(pkAttackerFormation->GetMaxMoves()), FixedPoint(0), 0);
            const Map::ComponentIDFixedVector& kPlotUnits = Context::Globals::GetMap()->GetUnits().GetUnits(
                pkTargetPlot->GetLocation(), pkAttackerFormation->GetLocationLayer());
            bool bEnemyCombatUnit = false;
            if (kResults.GetAttackerAdvances() &&
                    !(Unit::Placement::HasVisibleEnemyUnit(pkAttackerFormation, kPlotUnits,
                        &bEnemyCombatUnit) && bEnemyCombatUnit) &&
                    !IsEnemyDefensibleDistrict(pkTargetPlot->GetLocation(), pkAttacker->GetOwner())) {
                pkAttackerFormation->ChangeMovesRemaining(-xMovementCost);
                bool bCaptureCancelsAdvance = false;
                for (int i = static_cast<int>(kPlotUnits.size() - 1); i >= 0; --i) {
                    Unit::Instance* pkPlotUnit = Unit::CManager::EditUnit(kPlotUnits[i]);
                    if (!pkPlotUnit) continue;
                    if (!pkPlotUnit->IsDelayedDeath() && !pkPlotUnit->IsCombat() &&
                            Context::Globals::GetPlayer(pkAttackerFormation->GetOwner()).IsAtWarWith(
                                pkPlotUnit->GetOwner()) &&
                            TryCaptureUnit(pkPlotUnit, pkAttacker, pkPlotUnit->GetLocation(),
                                UnitTypes::NO_UNIT, false, Player::CityID()) ==
                                CaptureResultTypes::CAPTURE_RESULT_FAILED) {
                        Unit::Manager::Edit().Kill(pkPlotUnit, true, pkAttackerFormation->GetOwner());
                        Localization::String szString;
                        szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DESTROYED_ENEMY");
                        szString << Unit::CManager::GetTypeName(pkAttacker)
                            << Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS()
                            << Unit::CManager::GetTypeName(pkPlotUnit);
                        Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);
                        szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DIED_DEFENDING");
                        szString << Unit::CManager::GetOwnerCivilizationAdjective(pkPlotUnit)
                            << Unit::CManager::GetTypeName(pkPlotUnit);
                        szString << Unit::CManager::GetOwnerCivilizationAdjective(pkAttacker)
                            << Unit::CManager::GetTypeName(pkAttacker) << 0;
                        SendUnitDeathNotification(pkPlotUnit, pkAttacker,
                            kResults.GetLocation(), szString);
                        if (pkPlotUnit->GetReligion().GetReligiousStrength() > 0) {
                            auto& kPlayer = Context::Globals::GetPlayer(pkAttackerFormation->GetOwner());
                            kPlayer.EditReligion().ApplyReligiousCombatImpact(ReligionTypes::NO_RELIGION,
                                pkPlotUnit->GetReligion().GetReligionType(), pkTargetPlot->GetLocation(),
                                pkAttackerFormation->GetOwner(), true);
                        }
                    }
                    if (bCombatUnitCaptured && pkPlotUnit->IsCombat()) bCaptureCancelsAdvance = true;
                }
                if (bCaptureCancelsAdvance) {
                    Unit::Placement::Set(pkAttackerFormation, pkAttacker->GetLocation(), 3, 1);
                    Unit::Placement::CompleteMovement(pkAttackerFormation);
                } else if (kResults.GetAttackerAdvancedVisualization()) {
                    auto& kPlayer = Context::Globals::GetPlayer(pkAttackerFormation->GetOwner());
                    uint uiCount = pkAttackerFormation->GetUnitCount();
                    for (uint uiIndex = 0; uiIndex < uiCount; ++uiIndex) {
                        Unit::Instance* pkUnit = kPlayer.GetUnits().Find(
                            pkAttackerFormation->GetUnitID(uiIndex));
                        if (!pkUnit) continue;
                        if (pkUnit == pkAttacker) {
                            Unit::Placement::Set(pkUnit, pkTargetPlot->GetLocation(), 1, 0);
                        } else {
                            Unit::Placement::Set(pkUnit, pkTargetPlot->GetLocation(), 3, 1);
                            Unit::Placement::CompleteMovement(pkAttackerFormation);
                        }
                    }
                } else {
                    Unit::Placement::Set(pkAttackerFormation, pkTargetPlot->GetLocation(), 3, 1);
                    Unit::Placement::CompleteMovement(pkAttackerFormation);
                }
            } else {
                pkAttacker->ChangeMovesRemaining(-xMovementCost);
                pkAttackerFormation->SyncMovesRemaining();
            }
        }
    }
    pkAttacker->SetEligibleToHeal(pkAttacker->GetHealthModifiers().CanHealAfterAction());
}

// Linux XP2 RVA 0x28d75d0
void Manager::ResolveMeleeUnitVsDistrictCombat(const Results& kResults, uint uiParentEventID) {
    Unit::Instance* pkAttacker = kResults.GetUnit(MEMBER_ATTACKER);
    District::Instance* pkDefender = kResults.GetDistrict(MEMBER_DEFENDER);
    const Map::Plot::Instance* pkTargetPlot =
        Context::Globals::GetMap()->GetPlot(kResults.GetLocation());
    if (!pkTargetPlot && pkDefender)
        pkTargetPlot = Context::Globals::GetMap()->GetPlot(pkDefender->GetLocation());

    if (pkAttacker && pkDefender && pkTargetPlot) {
        int iDamageToAttacker = kResults.GetDamageTo(MEMBER_ATTACKER);
        int iDamageToDistrict = kResults.GetDamageTo(MEMBER_DEFENDER);
        int iDamageToDistrictDefenses = kResults.GetDefenseDamageTo(MEMBER_DEFENDER);
        (void)kResults.GetDefenseType();
        Unit::Manager::Edit().ChangeDamage(pkAttacker, iDamageToAttacker, pkDefender->GetOwner());

        Localization::String szString;
        if (iDamageToDistrictDefenses > 0 &&
                pkDefender->GetCity()->GetCombat().GetOuterDefenseHitPoints() > 0) {
            City::Manager::ChangeDamage(pkDefender, iDamageToDistrictDefenses,
                DefenseTypes::DISTRICT_DEFENSE_OUTER, pkAttacker->GetOwner());
            City::Manager::ChangeDamage(pkDefender, iDamageToDistrict,
                DefenseTypes::DISTRICT_DEFENSE_GARRISON, pkAttacker->GetOwner());
            szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_ATTACKED_ENEMY_DISTRICT_DEFENSES");
            szString << Unit::CManager::GetTypeName(pkAttacker)
                << City::CManager::GetTypeName(pkDefender) << iDamageToDistrict
                << iDamageToDistrictDefenses;
            Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);
            szString = Localization::Lookup("LOC_COMBAT_YOUR_DISTRICT_DEFENSE_WAS_ATTACKED_BY_ENEMY");
            szString << City::CManager::GetTypeName(pkDefender)
                << Unit::CManager::GetTypeName(pkAttacker) << iDamageToDistrict
                << iDamageToDistrictDefenses;
            Reporting::Status::Send(uiParentEventID, pkDefender->GetOwner(), szString);
        } else {
            City::Manager::ChangeDamage(pkDefender, iDamageToDistrict,
                DefenseTypes::DISTRICT_DEFENSE_GARRISON, pkAttacker->GetOwner());
            szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_ATTACKED_ENEMY_DISTRICT");
            szString << Unit::CManager::GetTypeName(pkAttacker)
                << City::CManager::GetTypeName(pkDefender) << iDamageToDistrict;
            Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);
            szString = Localization::Lookup("LOC_COMBAT_YOUR_DISTRICT_WAS_ATTACKED_BY_ENEMY");
            szString << City::CManager::GetTypeName(pkDefender)
                << Unit::CManager::GetTypeName(pkAttacker) << iDamageToDistrict;
            Reporting::Status::Send(uiParentEventID, pkDefender->GetOwner(), szString);
        }

        pkAttacker->EditExperience().ChangeExperience(kResults.GetExperience(MEMBER_ATTACKER));
        AwardJointWarExperience(pkDefender->GetOwner(), pkAttacker->GetOwner(),
            kResults.GetLocation(), kResults.GetExperience(MEMBER_DEFENDER));

        if (pkAttacker->IsDead()) {
            RelicSource eRelicSource = pkAttacker->GetReligion().IsRelicUponDeath();
            if (eRelicSource == RelicSource::RELIC_SOURCE_GOVERNOR)
                Context::Globals::EditPlayer(pkAttacker->GetOwner()).EditReligion().CreateRelic(
                    pkAttacker->GetLocation(), eRelicSource);

            Reporting::Event::Send(0x754cbd1bu,
                pkAttacker->GetComponentID(), pkDefender->GetComponentID());
            Localization::String szDeathString;
            szDeathString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DIED_ATTACKING");
            szDeathString << Unit::CManager::GetTypeName(pkAttacker)
                << City::CManager::GetTypeName(pkDefender) << iDamageToAttacker;
            Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szDeathString);
            SendUnitDeathNotification(pkAttacker, nullptr, kResults.GetLocation(), szDeathString);
            szDeathString = Localization::Lookup("LOC_COMBAT_YOU_KILLED_ENEMY_UNIT_DEFENDING_CITY");
            szDeathString << City::CManager::GetOwnerCivilizationAdjective(pkDefender)
                << pkDefender->GetCity()->GetName();
            szDeathString << Unit::CManager::GetOwnerCivilizationAdjective(pkAttacker)
                << Unit::CManager::GetTypeName(pkAttacker);
            szDeathString << iDamageToAttacker;
            Reporting::Status::Send(uiParentEventID, pkDefender->GetOwner(), szDeathString);
        } else {
            Localization::String szCaptureString;
            if (pkDefender->HasMaxDamage() && pkDefender->IsCityCenter()) {
                szCaptureString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_CAPTURED_ENEMY_CITY");
                szCaptureString << Unit::CManager::GetTypeName(pkAttacker) << iDamageToAttacker
                    << pkDefender->GetCity()->GetName();
                Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szCaptureString);
                szCaptureString = Localization::Lookup("LOC_COMBAT_YOUR_CITY_WAS_CAPTURED");
                szCaptureString << pkDefender->GetCity()->GetName()
                    << Unit::CManager::GetTypeName(pkAttacker);
                Reporting::Status::Send(uiParentEventID, pkDefender->GetOwner(), szCaptureString);
            }
            if (pkDefender->HasMaxDamage())
                Capture(pkDefender, pkAttacker->GetOwner(), pkAttacker);
        }
    }

    if (pkAttacker) Unit::Operations::Manager::Edit().Clear(pkAttacker);
    if (pkAttacker && !pkAttacker->IsDead()) {
        if (pkAttacker->IsSuicide()) {
            Unit::Manager::Edit().Kill(pkAttacker, true, PlayerTypes::NO_PLAYER);
            return;
        }

        Formation::Instance* pkAttackerFormation = pkAttacker->EditFormation();
        if (!pkTargetPlot) return;
        const Map::Plot::Instance* pkFromPlot = Map::GetInstance().GetPlot(pkAttacker->GetLocation());
        FixedPoint xMovementCost = Formation::Movement::MovementCost(pkAttackerFormation,
            pkFromPlot, pkTargetPlot, pkTargetPlot,
            pkAttackerFormation->GetBaseMoves((pkTargetPlot->IsWater()
            ? DomainTypes::DOMAIN_SEA : DomainTypes::NO_DOMAIN)),
            FixedPoint(pkAttackerFormation->GetMaxMoves()), FixedPoint(0), 0);
        pkAttackerFormation->ChangeMovesRemaining(-xMovementCost);

        const Map::ComponentIDFixedVector& kPlotUnits = Map::GetInstance().GetUnits().GetUnits(
            pkTargetPlot->GetLocation(), pkAttackerFormation->GetLocationLayer());
        if (!kResults.GetAttackerAdvances() || Unit::Placement::HasVisibleEnemyUnit(
                pkAttackerFormation, kPlotUnits) ||
                IsEnemyDefensibleDistrict(pkTargetPlot->GetLocation(), pkAttacker->GetOwner()))
            return;

        if (kResults.GetAttackerAdvancedVisualization())
            Unit::Placement::Set(pkAttackerFormation, pkTargetPlot->GetLocation(), 1, 0);
        else {
            Unit::Placement::Set(pkAttackerFormation, pkTargetPlot->GetLocation(), 3, 1);
            Unit::Placement::CompleteMovement(pkAttackerFormation);
        }
    }
}

// Linux XP2 RVA 0x28db470
void Manager::ResolveAirUnitVsDistrictCombat(const Results& kResults, uint uiParentEventID) {
    Unit::Instance* pkAttacker = kResults.GetUnit(MEMBER_ATTACKER);
    District::Instance* pkDefender = kResults.GetDistrict(MEMBER_DEFENDER);
    Unit::Instance* pkInterceptor = kResults.GetUnit(MEMBER_INTERCEPTOR);
    Unit::Instance* pkAntiAir = kResults.GetUnit(MEMBER_ANTI_AIR);
    const Map::Plot::Instance* pkTargetPlot =
        Context::Globals::GetMap()->GetPlot(kResults.GetLocation());
    if (!pkTargetPlot && pkDefender)
        pkTargetPlot = Context::Globals::GetMap()->GetPlot(pkDefender->GetLocation());
    if (!pkAttacker || !pkDefender || !pkTargetPlot) return;

    const int iDamageToAttacker = kResults.GetDamageTo(MEMBER_ATTACKER);
    const int iDamageToDistrict = kResults.GetDamageTo(MEMBER_DEFENDER);
    const int iDamageToDistrictDefenses = kResults.GetDefenseDamageTo(MEMBER_DEFENDER);
    bool bAttackerKilledByInterceptor = false;
    bool bAttackerKilledByAA = false;
    {
        int iAttackerMaxDamage = pkAttacker->GetMaxDamage();
        int iStartingDamage = pkAttacker->GetDamage();
        int iDamageAfterInteceptor = iStartingDamage + kResults.GetDamageFrom(MEMBER_INTERCEPTOR);
        int iDamageAfterAA = iDamageAfterInteceptor + kResults.GetDamageFrom(MEMBER_ANTI_AIR);
        int iCheck = kResults.GetFinalDamageTo(MEMBER_ATTACKER);
        (void)iCheck;
        if (iDamageAfterInteceptor >= iAttackerMaxDamage)
            bAttackerKilledByInterceptor = true;
        else if (iDamageAfterAA >= iAttackerMaxDamage)
            bAttackerKilledByAA = true;
    }

    Unit::Manager::Edit().ChangeDamage(pkAttacker, iDamageToAttacker, pkDefender->GetOwner());
    Localization::String szString;
    if (pkInterceptor) {
        Unit::Manager::Edit().ChangeDamage(pkInterceptor,
            kResults.GetDamageTo(MEMBER_INTERCEPTOR), pkInterceptor->GetOwner());
        pkInterceptor->EditExperience().ChangeExperience(kResults.GetExperience(MEMBER_INTERCEPTOR));
        AwardJointWarExperience(pkInterceptor->GetOwner(), pkAttacker->GetOwner(),
            kResults.GetLocation(), kResults.GetExperience(MEMBER_INTERCEPTOR));
        if (pkInterceptor->IsDead())
            ResolveInterceptorKilledByAttacker(pkAttacker, pkInterceptor, kResults, uiParentEventID);
        else if (bAttackerKilledByInterceptor)
            ResolveAttackerKilledByInterceptor(pkAttacker, pkInterceptor, kResults, uiParentEventID);
        else
            ResolveNonFatalAttackerInterception(pkAttacker, pkInterceptor, kResults, uiParentEventID);
    }
    if (pkAntiAir && !bAttackerKilledByInterceptor) {
        if (bAttackerKilledByAA)
            ResolveAttackerKilledByAntiAir(pkAttacker, pkAntiAir, kResults, uiParentEventID);
        else
            ResolveNonFatalAttackerAntiAir(pkAttacker, pkAntiAir, kResults, uiParentEventID);
    }

    if (iDamageToDistrictDefenses > 0 &&
            pkDefender->GetCity()->GetCombat().GetOuterDefenseHitPoints() > 0) {
        City::Manager::ChangeDamage(pkDefender, iDamageToDistrictDefenses,
            DefenseTypes::DISTRICT_DEFENSE_OUTER, pkAttacker->GetOwner());
        City::Manager::ChangeDamage(pkDefender, iDamageToDistrict,
            DefenseTypes::DISTRICT_DEFENSE_GARRISON, pkAttacker->GetOwner());
        szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_ATTACKED_ENEMY_DISTRICT_DEFENSES");
        szString << Unit::CManager::GetTypeName(pkAttacker)
            << City::CManager::GetTypeName(pkDefender) << iDamageToDistrict
            << iDamageToDistrictDefenses;
        Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);
        szString = Localization::Lookup("LOC_COMBAT_YOUR_DISTRICT_DEFENSE_WAS_ATTACKED_BY_ENEMY");
        szString << City::CManager::GetTypeName(pkDefender)
            << Unit::CManager::GetTypeName(pkAttacker) << iDamageToDistrict
            << iDamageToDistrictDefenses;
        Reporting::Status::Send(uiParentEventID, pkDefender->GetOwner(), szString);
    } else {
        City::Manager::ChangeDamage(pkDefender, iDamageToDistrict,
            DefenseTypes::DISTRICT_DEFENSE_GARRISON, pkAttacker->GetOwner());
        szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_ATTACKED_ENEMY_DISTRICT");
        szString << Unit::CManager::GetTypeName(pkAttacker)
            << City::CManager::GetTypeName(pkDefender) << iDamageToDistrict;
        Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);
        szString = Localization::Lookup("LOC_COMBAT_YOUR_DISTRICT_WAS_ATTACKED_BY_ENEMY");
        szString << City::CManager::GetTypeName(pkDefender)
            << Unit::CManager::GetTypeName(pkAttacker) << iDamageToDistrict;
        Reporting::Status::Send(uiParentEventID, pkDefender->GetOwner(), szString);
    }

    pkAttacker->EditExperience().ChangeExperience(kResults.GetExperience(MEMBER_ATTACKER));
    AwardJointWarExperience(pkAttacker->GetOwner(), pkDefender->GetOwner(),
        kResults.GetLocation(), kResults.GetExperience(MEMBER_ATTACKER));
    Unit::Operations::Manager::Edit().Clear(pkAttacker);
    pkAttacker->SetEligibleToHeal(pkAttacker->GetHealthModifiers().CanHealAfterAction());
}

// Linux XP2 RVA 0x28cf3f0
bool Manager::GenerateReligiousCombatResults(Results* pkCombatResults, bool bUseAverageDamage, bool bAbridgedResults) {
    if (!pkCombatResults) return false;
    switch (pkCombatResults->GetVersusType()) {
    case CombatVersusTypes::COMBAT_UNIT_VS_UNIT:
        return GenerateReligiousUnitVsUnitCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
    default: return false;
    }
}

// Linux XP2 RVA 0x28ddac0
void Manager::ResolveReligiousUnitVsUnitCombat(const Results& kResults, uint uiParentEventID) {
    Unit::Instance* pkAttacker = kResults.GetUnit(CombatMemberTypes::MEMBER_ATTACKER);
    Unit::Instance* pkDefender = kResults.GetUnit(CombatMemberTypes::MEMBER_DEFENDER);
    const Map::Plot::Instance* pkTargetPlot =
        Context::Globals::GetMap()->GetPlot(kResults.GetLocation());
    if (pkDefender && !pkTargetPlot)
        pkTargetPlot = Context::Globals::GetMap()->GetPlot(pkDefender->GetLocation());

    if (pkAttacker && pkDefender && pkTargetPlot &&
            pkDefender->GetReligion().GetReligiousStrength() > 0) {
        const int iDamageToAttacker = kResults.GetDamageTo(CombatMemberTypes::MEMBER_ATTACKER);
        const int iDamageToDefender = kResults.GetDamageTo(CombatMemberTypes::MEMBER_DEFENDER);
        const PlotCoord kAttackerPosition = pkAttacker->GetLocation();
        const PlotCoord kDefenderPosition = pkDefender->GetLocation();
        Unit::Manager::Edit().ChangeDamage(pkDefender, iDamageToDefender, pkAttacker->GetOwner());
        Unit::Manager::Edit().ChangeDamage(pkAttacker, iDamageToAttacker, pkDefender->GetOwner());

        if (pkAttacker->IsDead()) {
            const RelicSource eRelicSource = pkAttacker->GetReligion().IsRelicUponDeath();
            if (eRelicSource == RelicSource::RELIC_SOURCE_RELIGIOUS_UNIT)
                Context::Globals::EditPlayer(pkAttacker->GetOwner()).EditReligion().CreateRelic(
                    kAttackerPosition, eRelicSource);

            Reporting::Event::Send(0x754cbd1bu,
                pkAttacker->GetComponentID(), pkDefender->GetComponentID());
            Localization::String szString;
            szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DIED_ATTACKING");
            szString << Unit::CManager::GetTypeName(pkAttacker)
                << Unit::CManager::GetTypeName(pkDefender) << iDamageToAttacker;
            Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);
            SendUnitDeathNotification(pkAttacker, pkDefender, kResults.GetLocation(), szString);

            szString = Localization::Lookup("LOC_COMBAT_YOU_KILLED_ENEMY_UNIT");
            szString << Unit::CManager::GetOwnerCivilizationAdjective(pkDefender)
                << Unit::CManager::GetTypeName(pkDefender);
            szString << Unit::CManager::GetOwnerCivilizationAdjective(pkAttacker)
                << Unit::CManager::GetTypeName(pkAttacker);
            szString << iDamageToAttacker;
            Reporting::Status::Send(uiParentEventID, pkDefender->GetOwner(), szString);
        } else if (pkDefender->IsDead()) {
            const RelicSource eRelicSource = pkDefender->GetReligion().IsRelicUponDeath();
            if (eRelicSource == RelicSource::RELIC_SOURCE_RELIGIOUS_UNIT)
                Context::Globals::EditPlayer(pkDefender->GetOwner()).EditReligion().CreateRelic(
                    kDefenderPosition, eRelicSource);

            Reporting::Event::Send(0x754cbd1bu,
                pkDefender->GetComponentID(), pkAttacker->GetComponentID());
            Localization::String szString;
            szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DESTROYED_ENEMY");
            szString << Unit::CManager::GetTypeName(pkAttacker) << iDamageToAttacker
                << Unit::CManager::GetTypeName(pkDefender);
            Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);

            szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DIED_DEFENDING");
            szString << Unit::CManager::GetOwnerCivilizationAdjective(pkDefender)
                << Unit::CManager::GetTypeName(pkDefender);
            szString << Unit::CManager::GetOwnerCivilizationAdjective(pkAttacker)
                << Unit::CManager::GetTypeName(pkAttacker);
            szString << iDamageToAttacker;
            Reporting::Status::Send(uiParentEventID, pkDefender->GetOwner(), szString);
            SendUnitDeathNotification(pkDefender, pkAttacker, kResults.GetLocation(), szString);
        } else {
            Localization::String szString;
            szString = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_WITHDREW");
            szString << Unit::CManager::GetTypeName(pkAttacker) << iDamageToAttacker
                << Unit::CManager::GetTypeName(pkDefender) << iDamageToDefender;
            Reporting::Status::Send(uiParentEventID, pkAttacker->GetOwner(), szString);

            szString = Localization::Lookup("LOC_COMBAT_ENEMY_UNIT_WITHDREW");
            szString << Unit::CManager::GetTypeName(pkDefender) << iDamageToDefender
                << Unit::CManager::GetTypeName(pkAttacker) << iDamageToAttacker;
            Reporting::Status::Send(uiParentEventID, pkDefender->GetOwner(), szString);

            if (Context::Globals::GetConfiguration()->IsAnyMultiplayer()) {
                Localization::String szMessage =
                    Localization::Lookup("LOC_NOTIFICATION_UNIT_ATTACKED_MESSAGE");
                Localization::String szSummary =
                    Localization::Lookup("LOC_NOTIFICATION_UNIT_ATTACKED_SUMMARY");
                szSummary << Unit::CManager::GetTypeName(pkDefender)
                    << Context::Globals::GetPlayer(pkAttacker->GetOwner()).GetCivilizationDescription();
                Reporting::Notification::Send(pkDefender->GetOwner(),
                    0x1ed7d191u, pkDefender->GetLocation(),
                    szMessage, szSummary);
            }
        }
    }

    if (pkAttacker) Unit::Operations::Manager::Edit().Clear(pkAttacker);
    if (pkDefender) Unit::Operations::Manager::Edit().Clear(pkDefender);
    if (!pkAttacker || pkAttacker->IsDead()) return;

    Formation::Instance* pkAttackerFormation = pkAttacker->EditFormation();
    if (pkTargetPlot) {
        const Map::Plot::Instance* pkFromPlot =
            Context::Globals::GetMap()->GetPlot(pkAttacker->GetLocation());
        const FixedPoint xMovementCost = Formation::Movement::MovementCost(pkAttackerFormation,
            pkFromPlot, pkTargetPlot, pkTargetPlot,
            pkAttackerFormation->GetBaseMoves((pkTargetPlot->IsWater()
            ? DomainTypes::DOMAIN_SEA : DomainTypes::NO_DOMAIN)),
            FixedPoint(pkAttackerFormation->GetMaxMoves()), FixedPoint(0), 0);
        pkAttackerFormation->ChangeMovesRemaining(-xMovementCost);

        const Map::ComponentIDFixedVector& kPlotUnits = Map::GetInstance().GetUnits().GetUnits(
            pkTargetPlot->GetLocation(), pkAttacker->GetLocationLayer());
        bool bEnemyCombatUnit = false;
        bool bAnyEnemyUnitPresent = Unit::Placement::HasVisibleEnemyUnit(
            pkAttackerFormation, kPlotUnits, &bEnemyCombatUnit);
        if (kResults.GetAttackerAdvances() && !bAnyEnemyUnitPresent &&
                !IsEnemyDefensibleDistrict(pkTargetPlot->GetLocation(), pkAttacker->GetOwner())) {
            if (kResults.GetAttackerAdvancedVisualization())
                Unit::Placement::Set(pkAttackerFormation, pkTargetPlot->GetLocation(), 1, 0);
            else {
                Unit::Placement::Set(pkAttackerFormation, pkTargetPlot->GetLocation(), 3, 1);
                Unit::Placement::CompleteMovement(pkAttackerFormation);
            }
        }
    }
    pkAttacker->SetEligibleToHeal(pkAttacker->GetHealthModifiers().CanHealAfterAction());
}

// Linux XP2 RVA 0x28cf370
bool Manager::GenerateICBMCombatResults(Results* pkCombatResults, bool bUseAverageDamage, bool bAbridgedResults) {
    if (!pkCombatResults) return false;
    if (pkCombatResults->GetUnit(MEMBER_ATTACKER)) {
        return GenerateUnitICBMCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
    }
    if (pkCombatResults->GetDistrict(MEMBER_ATTACKER))
        return GenerateCityICBMCombatResults(pkCombatResults, bUseAverageDamage, bAbridgedResults);
    return false;
}

// Linux XP2 RVA 0x28d5660
void Manager::ResolveICBMCombat(const Results& kResults, uint uiParentEventID) {
    if (kResults.GetUnit(MEMBER_ATTACKER)) ResolveUnitICBMCombat(kResults, uiParentEventID);
    else if (kResults.GetDistrict(MEMBER_ATTACKER)) ResolveDistrictICBMCombat(kResults, uiParentEventID);
}

// Linux XP2 RVA 0x28dd980
void Manager::ResolveDistrictICBMCombat(const Results& kResults, uint uiParentEventID) {
    (void)uiParentEventID;
    const auto* district = kResults.GetDistrict(MEMBER_ATTACKER);
    const auto* plot = Context::Globals::GetMap()->GetPlot(kResults.GetLocation());
    if (!district || !plot) return;
    const PlayerTypes eDefendingPlayer = district->GetOwner();
    if (kResults.GetWMDStatus() == WMD_OK) {
        DetonateWMD(eDefendingPlayer, kResults.GetWMDType(), kResults.GetLocation());
    } else {
        auto&& v_ = Context::Globals::GetPlayer(eDefendingPlayer);
        v_.EditWMDs().ChangeWeaponCount(kResults.GetWMDType(), -1);
        auto message = Localization::Lookup("LOC_COMBAT_ICBM_DESTROYED");
        Reporting::Event::Send(0x45b517d6u, district->GetComponentID(),
                              plot->GetLocation(), message);
    }
}

// Linux XP2 RVA 0x28dc990
bool Manager::DetonateWMD(PlayerTypes eAttackingPlayer, WMDTypes eWMD,
        const PlotCoord& kLocation) {
    if (!kLocation.IsValid()) return false;

    Player::Instance& pkPlayer = Context::Globals::GetPlayer(eAttackingPlayer);
    Player::WMDs& pkWMDs = pkPlayer.EditWMDs();
    if (eWMD == WMDTypes::NO_WMD) return false;
    if (pkWMDs.GetWeaponCount(eWMD) <= 0) return false;

    const auto& weaponDefinition = Definitions::GetWMDDefinitions().At(
        static_cast<uint>(eWMD));
    if (!weaponDefinition) return false;

    pkWMDs.ChangeWeaponCount(eWMD, -1);
    const int iDestructiveRange = weaponDefinition->GetBlastRadius();
    const Map::Instance* pkMap = Context::Globals::GetMap();

    using AffectedPlotArray = ::Types::Vector<int,
        ::Types::LinearAlloc::DefaultInline<int, 8u, 51u, 0u>>;
    using AffectedUnitArray = ::Types::Vector<Player::ComponentID,
        ::Types::LinearAlloc::DefaultInline<Player::ComponentID, 24u, 51u, 0u>>;
    using AffectedCivsMap = eastl::map<PlayerTypes, bool>;

    struct cityPopulation {
        Player::ComponentID kCityID;
        int iWorkers;

        // Linux XP2 RVA 0x28df8a0
        cityPopulation() = default;
        // Linux XP2 RVA 0x28e02b0
        cityPopulation(const cityPopulation&) = default;
        // Linux XP2 RVA 0x28e0370
        cityPopulation(cityPopulation&&) = default;
    };
    using PopulationArray = ::Types::Vector<cityPopulation,
        ::Types::LinearAlloc::DefaultInline<cityPopulation, 24u, 51u, 0u>>;

    AffectedPlotArray aAffectedPlotIDs;
    // Linux XP2 RVA 0x28e00b0
    auto processAffectedPlotsFcn = [&aAffectedPlotIDs](const Map::Plot::Instance* pkPlot) {
        aAffectedPlotIDs.push_back(pkPlot->GetIndex());
    };
    AffectedCivsMap aAffectedCivIDs;
    pkMap->IterateNeighbors(kLocation, static_cast<uint>(iDestructiveRange),
        processAffectedPlotsFcn);

    PopulationArray aAffectedPopulations;
    AffectedUnitArray aAffectedUnits;
    AffectedUnitArray aSavedUnits;
    for (uint i = 0; i < aAffectedPlotIDs.size(); ++i) {
        Map::Plot::Instance* pkPlot = Context::Globals::EditMap()->EditPlot(
            aAffectedPlotIDs[i]);
        if (pkPlot->GetOwner() != PlayerTypes::NO_PLAYER) {
            const PlayerTypes ePlotOwner = pkPlot->GetOwner();
            aAffectedCivIDs[ePlotOwner] = true;
        }

        if (pkPlot->IsCity()) {
            const PlayerTypes cityOwner = pkPlot->GetOwner();
            if (cityOwner != eAttackingPlayer && cityOwner != PlayerTypes::NO_PLAYER) {
                Player::Instance& pkCityPlayer = Context::Globals::GetPlayer(cityOwner);
                const TeamTypes attackerTeam = pkPlayer.GetTeam();
                const TeamTypes ownerTeam = pkCityPlayer.GetTeam();
                if (attackerTeam == TeamTypes::NO_TEAM || ownerTeam != attackerTeam)
                    pkPlayer.EditStats().ChangeWMDCityHits(1);
            }
        }

        if (pkMap->GetPlotDistance(kLocation, pkPlot->GetLocation()) <= iDestructiveRange) {
            City::Instance* pkCity = City::CManager::EditCity(
                City::CManager::GetAttributes(pkPlot).GetWorkingCity());

            if (weaponDefinition->IsAffectPopulation() && pkCity) {
                if (pkPlot->IsBeingWorked() && pkCity->GetCitizens().GetPlotWorkerCapacity(pkPlot) != 0) {
                    const int numWorkers = pkCity->GetCitizens().GetPlotWorkers(pkPlot);
                    bool bCityFound = false;
                    for (auto itr = aAffectedPopulations.begin();
                            itr != aAffectedPopulations.end(); ++itr) {
                        if (itr->kCityID == pkCity->GetComponentID()) {
                            itr->iWorkers += numWorkers;
                            bCityFound = true;
                            break;
                        }
                    }
                    if (!bCityFound) {
                        cityPopulation newCityPopulationStruct;
                        newCityPopulationStruct.kCityID = pkCity->GetComponentID();
                        newCityPopulationStruct.iWorkers = numWorkers;
                        aAffectedPopulations.push_back(newCityPopulationStruct);
                    }
                }
            }

            if (weaponDefinition->IsAffectBuildings() && pkCity) {
                ::Types::Vector<BuildingTypes, ::Types::LinearAlloc::Default<1u, 0u>>
                    kBuildingList;
                pkCity->GetBuildings().GetBuildingsAtLocation(pkPlot->GetIndex(), kBuildingList);
                for (auto it : kBuildingList) {
                    const BuildingTypes eBuilding = it;
                    pkCity->EditBuildings().SetPillaged(eBuilding, true, false, eAttackingPlayer);
                    pkCity->EditBuildQueue().RemoveBuilding(eBuilding);
                }

                District::Instance* pkDistrict = pkCity->EditDistricts().EditDistrictAt(
                    pkPlot->GetLocation());
                if (pkDistrict) {
                    if (pkDistrict->IsComplete()) {
                        const auto& kDistrictDefinitions = Definitions::GetDistrictDefinitions();
                        if (!kDistrictDefinitions.At(static_cast<uint>(pkDistrict->GetType()))->IsInternalOnly()) {
                            pkCity->EditDistricts().SetPillaged(pkDistrict, true,
                                eAttackingPlayer, CityTransferTypes::NO_TRANSFER_TYPE);
                            if (pkDistrict->GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON) > 0 &&
                                    pkDistrict->IsComplete()) {
                                pkDistrict->SetDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON,
                                    pkDistrict->GetMaxDamage(
                                        DefenseTypes::DISTRICT_DEFENSE_GARRISON));
                                pkDistrict->SetDamage(DefenseTypes::DISTRICT_DEFENSE_OUTER,
                                    pkDistrict->GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_OUTER));
                            }

                            if (pkDistrict->IsPillaged()) {
                                const auto& kProjectDefinitions = Definitions::GetProjectDefinitions();
                                for (auto it = kProjectDefinitions.begin();
                                        it != kProjectDefinitions.end(); ++it) {
                                    const auto* pkProjectDistrict =
                                        (*it)->GetPrereqDistrictReference();
                                    if (pkProjectDistrict) {
                                        if (pkProjectDistrict->GetCollectionIndex() ==
                                                static_cast<uint>(pkDistrict->GetType()))
                                            pkCity->EditBuildQueue().RemoveProject(
                                                static_cast<ProjectTypes>((*it)->GetCollectionIndex()));
                                    } else if (pkDistrict->IsCityCenter()) {
                                        pkCity->EditBuildQueue().RemoveProject(
                                            static_cast<ProjectTypes>((*it)->GetCollectionIndex()));
                                    }
                                }
                            }
                            if (pkDistrict->IsCityCenter()) pkCity->EditBuildQueue().RemoveAll();
                        }
                    }
                    pkCity->EditBuildQueue().RemoveDistrict(pkDistrict->GetType());
                }
                pkCity->EditBuildQueue().CheckActiveProduction();
            }

            if (weaponDefinition->IsAffectImprovements()) {
                const auto eImprovement = pkPlot->GetImprovementType();
                if (eImprovement != ImprovementTypes::NO_IMPROVEMENT) {
                    auto& kBuilder = Context::Globals::EditMap()->GetImprovementBuilder();
                    kBuilder.SetImprovementPillaged(pkPlot, true, eAttackingPlayer);
                }
            }
            if (weaponDefinition->IsAffectRoutes()) {
                const auto eRoute = pkPlot->GetRouteType();
                if (eRoute != RouteTypes::NO_ROUTE) {
                    auto& kBuilder = Context::Globals::EditMap()->GetRouteBuilder();
                    kBuilder.SetRoutePillaged(pkPlot, true);
                }
            }

            if (weaponDefinition->IsAffectUnits()) {
                const auto& kPlotUnits = pkMap->GetUnits().GetUnits(pkPlot->GetLocation(), 0u);
                for (auto itr = kPlotUnits.begin(); itr != kPlotUnits.end(); ++itr)
                    aAffectedUnits.push_back(*itr);

                const auto& kTradeUnits = pkMap->GetUnits().GetUnits(pkPlot->GetX(),
                    pkPlot->GetY(), 1u);
                for (auto itr = kTradeUnits.begin(); itr != kTradeUnits.end(); ++itr)
                    aAffectedUnits.push_back(*itr);

                const auto& kSpyUnits = pkMap->GetUnits().GetUnits(pkPlot->GetX(),
                    pkPlot->GetY(), 2u);
                for (auto itr = kSpyUnits.begin(); itr != kSpyUnits.end(); ++itr) {
                    const Unit::Instance* pkLoopUnit = Unit::CManager::GetUnit(*itr);
                    if (pkLoopUnit) {
                        Player::Instance& kSpyPlayer = Context::Globals::GetPlayer(pkLoopUnit->GetOwner());
                        if (pkLoopUnit->GetOwner() == eAttackingPlayer ||
                                Game::DiplomaticRelations::Get().IsAllied(kSpyPlayer.GetID(), eAttackingPlayer))
                            aSavedUnits.push_back(*itr);
                        else
                            aAffectedUnits.push_back(*itr);
                    }
                }
                const auto& kReligiousUnits = pkMap->GetUnits().GetUnits(pkPlot->GetX(),
                    pkPlot->GetY(), 3u);
                for (auto itr = kReligiousUnits.begin(); itr != kReligiousUnits.end(); ++itr)
                    aAffectedUnits.push_back(*itr);
            }

            const int iFalloutTurns = weaponDefinition->GetFalloutDuration();
            Game::Fallout::Manager::GetInstance().AddFallout(pkPlot->GetIndex(), iFalloutTurns);
        }
    }

    for (PopulationArray::const_iterator itr = aAffectedPopulations.begin();
            itr != aAffectedPopulations.end(); ++itr) {
        City::Instance* pkCity = City::CManager::EditCity(itr->kCityID);
        if (pkCity) pkCity->ChangePopulation(-itr->iWorkers);
    }

    Unit::Manager& kUnitManager = Unit::Manager::Edit();
    for (AffectedUnitArray::const_iterator itr = aAffectedUnits.begin(); itr != aAffectedUnits.end(); ++itr) {
        Unit::Instance* pkLoopUnit = Unit::CManager::EditUnit(*itr);
        if (pkLoopUnit) {
            int iDamageToUnit = Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
            const int iBlastResistPercent = pkLoopUnit->GetCombatModifiers().GetWMDBlastResistance();
            if (iBlastResistPercent > 0) {
                const int iDamageReduction = (FixedPoint(iBlastResistPercent * 0.01f) *
                    FixedPoint(iDamageToUnit)).AsInt();
                iDamageToUnit -= iDamageReduction;
            }
            kUnitManager.ChangeDamage(pkLoopUnit, iDamageToUnit, eAttackingPlayer);
            if (pkLoopUnit->IsDead()) {
                Reporting::Event::Send(0x754cbd1bu,
                    pkLoopUnit->GetComponentID());
            }
            if (pkLoopUnit->GetOwner() != PlayerTypes::NO_PLAYER && pkLoopUnit->IsCombat()) {
                const PlayerTypes eCombatOwner = pkLoopUnit->GetOwner();
                aAffectedCivIDs[eCombatOwner] = true;
            }
        }
    }

    for (AffectedUnitArray::const_iterator itr = aSavedUnits.begin(); itr != aSavedUnits.end(); ++itr) {
        Unit::Instance* pkLoopUnit = Unit::CManager::EditUnit(*itr);
        if (pkLoopUnit) {
            Player::Instance& kSpyPlayer = Context::Globals::GetPlayer(pkLoopUnit->GetOwner());
            if (pkLoopUnit->GetEspionage().GetOperation() != UnitOperationTypes::NO_OPERATION)
                Rules::Espionage::Get().AbortMission(pkLoopUnit->GetEspionage().GetOperation(),
                    pkLoopUnit);
            const int iReturnTurn = Context::Globals::GetGame()->GetCurrentGameTurn() + 1;
            const PlotCoord kCapitalLocation = kSpyPlayer.GetCities().GetCapitalCity()->GetLocation();
            kSpyPlayer.EditEspionage().MoveSpyOffMap(pkLoopUnit, iReturnTurn, kCapitalLocation);
        }
    }

    Context::Globals::GetGame()->GetSignals().OnNuclearWeaponDetonated.Dispatch(
        &pkPlayer, kLocation, eWMD);
    Reporting::Event::Send(0x9cc603a8u, kLocation,
        static_cast<int>(eAttackingPlayer), static_cast<int>(eWMD));

    for (AffectedCivsMap::const_iterator itr = aAffectedCivIDs.begin();
            itr != aAffectedCivIDs.end(); itr++) {
        if (itr->second) {
            const PlayerTypes ePlayer = itr->first;
            if (ePlayer != PlayerTypes::NO_PLAYER && ePlayer != pkPlayer.GetID() &&
                    pkPlayer.GetDiplomacy().CanDeclareWarOn(ePlayer, WarTypes::SURPRISE_WAR,
                        false, false, -1, nullptr)) {
                pkPlayer.EditDiplomacy().DeclareWarOn(ePlayer, WarTypes::SURPRISE_WAR,
                    false, false, false);
            }
        }
    }
    return true;
}

// Linux XP2 RVA 0x28dd7e0
void Manager::ResolveUnitICBMCombat(const Results& kResults, uint uiParentEventID) {
    (void)uiParentEventID;
    auto* unit = kResults.GetUnit(MEMBER_ATTACKER);
    const auto* plot = Context::Globals::GetMap()->GetPlot(kResults.GetLocation());
    if (!unit || !plot) return;
    if (kResults.GetWMDStatus() == WMD_OK) {
        DetonateWMD(unit->GetOwner(), kResults.GetWMDType(), kResults.GetLocation());
    } else if (kResults.GetWMDStatus() == WMD_FAIL_ATTACKER_LOW_HEALTH) {
        auto&& v_ = Context::Globals::GetPlayer(unit->GetOwner());
        v_.EditWMDs().ChangeWeaponCount(kResults.GetWMDType(), -1);
        auto message = Localization::Lookup("LOC_COMBAT_ICBM_DESTROYED");
        Reporting::Event::Send(0x45b517d6u, unit->GetComponentID(),
                              plot->GetLocation(), message);
    }
    unit->EditExperience().ChangeExperience(kResults.GetExperience(MEMBER_ATTACKER));
    Unit::Operations::Manager::Edit().Clear(unit);
    unit->SetEligibleToHeal(unit->GetHealthModifiers().CanHealAfterAction());
}

// Linux XP2 RVA 0x28d4a40
bool Manager::GenerateUnitICBMCombatResults(Results* pkCombatResults, bool bUseAverageDamage,
        bool bAbridgedResults) {
    auto* attacker = pkCombatResults->GetUnit(MEMBER_ATTACKER);
    auto* antiAir = pkCombatResults->GetUnit(MEMBER_ANTI_AIR);
    auto* plot = Context::Globals::GetMap()->GetPlot(pkCombatResults->GetLocation());
    FixedPoint attackerStrength(attacker->GetCombat(false));
    FixedPoint attackerStrengthModifier(0);
    auto* gameEffects = Context::Globals::GetGame()->GetGameEffects();
    auto& combatProposals = gameEffects->GetCombatProposals();
    int damageToAttacker = 0;
    FixedPoint damagePenalty;

    if (antiAir) {
        GameEffects::ProposedCombat antiAirCombat(attacker, antiAir, plot, CombatTypes::COMBAT_RANGED);
        const auto antiAirHandle = combatProposals.ProposeCombat(antiAirCombat);
        FixedPoint antiAirStrength(antiAir->GetAntiAirCombat());
        FixedPoint antiAirStrengthModifier;
        if (!bAbridgedResults) {
            attackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(attacker,
                pkCombatResults->GetLocation(), antiAir, CombatTypes::COMBAT_RANGED,
                antiAirHandle, pkCombatResults, true);
            antiAirStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(antiAir, plot,
                attacker, CombatTypes::COMBAT_RANGED, antiAirHandle, pkCombatResults, MEMBER_DEFENDER);
        } else {
            attackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(attacker,
                pkCombatResults->GetLocation(), antiAir, CombatTypes::COMBAT_RANGED,
                antiAirHandle, nullptr, true);
            antiAirStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(antiAir, plot,
                attacker, CombatTypes::COMBAT_RANGED, antiAirHandle, nullptr, MEMBER_DEFENDER);
        }
        damageToAttacker = Rules::Combat::Get().CalculateUnitVsUnitDamage(attackerStrength,
            attackerStrengthModifier, antiAirStrength, antiAirStrengthModifier, bUseAverageDamage);
        pkCombatResults->SetDamageFrom(MEMBER_ANTI_AIR, damageToAttacker);
        if (antiAir->GetCombat(false) > 0) {
            const int experience = Rules::Combat::Get().CalculateExperienceEarned(false, attacker,
                antiAir, CombatTypes::COMBAT_RANGED, CombatVersusTypes::COMBAT_UNIT_VS_UNIT, false,
                PlayerTypes::NO_PLAYER);
            pkCombatResults->SetExperience(MEMBER_DEFENDER, experience);
        }
        combatProposals.ForgetCombat(antiAirHandle);
    }

    Rules::Combat::Get().CanDeployWMD(attacker, damageToAttacker, pkCombatResults);
    return true;
}

// Linux XP2 RVA 0x28d4d70
bool Manager::GenerateCityICBMCombatResults(Results* pkCombatResults, bool bUseAverageDamage,
        bool bAbridgedResults) {
    auto* attacker = pkCombatResults->GetDistrict(MEMBER_ATTACKER);
    if (!attacker) return false;
    auto* antiAir = pkCombatResults->GetUnit(MEMBER_ANTI_AIR);
    Context::Globals::GetMap()->GetPlot(pkCombatResults->GetAltSourceLocation());
    auto* targetPlot = Context::Globals::GetMap()->GetPlot(pkCombatResults->GetLocation());
    FixedPoint attackerStrength(attacker->GetAttackStrength(true));
    FixedPoint attackerStrengthModifier(0);
    auto* gameEffects = Context::Globals::GetGame()->GetGameEffects();
    auto& combatProposals = gameEffects->GetCombatProposals();
    int damageToAttacker = 0;
    FixedPoint damagePenalty;

    if (antiAir) {
        GameEffects::ProposedCombat antiAirCombat(attacker, antiAir, targetPlot,
            CombatTypes::COMBAT_RANGED);
        auto antiAirHandle = combatProposals.ProposeCombat(antiAirCombat);
        FixedPoint antiAirStrength(antiAir->GetAntiAirCombat());
        FixedPoint antiAirStrengthModifier;
        if (!bAbridgedResults) {
            antiAirStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(antiAir,
                targetPlot, attacker, CombatTypes::COMBAT_RANGED, antiAirHandle, pkCombatResults,
                MEMBER_DEFENDER);
        } else {
            antiAirStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(antiAir,
                targetPlot, attacker, CombatTypes::COMBAT_RANGED, antiAirHandle, nullptr,
                MEMBER_DEFENDER);
        }
        damageToAttacker = Rules::Combat::Get().CalculateUnitVsUnitDamage(attackerStrength,
            attackerStrengthModifier, antiAirStrength, antiAirStrengthModifier, bUseAverageDamage);
        pkCombatResults->SetDamageFrom(MEMBER_ANTI_AIR, damageToAttacker);
        combatProposals.ForgetCombat(antiAirHandle);
    }

    Rules::Combat::Get().CanDeployWMD(attacker, damageToAttacker, pkCombatResults);
    return true;
}

// Linux XP2 RVA 0x28d5000
bool Manager::GenerateReligiousUnitVsUnitCombatResults(Results* pkCombatResults,
        bool bUseAverageDamage, bool bAbridgedResults) {
    auto* pkAttacker = pkCombatResults->GetUnit(MEMBER_ATTACKER);
    auto* pkDefender = pkCombatResults->GetUnit(MEMBER_DEFENDER);
    auto* pkPlot = Context::Globals::GetMap()->GetPlot(pkCombatResults->GetLocation());
    FixedPoint xAttackerStrength(pkAttacker->GetReligion().GetReligiousStrength());
    FixedPoint xDefenderStrength(pkDefender->GetReligion().GetReligiousStrength());
    FixedPoint xAttackerStrengthModifier(0);
    FixedPoint xDefenseStrengthModifier(0);
    auto* pInstance = Context::Globals::GetGame();
    auto* gameEffects = pInstance->GetGameEffects();
    auto& combatProposals = gameEffects->GetCombatProposals();
    GameEffects::ProposedCombat combat(pkAttacker, pkDefender, pkPlot,
        CombatTypes::COMBAT_RELIGIOUS);
    auto handle = combatProposals.ProposeCombat(combat);

    if (!bAbridgedResults) {
        xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
            pkCombatResults->GetLocation(), pkDefender, CombatTypes::COMBAT_RELIGIOUS, handle,
            pkCombatResults, true);
        xDefenseStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(pkDefender,
            pkPlot, pkAttacker, CombatTypes::COMBAT_RELIGIOUS, handle, pkCombatResults,
            MEMBER_DEFENDER);
    } else {
        xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
            pkCombatResults->GetLocation(), pkDefender, CombatTypes::COMBAT_RELIGIOUS, handle,
            nullptr, true);
        xDefenseStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(pkDefender,
            pkPlot, pkAttacker, CombatTypes::COMBAT_RELIGIOUS, handle, nullptr, MEMBER_DEFENDER);
    }
    combatProposals.ForgetCombat(handle);

    int iDamageToDefender = Rules::Combat::Get().CalculateUnitVsUnitDamage(xDefenderStrength,
        xDefenseStrengthModifier, xAttackerStrength, xAttackerStrengthModifier,
        bUseAverageDamage);
    int iDamageToAttacker = Rules::Combat::Get().CalculateUnitVsUnitDamage(xAttackerStrength,
        xAttackerStrengthModifier, xDefenderStrength, xDefenseStrengthModifier,
        bUseAverageDamage);
    int iTotalDamageToDefender = iDamageToDefender + pkDefender->GetDamage();
    int iTotalDamageToAttacker = iDamageToAttacker + pkAttacker->GetDamage();
    if (iTotalDamageToDefender >= pkDefender->GetMaxDamage() &&
        iTotalDamageToAttacker >= pkAttacker->GetMaxDamage()) {
        int attackerExcessDamage = iTotalDamageToAttacker - pkAttacker->GetMaxDamage();
        int defenderExcessDamage = iTotalDamageToDefender - pkDefender->GetMaxDamage();
        if (attackerExcessDamage > defenderExcessDamage) {
            iDamageToDefender = pkDefender->GetMaxDamage() - pkDefender->GetDamage() - 1;
            iTotalDamageToDefender = iDamageToDefender + pkDefender->GetDamage();
        } else {
            iDamageToAttacker = pkAttacker->GetMaxDamage() - pkAttacker->GetDamage() - 1;
            iTotalDamageToAttacker = iDamageToAttacker + pkAttacker->GetDamage();
        }
    }

    pkCombatResults->SetType(CombatTypes::COMBAT_RELIGIOUS);
    pkCombatResults->SetDamageTo(MEMBER_DEFENDER, iDamageToDefender);
    pkCombatResults->SetDamageFrom(MEMBER_DEFENDER, iDamageToAttacker);
    pkCombatResults->SetFinalDamageTo(MEMBER_DEFENDER, iTotalDamageToDefender);
    pkCombatResults->SetDamageTo(MEMBER_ATTACKER, iDamageToAttacker);
    pkCombatResults->SetFinalDamageTo(MEMBER_ATTACKER, iTotalDamageToAttacker);
    pkCombatResults->SetCombatStrength(MEMBER_ATTACKER, xAttackerStrength.AsInt());
    pkCombatResults->SetCombatStrength(MEMBER_DEFENDER, xDefenderStrength.AsInt());
    pkCombatResults->SetStrengthModifier(MEMBER_ATTACKER, xAttackerStrengthModifier.AsInt());
    pkCombatResults->SetStrengthModifier(MEMBER_DEFENDER, xDefenseStrengthModifier.AsInt());
    pkCombatResults->SetMaxHitPoints(MEMBER_ATTACKER, pkAttacker->GetMaxDamage());
    pkCombatResults->SetMaxHitPoints(MEMBER_DEFENDER, pkDefender->GetMaxDamage());
    bool bAdvance = true;
    if (GetDefenderCount(pkCombatResults->GetLocation(), pkDefender->GetOwner(), true) > 1)
        bAdvance = false;
    pkCombatResults->SetAttackerAdvances(bAdvance);
    pkCombatResults->SetDefenderRetaliates(true);
    return true;
}

// Linux XP2 RVA 0x28cf960
bool Manager::GenerateMeleeUnitVsUnitCombatResults(Results* pkCombatResults,
        bool bUseAverageDamage, bool bAbridgedResults) {
    auto* pkAttacker = pkCombatResults->GetUnit(MEMBER_ATTACKER);
    auto* pkPlot = Context::Globals::GetMap()->GetPlot(pkCombatResults->GetLocation());
    auto* pkDefender = pkCombatResults->GetUnit(MEMBER_DEFENDER);
    FixedPoint xReturnValue(0);
    bool bAmphibiousAttack = false;
    if (pkAttacker->IsEmbarked() && pkPlot)
        bAmphibiousAttack = pkPlot->IsCoastalLand(-1);
    FixedPoint xAttackerStrength(pkAttacker->GetCombat(bAmphibiousAttack));
    FixedPoint xDefenderStrength(pkDefender->GetCombat(false));
    FixedPoint xAttackerStrengthModifier(0);
    FixedPoint xDefenseStrengthModifier(0);
    int iDamageToDefender = 0;
    int iDamageToAttacker = 0;
    int iTotalDamageToDefender = 0;
    int iTotalDamageToAttacker = 0;
    bool bUnitCapture = false;

    if (pkDefender->GetFormationClass() != FormationClassTypes::FORMATION_CLASS_CIVILIAN) {
        auto* pInstance = Context::Globals::GetGame();
        auto* gameEffects = pInstance->GetGameEffects();
        auto& combatProposals = gameEffects->GetCombatProposals();
        GameEffects::ProposedCombat combat(pkAttacker, pkDefender, pkPlot,
            CombatTypes::COMBAT_MELEE);
        const auto handle = combatProposals.ProposeCombat(combat);
        if (!bAbridgedResults) {
            xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
                pkCombatResults->GetLocation(), pkDefender, CombatTypes::COMBAT_MELEE, handle,
                pkCombatResults, true);
            xDefenseStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(pkDefender,
                pkPlot, pkAttacker, CombatTypes::COMBAT_MELEE, handle, pkCombatResults,
                MEMBER_DEFENDER);
        } else {
            xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
                pkCombatResults->GetLocation(), pkDefender, CombatTypes::COMBAT_MELEE, handle,
                nullptr, true);
            xDefenseStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(pkDefender,
                pkPlot, pkAttacker, CombatTypes::COMBAT_MELEE, handle, nullptr, MEMBER_DEFENDER);
        }

        iDamageToDefender = Rules::Combat::Get().CalculateUnitVsUnitDamage(xDefenderStrength,
            xDefenseStrengthModifier, xAttackerStrength, xAttackerStrengthModifier,
            bUseAverageDamage);
        if (pkDefender->IsEmbarked() &&
            !pkDefender->GetCombatModifiers().CanFightWhileEmbarked()) {
            iDamageToAttacker = 0;
        } else {
            iDamageToAttacker = Rules::Combat::Get().CalculateUnitVsUnitDamage(xAttackerStrength,
                xAttackerStrengthModifier, xDefenderStrength, xDefenseStrengthModifier,
                bUseAverageDamage);
        }
        if (pkDefender->GetFormationClass() == FormationClassTypes::FORMATION_CLASS_SUPPORT) {
            iDamageToDefender = Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
        }

        iTotalDamageToDefender = pkDefender->GetDamage() + iDamageToDefender;
        iTotalDamageToAttacker = pkAttacker->GetDamage() + iDamageToAttacker;
        if (iTotalDamageToDefender >= pkDefender->GetMaxDamage()) {
            const auto* combatReference = combatProposals.GetCombatInfo(handle);
            if (combatReference->CanCaptureCombatUnits() && pkAttacker->GetDomain() == pkDefender->GetDomain()) {
                bUnitCapture = true;
                if (!bAbridgedResults && pkCombatResults && !pkDefender->IsBarbarian()) {
                    const int iCaptureChance = Rules::Combat::Get().GetCaptureChance(pkDefender,
                        pkAttacker);
                    auto szString = Localization::Lookup("LOC_COMBAT_PREVIEW_CAPTURE_CHANCE");
                    szString << iCaptureChance;
                    pkCombatResults->AddPreviewText(MEMBER_ATTACKER, Member::OPPONENT, szString);
                }
            }

            if (iTotalDamageToAttacker >= pkAttacker->GetMaxDamage()) {
                const int defenderExcessDamage = iTotalDamageToDefender -
                    pkDefender->GetMaxDamage();
                if (iTotalDamageToAttacker -
                    pkAttacker->GetMaxDamage() <= defenderExcessDamage) {
                    iDamageToAttacker = pkAttacker->GetMaxDamage() - pkAttacker->GetDamage() - 1;
                    iTotalDamageToAttacker = pkAttacker->GetDamage() + iDamageToAttacker;
                } else {
                    iDamageToDefender = pkDefender->GetMaxDamage() - pkDefender->GetDamage() - 1;
                    iTotalDamageToDefender = pkDefender->GetDamage() + iDamageToDefender;
                }
            }
        }
        combatProposals.ForgetCombat(handle);
        (void)bUnitCapture;
    }

    pkCombatResults->SetType(CombatTypes::COMBAT_MELEE);
    pkCombatResults->SetDamageTo(MEMBER_DEFENDER, iDamageToDefender);
    pkCombatResults->SetDamageFrom(MEMBER_DEFENDER, iDamageToAttacker);
    pkCombatResults->SetFinalDamageTo(MEMBER_DEFENDER, iTotalDamageToDefender);
    pkCombatResults->SetDamageTo(MEMBER_ATTACKER, iDamageToAttacker);
    pkCombatResults->SetFinalDamageTo(MEMBER_ATTACKER, iTotalDamageToAttacker);
    pkCombatResults->SetCombatStrength(MEMBER_ATTACKER, xAttackerStrength.AsInt());
    pkCombatResults->SetCombatStrength(MEMBER_DEFENDER, xDefenderStrength.AsInt());
    pkCombatResults->SetStrengthModifier(MEMBER_ATTACKER, xAttackerStrengthModifier.Round());
    pkCombatResults->SetStrengthModifier(MEMBER_DEFENDER, xDefenseStrengthModifier.Round());
    pkCombatResults->SetMaxHitPoints(MEMBER_ATTACKER, pkAttacker->GetMaxDamage());
    pkCombatResults->SetMaxHitPoints(MEMBER_DEFENDER, pkDefender->GetMaxDamage());
    pkCombatResults->SetExperience(MEMBER_DEFENDER,
        Rules::Combat::Get().CalculateExperienceEarned(false, pkAttacker, pkDefender,
            CombatTypes::COMBAT_MELEE, CombatVersusTypes::COMBAT_UNIT_VS_UNIT,
            iTotalDamageToDefender >= Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS(),
            PlayerTypes::NO_PLAYER));
    pkCombatResults->SetExperience(MEMBER_ATTACKER,
        Rules::Combat::Get().CalculateExperienceEarned(true, pkAttacker, pkDefender,
            CombatTypes::COMBAT_MELEE, CombatVersusTypes::COMBAT_UNIT_VS_UNIT,
            iTotalDamageToDefender >= Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS(),
            PlayerTypes::NO_PLAYER));
    const int iMaxHP = Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
    (void)iMaxHP;
    const auto& location = pkCombatResults->GetLocation();
    const bool bAdvance = GetDefenderCount(location, pkDefender->GetOwner(), false) < 2;
    pkCombatResults->SetAttackerAdvances(bAdvance);
    pkCombatResults->SetDefenderRetaliates(true);
    return true;
}

// Linux XP2 RVA 0x28d0110
bool Manager::GenerateMeleeUnitVsDistrictCombatResults(Results* pkCombatResults,
        bool bUseAverageDamage, bool bAbridgedResults) {
    auto* pkAttacker = pkCombatResults->GetUnit(MEMBER_ATTACKER);
    auto* pkDefender = pkCombatResults->GetDistrict(MEMBER_DEFENDER);
    auto* pkPlot = Context::Globals::GetMap()->GetPlot(pkCombatResults->GetLocation());
    const auto eDefenseType = Rules::Combat::Get().GetDefenseType(pkDefender,
        pkCombatResults->GetLocation(), pkAttacker, CombatTypes::COMBAT_MELEE);
    bool bAmphibiousAttack = false;
    if (pkAttacker->IsEmbarked() && pkPlot)
        bAmphibiousAttack = pkPlot->IsCoastalLand(-1);
    FixedPoint xAttackerStrength(pkAttacker->GetCombat(bAmphibiousAttack));
    FixedPoint xDefenderStrength = pkDefender->GetBaseDefenseStrength();
    FixedPoint xAttackerStrengthModifier(0);
    FixedPoint xDefenseStrengthModifier = pkDefender->GetBaseDefenseStrengthModifiers(
        bAbridgedResults ? nullptr : pkCombatResults, false);
    auto* pInstance = Context::Globals::GetGame();
    auto* gameEffects = pInstance->GetGameEffects();
    auto& combatProposals = gameEffects->GetCombatProposals();
    GameEffects::ProposedCombat combat(pkAttacker, pkDefender, pkPlot,
        CombatTypes::COMBAT_MELEE);
    const auto handle = combatProposals.ProposeCombat(combat);
    if (bAbridgedResults) {
        auto&& v_ = Rules::Combat::Get();
        xAttackerStrengthModifier = v_.GetAttackStrengthModifier(pkAttacker,
            pkCombatResults->GetLocation(), pkDefender, eDefenseType, CombatTypes::COMBAT_MELEE,
            handle, nullptr, true);
        xDefenseStrengthModifier += Rules::Combat::Get().GetDefenseStrengthModifier(
            pkDefender, eDefenseType, pkAttacker, CombatTypes::COMBAT_MELEE, handle,
            nullptr, MEMBER_DEFENDER);
    } else {
        xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
            pkCombatResults->GetLocation(), pkDefender, eDefenseType, CombatTypes::COMBAT_MELEE,
            handle, pkCombatResults, true);
        xDefenseStrengthModifier += Rules::Combat::Get().GetDefenseStrengthModifier(
            pkDefender, eDefenseType, pkAttacker, CombatTypes::COMBAT_MELEE, handle,
            pkCombatResults, MEMBER_DEFENDER);
    }
    combatProposals.ForgetCombat(handle);

    int iDamageToAttacker = Rules::Combat::Get().CalculateDamage(pkDefender,
        xDefenderStrength + xDefenseStrengthModifier, pkAttacker,
        xAttackerStrength + xAttackerStrengthModifier, CombatTypes::COMBAT_MELEE,
        bUseAverageDamage);
    int iDamageToDistrict = Rules::Combat::Get().CalculateDamage(pkAttacker,
        xAttackerStrength + xAttackerStrengthModifier, pkDefender,
        xDefenderStrength + xDefenseStrengthModifier,
        DefenseTypes::DISTRICT_DEFENSE_GARRISON, CombatTypes::COMBAT_MELEE,
        bUseAverageDamage);
    int iDamageToDistrictDefenses = Rules::Combat::Get().CalculateDamage(pkAttacker,
        xAttackerStrength + xAttackerStrengthModifier, pkDefender,
        xDefenderStrength + xDefenseStrengthModifier,
        DefenseTypes::DISTRICT_DEFENSE_OUTER, CombatTypes::COMBAT_MELEE,
        bUseAverageDamage);
    int iTotalDamageToAttacker = iDamageToAttacker + pkAttacker->GetDamage();
    int iTotalDamageToDistrict = iDamageToDistrict +
        pkDefender->GetDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON);
    if (iTotalDamageToDistrict >= pkDefender->GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON) &&
        iTotalDamageToAttacker >= pkAttacker->GetMaxDamage()) {
        const int attackerExcessDamage = iTotalDamageToAttacker - pkAttacker->GetMaxDamage();
        const int defenderExcessDamage = iTotalDamageToDistrict -
            pkDefender->GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON);
        if (attackerExcessDamage > defenderExcessDamage) {
            iDamageToDistrict = pkDefender->GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON) -
                pkDefender->GetDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON) - 1;
            iTotalDamageToDistrict = iDamageToDistrict +
                pkDefender->GetDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON);
        } else {
            iDamageToAttacker = pkAttacker->GetMaxDamage() - pkAttacker->GetDamage() - 1;
            iTotalDamageToAttacker = iDamageToAttacker + pkAttacker->GetDamage();
        }
    }
    const bool bIsCaptured = pkDefender->IsCityCenter() &&
        iTotalDamageToDistrict >= pkDefender->GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON);

    pkCombatResults->SetType(CombatTypes::COMBAT_MELEE);
    pkCombatResults->SetDamageTo(MEMBER_DEFENDER, iDamageToDistrict);
    pkCombatResults->SetDamageFrom(MEMBER_DEFENDER, iDamageToAttacker);
    pkCombatResults->SetFinalDamageTo(MEMBER_DEFENDER, iTotalDamageToDistrict);
    pkCombatResults->SetDefenseDamageTo(MEMBER_DEFENDER, iDamageToDistrictDefenses);
    pkCombatResults->SetFinalDefenseDamageTo(MEMBER_DEFENDER, iDamageToDistrictDefenses +
        pkDefender->GetDamage(DefenseTypes::DISTRICT_DEFENSE_OUTER));
    pkCombatResults->SetDamageTo(MEMBER_ATTACKER, iDamageToAttacker);
    pkCombatResults->SetFinalDamageTo(MEMBER_ATTACKER, iTotalDamageToAttacker);
    pkCombatResults->SetDefenseType(eDefenseType);
    pkCombatResults->SetCombatStrength(MEMBER_ATTACKER, xAttackerStrength.AsInt());
    pkCombatResults->SetCombatStrength(MEMBER_DEFENDER, xDefenderStrength.AsInt());
    pkCombatResults->SetStrengthModifier(MEMBER_ATTACKER, xAttackerStrengthModifier.Round());
    pkCombatResults->SetStrengthModifier(MEMBER_DEFENDER, xDefenseStrengthModifier.Round());
    pkCombatResults->SetMaxHitPoints(MEMBER_ATTACKER, pkAttacker->GetMaxDamage());
    pkCombatResults->SetMaxHitPoints(MEMBER_DEFENDER,
        pkDefender->GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON));
    pkCombatResults->SetMaxDefenseHitPoints(MEMBER_DEFENDER,
        pkDefender->GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_OUTER));
    int iExperience = Rules::Combat::Get().CalculateExperienceEarned(true, pkAttacker,
        nullptr, CombatTypes::COMBAT_MELEE, CombatVersusTypes::COMBAT_UNIT_VS_DISTRICT,
        bIsCaptured, pkDefender->GetOwner());
    pkCombatResults->SetExperience(MEMBER_DEFENDER, 0);
    pkCombatResults->SetExperience(MEMBER_ATTACKER, iExperience);
    bool bAdvance = false;
    if (iTotalDamageToDistrict >= pkDefender->GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON)) {
        bAdvance = Rules::Combat::Get().CanCapture(pkAttacker, pkDefender);
        if (bAdvance && pkAttacker->GetDomain() == DomainTypes::DOMAIN_SEA &&
            pkDefender->IsCityCenter()) {
            bAdvance &= Player::Manager::GetInstance().GetPlayer(pkAttacker->GetOwner()).IsMajor();
        }
    }
    pkCombatResults->SetAttackerAdvances(bAdvance);
    pkCombatResults->SetDefenderRetaliates(true);
    auto& kAttackerPlayer = Context::Globals::GetPlayer(pkAttacker->GetOwner());
    pkCombatResults->SetEra(MEMBER_ATTACKER, kAttackerPlayer.GetEra());
    auto& kDefenderPlayer = Context::Globals::GetPlayer(pkDefender->GetOwner());
    pkCombatResults->SetEra(MEMBER_DEFENDER, kDefenderPlayer.GetEra());
    return true;
}

// Linux XP2 RVA 0x28d08c0
bool Manager::GenerateRangedUnitVsUnitCombatResults(Results* pkCombatResults,
        bool bUseAverageDamage, bool bAbridgedResults) {
    auto* pkAttacker = pkCombatResults->GetUnit(MEMBER_ATTACKER);
    auto* pkDefender = pkCombatResults->GetUnit(MEMBER_DEFENDER);
    auto* pkPlot = Context::Globals::GetMap()->GetPlot(pkCombatResults->GetLocation());
    FixedPoint xAttackerStrength(pkAttacker->GetRangedCombat());
    FixedPoint xDefenderStrength(pkDefender->GetCombat(false));
    FixedPoint xAttackerStrengthModifier(0);
    FixedPoint xDefenseStrengthModifier(0);
    auto* pInstance = Context::Globals::GetGame();
    auto* gameEffects = pInstance->GetGameEffects();
    auto& combatProposals = gameEffects->GetCombatProposals();
    GameEffects::ProposedCombat combat(pkAttacker, pkDefender, pkPlot,
        CombatTypes::COMBAT_RANGED);
    unsigned int handle = combatProposals.ProposeCombat(combat);
    if (!bAbridgedResults) {
        xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
            pkCombatResults->GetLocation(), pkDefender, CombatTypes::COMBAT_RANGED, handle,
            pkCombatResults, true);
        xDefenseStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(pkDefender,
            pkPlot, pkAttacker, CombatTypes::COMBAT_RANGED, handle, pkCombatResults,
            MEMBER_DEFENDER);
    } else {
        xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
            pkCombatResults->GetLocation(), pkDefender, CombatTypes::COMBAT_RANGED, handle,
            nullptr, true);
        xDefenseStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(pkDefender,
            pkPlot, pkAttacker, CombatTypes::COMBAT_RANGED, handle, nullptr, MEMBER_DEFENDER);
    }
    int iDamageToDefender = Rules::Combat::Get().CalculateUnitVsUnitDamage(
        xDefenderStrength, xDefenseStrengthModifier, xAttackerStrength,
        xAttackerStrengthModifier, bUseAverageDamage);
    int iTotalDamageToDefender = pkDefender->GetDamage() + iDamageToDefender;
    if (iTotalDamageToDefender >= pkDefender->GetMaxDamage()) {
        const auto* combatReference = combatProposals.GetCombatInfo(handle);
        bool bUnitCapture = combatReference->CanCaptureCombatUnits();
        if (bUnitCapture && pkDefender->GetDomain() == pkAttacker->GetDomain() &&
            !bAbridgedResults && pkCombatResults && !pkDefender->IsBarbarian()) {
            int iCaptureChance = Rules::Combat::Get().GetCaptureChance(pkDefender, pkAttacker);
            auto szString = Localization::Lookup("LOC_COMBAT_PREVIEW_CAPTURE_CHANCE");
            szString << iCaptureChance;
            pkCombatResults->AddPreviewText(MEMBER_ATTACKER, Member::OPPONENT, szString);
        }
    }
    combatProposals.ForgetCombat(handle);

    pkCombatResults->SetType(CombatTypes::COMBAT_RANGED);
    pkCombatResults->SetDamageTo(MEMBER_DEFENDER, iDamageToDefender);
    pkCombatResults->SetFinalDamageTo(MEMBER_DEFENDER, iTotalDamageToDefender);
    pkCombatResults->SetDamageTo(MEMBER_ATTACKER, 0);
    pkCombatResults->SetFinalDamageTo(MEMBER_ATTACKER, 0);
    pkCombatResults->SetCombatStrength(MEMBER_ATTACKER, xAttackerStrength.AsInt());
    pkCombatResults->SetCombatStrength(MEMBER_DEFENDER, xDefenderStrength.AsInt());
    pkCombatResults->SetStrengthModifier(MEMBER_ATTACKER, xAttackerStrengthModifier.Round());
    pkCombatResults->SetStrengthModifier(MEMBER_DEFENDER, xDefenseStrengthModifier.Round());
    pkCombatResults->SetMaxHitPoints(MEMBER_ATTACKER, pkAttacker->GetMaxDamage());
    pkCombatResults->SetMaxHitPoints(MEMBER_DEFENDER, pkDefender->GetMaxDamage());
    pkCombatResults->SetExperience(MEMBER_DEFENDER,
        Rules::Combat::Get().CalculateExperienceEarned(false, pkAttacker, pkDefender,
            CombatTypes::COMBAT_RANGED, CombatVersusTypes::COMBAT_UNIT_VS_UNIT, false,
            PlayerTypes::NO_PLAYER));
    pkCombatResults->SetExperience(MEMBER_ATTACKER,
        Rules::Combat::Get().CalculateExperienceEarned(true, pkAttacker, pkDefender,
            CombatTypes::COMBAT_RANGED, CombatVersusTypes::COMBAT_UNIT_VS_UNIT,
            iTotalDamageToDefender >= Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS(),
            PlayerTypes::NO_PLAYER));
    pkCombatResults->SetAttackerAdvances(false);
    pkCombatResults->SetDefenderRetaliates(false);
    return true;
}

// Linux XP2 RVA 0x28d0de0
bool Manager::GenerateRangedUnitVsDistrictCombatResults(Results* pkCombatResults,
        bool bUseAverageDamage, bool bAbridgedResults) {
    auto* pkAttacker = pkCombatResults->GetUnit(MEMBER_ATTACKER);
    auto* pkDefender = pkCombatResults->GetDistrict(MEMBER_DEFENDER);
    auto* pkPlot = Context::Globals::GetMap()->GetPlot(pkCombatResults->GetLocation());
    GameCore::DefenseTypes eDefenseType = Rules::Combat::Get().GetDefenseType(pkDefender,
        pkCombatResults->GetLocation(), pkAttacker, CombatTypes::COMBAT_RANGED);
    FixedPoint xAttackerStrength(pkAttacker->GetRangedCombat());
    FixedPoint xDefenderStrength = pkDefender->GetBaseDefenseStrength();
    FixedPoint xAttackerStrengthModifier(0);
    FixedPoint xDefenseStrengthModifier = pkDefender->GetBaseDefenseStrengthModifiers(
        bAbridgedResults ? nullptr : pkCombatResults, false);
    auto* pInstance = Context::Globals::GetGame();
    auto* gameEffects = pInstance->GetGameEffects();
    auto& combatProposals = gameEffects->GetCombatProposals();
    GameEffects::ProposedCombat combat(pkAttacker, pkDefender, pkPlot,
        CombatTypes::COMBAT_RANGED);
    unsigned int handle = combatProposals.ProposeCombat(combat);
    if (!bAbridgedResults) {
        xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
            pkCombatResults->GetLocation(), pkDefender, eDefenseType, CombatTypes::COMBAT_RANGED,
            handle, pkCombatResults, true);
        xDefenseStrengthModifier += Rules::Combat::Get().GetDefenseStrengthModifier(
            pkDefender, eDefenseType, pkAttacker, CombatTypes::COMBAT_RANGED, handle,
            pkCombatResults, MEMBER_DEFENDER);
    } else {
        xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
            pkCombatResults->GetLocation(), pkDefender, eDefenseType, CombatTypes::COMBAT_RANGED,
            handle, nullptr, true);
        xDefenseStrengthModifier += Rules::Combat::Get().GetDefenseStrengthModifier(
            pkDefender, eDefenseType, pkAttacker, CombatTypes::COMBAT_RANGED, handle, nullptr,
            MEMBER_DEFENDER);
    }
    combatProposals.ForgetCombat(handle);

    int iDamageToDistrict = Rules::Combat::Get().CalculateDamage(pkAttacker,
        xAttackerStrength + xAttackerStrengthModifier, pkDefender,
        xDefenderStrength + xDefenseStrengthModifier,
        DefenseTypes::DISTRICT_DEFENSE_GARRISON, CombatTypes::COMBAT_RANGED,
        bUseAverageDamage);
    int iDamageToDistrictDefenses = Rules::Combat::Get().CalculateDamage(pkAttacker,
        xAttackerStrength + xAttackerStrengthModifier, pkDefender,
        xDefenderStrength + xDefenseStrengthModifier,
        DefenseTypes::DISTRICT_DEFENSE_OUTER, CombatTypes::COMBAT_RANGED,
        bUseAverageDamage);
    int iTotalDamageToDistrict = iDamageToDistrict + pkDefender->GetDamage(
        DefenseTypes::DISTRICT_DEFENSE_GARRISON);
    int iTotalDamageToDistrictDefenses = iDamageToDistrictDefenses + pkDefender->GetDamage(
        DefenseTypes::DISTRICT_DEFENSE_OUTER);

    pkCombatResults->SetType(CombatTypes::COMBAT_RANGED);
    pkCombatResults->SetDamageTo(MEMBER_DEFENDER, iDamageToDistrict);
    pkCombatResults->SetFinalDamageTo(MEMBER_DEFENDER, iTotalDamageToDistrict);
    pkCombatResults->SetDefenseDamageTo(MEMBER_DEFENDER, iDamageToDistrictDefenses);
    pkCombatResults->SetFinalDefenseDamageTo(MEMBER_DEFENDER, iTotalDamageToDistrictDefenses);
    pkCombatResults->SetDamageTo(MEMBER_ATTACKER, 0);
    pkCombatResults->SetFinalDamageTo(MEMBER_ATTACKER, 0);
    pkCombatResults->SetDefenseType(eDefenseType);
    pkCombatResults->SetCombatStrength(MEMBER_ATTACKER, xAttackerStrength.AsInt());
    pkCombatResults->SetCombatStrength(MEMBER_DEFENDER, xDefenderStrength.AsInt());
    pkCombatResults->SetStrengthModifier(MEMBER_ATTACKER, xAttackerStrengthModifier.Round());
    pkCombatResults->SetStrengthModifier(MEMBER_DEFENDER, xDefenseStrengthModifier.Round());
    pkCombatResults->SetMaxHitPoints(MEMBER_ATTACKER, pkAttacker->GetMaxDamage());
    pkCombatResults->SetMaxHitPoints(MEMBER_DEFENDER,
        pkDefender->GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON));
    pkCombatResults->SetMaxDefenseHitPoints(MEMBER_DEFENDER,
        pkDefender->GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_OUTER));
    if (pkDefender->GetDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON) <
        pkDefender->GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON)) {
        int iExperience = Rules::Combat::Get().CalculateExperienceEarned(true, pkAttacker, nullptr,
            CombatTypes::COMBAT_RANGED, CombatVersusTypes::COMBAT_UNIT_VS_DISTRICT, false,
            pkDefender->GetOwner());
        pkCombatResults->SetExperience(MEMBER_ATTACKER, iExperience);
    }
    pkCombatResults->SetExperience(MEMBER_DEFENDER, 0);
    pkCombatResults->SetAttackerAdvances(false);
    pkCombatResults->SetDefenderRetaliates(false);
    auto& kAttackerPlayer = Context::Globals::GetPlayer(pkAttacker->GetOwner());
    pkCombatResults->SetEra(MEMBER_ATTACKER, kAttackerPlayer.GetEra());
    auto& kDefenderPlayer = Context::Globals::GetPlayer(pkDefender->GetOwner());
    pkCombatResults->SetEra(MEMBER_DEFENDER, kDefenderPlayer.GetEra());
    return true;
}

// Linux XP2 RVA 0x28d1340
bool Manager::GenerateRangedDistrictVsUnitCombatResults(Results* pkCombatResults,
        bool bUseAverageDamage, bool bAbridgedResults) {
    auto* pkAttacker = pkCombatResults->GetDistrict(MEMBER_ATTACKER);
    auto* pkDefender = pkCombatResults->GetUnit(MEMBER_DEFENDER);
    auto* pkPlot = Context::Globals::GetMap()->GetPlot(pkCombatResults->GetLocation());
    FixedPoint xAttackerStrength = pkAttacker->GetAttackStrength(false);
    FixedPoint xDefenderStrength(pkDefender->GetCombat(false));
    FixedPoint xAttackerStrengthModifier(0);
    FixedPoint xDefenseStrengthModifier(0);
    auto* pInstance = Context::Globals::GetGame();
    auto* gameEffects = pInstance->GetGameEffects();
    auto& combatProposals = gameEffects->GetCombatProposals();
    GameEffects::ProposedCombat combat(pkAttacker, pkDefender, pkPlot,
        CombatTypes::COMBAT_RANGED);
    unsigned int handle = combatProposals.ProposeCombat(combat);
    if (!bAbridgedResults) {
        xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
            pkDefender, CombatTypes::COMBAT_RANGED, handle, pkCombatResults, true);
        xDefenseStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(pkDefender,
            pkPlot, pkAttacker, CombatTypes::COMBAT_RANGED, handle, pkCombatResults,
            MEMBER_DEFENDER);
    } else {
        xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
            pkDefender, CombatTypes::COMBAT_RANGED, handle, nullptr, true);
        xDefenseStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(pkDefender,
            pkPlot, pkAttacker, CombatTypes::COMBAT_RANGED, handle, nullptr, MEMBER_DEFENDER);
    }
    combatProposals.ForgetCombat(handle);

    int iDamageToDefender = Rules::Combat::Get().CalculateDamage(pkAttacker,
        xAttackerStrength + xAttackerStrengthModifier, pkDefender,
        xDefenderStrength + xDefenseStrengthModifier,
        CombatTypes::COMBAT_RANGED, bUseAverageDamage);
    int iTotalDamageToDefender = iDamageToDefender + pkDefender->GetDamage();

    pkCombatResults->SetType(CombatTypes::COMBAT_RANGED);
    pkCombatResults->SetDamageTo(MEMBER_DEFENDER, iDamageToDefender);
    pkCombatResults->SetFinalDamageTo(MEMBER_DEFENDER, iTotalDamageToDefender);
    pkCombatResults->SetDamageTo(MEMBER_ATTACKER, 0);
    pkCombatResults->SetFinalDamageTo(MEMBER_ATTACKER, 0);
    pkCombatResults->SetCombatStrength(MEMBER_ATTACKER, xAttackerStrength.AsInt());
    pkCombatResults->SetCombatStrength(MEMBER_DEFENDER, xDefenderStrength.AsInt());
    pkCombatResults->SetStrengthModifier(MEMBER_ATTACKER, xAttackerStrengthModifier.Round());
    pkCombatResults->SetStrengthModifier(MEMBER_DEFENDER, xDefenseStrengthModifier.Round());
    pkCombatResults->SetMaxHitPoints(MEMBER_ATTACKER,
        pkAttacker->GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON));
    pkCombatResults->SetMaxDefenseHitPoints(MEMBER_ATTACKER,
        pkAttacker->GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_OUTER));
    pkCombatResults->SetMaxHitPoints(MEMBER_DEFENDER, pkDefender->GetMaxDamage());
    int iExperience = Rules::Combat::Get().CalculateExperienceEarned(false, nullptr, pkDefender,
            CombatTypes::COMBAT_RANGED, CombatVersusTypes::COMBAT_DISTRICT_VS_UNIT, false,
            PlayerTypes::NO_PLAYER);
    pkCombatResults->SetExperience(MEMBER_DEFENDER, iExperience);
    pkCombatResults->SetExperience(MEMBER_ATTACKER, 0);
    pkCombatResults->SetAttackerAdvances(false);
    pkCombatResults->SetDefenderRetaliates(false);
    auto& kAttackerPlayer = Context::Globals::GetPlayer(pkAttacker->GetOwner());
    pkCombatResults->SetEra(MEMBER_ATTACKER, kAttackerPlayer.GetEra());
    auto& kDefenderPlayer = Context::Globals::GetPlayer(pkDefender->GetOwner());
    pkCombatResults->SetEra(MEMBER_DEFENDER, kDefenderPlayer.GetEra());
    return true;
}

// Linux XP2 RVA 0x28d1750
bool Manager::GenerateBombardUnitVsUnitCombatResults(Results* pkCombatResults,
        bool bUseAverageDamage, bool bAbridgedResults) {
    auto* pkAttacker = pkCombatResults->GetUnit(MEMBER_ATTACKER);
    auto* pkDefender = pkCombatResults->GetUnit(MEMBER_DEFENDER);
    auto* pkPlot = Context::Globals::GetMap()->GetPlot(pkCombatResults->GetLocation());
    FixedPoint xAttackerStrength(pkAttacker->GetBombardCombat());
    FixedPoint xDefenderStrength(pkDefender->GetCombat(false));
    FixedPoint xAttackerStrengthModifier(0);
    FixedPoint xDefenseStrengthModifier(0);
    auto* pInstance = Context::Globals::GetGame();
    auto* gameEffects = pInstance->GetGameEffects();
    auto& combatProposals = gameEffects->GetCombatProposals();
    GameEffects::ProposedCombat combat(pkAttacker, pkDefender, pkPlot,
        CombatTypes::COMBAT_BOMBARD);
    unsigned int handle = combatProposals.ProposeCombat(combat);
    if (!bAbridgedResults) {
        xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
            pkCombatResults->GetLocation(), pkDefender, CombatTypes::COMBAT_BOMBARD, handle,
            pkCombatResults, true);
        xDefenseStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(pkDefender,
            pkPlot, pkAttacker, CombatTypes::COMBAT_BOMBARD, handle, pkCombatResults,
            MEMBER_DEFENDER);
    } else {
        xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
            pkCombatResults->GetLocation(), pkDefender, CombatTypes::COMBAT_BOMBARD, handle,
            nullptr, true);
        xDefenseStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(pkDefender,
            pkPlot, pkAttacker, CombatTypes::COMBAT_BOMBARD, handle, nullptr, MEMBER_DEFENDER);
    }
    combatProposals.ForgetCombat(handle);

    int iDamageToDefender = Rules::Combat::Get().CalculateUnitVsUnitDamage(
        xDefenderStrength, xDefenseStrengthModifier, xAttackerStrength,
        xAttackerStrengthModifier, bUseAverageDamage);
    int iTotalDamageToDefender = iDamageToDefender + pkDefender->GetDamage();

    pkCombatResults->SetType(CombatTypes::COMBAT_BOMBARD);
    pkCombatResults->SetDamageTo(MEMBER_DEFENDER, iDamageToDefender);
    pkCombatResults->SetFinalDamageTo(MEMBER_DEFENDER, iTotalDamageToDefender);
    pkCombatResults->SetDamageTo(MEMBER_ATTACKER, 0);
    pkCombatResults->SetFinalDamageTo(MEMBER_ATTACKER, 0);
    pkCombatResults->SetCombatStrength(MEMBER_ATTACKER, xAttackerStrength.AsInt());
    pkCombatResults->SetCombatStrength(MEMBER_DEFENDER, xDefenderStrength.AsInt());
    pkCombatResults->SetStrengthModifier(MEMBER_ATTACKER, xAttackerStrengthModifier.Round());
    pkCombatResults->SetStrengthModifier(MEMBER_DEFENDER, xDefenseStrengthModifier.Round());
    pkCombatResults->SetMaxHitPoints(MEMBER_ATTACKER, pkAttacker->GetMaxDamage());
    pkCombatResults->SetMaxHitPoints(MEMBER_DEFENDER, pkDefender->GetMaxDamage());
    int iExperience = Rules::Combat::Get().CalculateExperienceEarned(false, pkAttacker, pkDefender,
            CombatTypes::COMBAT_BOMBARD, CombatVersusTypes::COMBAT_UNIT_VS_UNIT, false,
            PlayerTypes::NO_PLAYER);
    pkCombatResults->SetExperience(MEMBER_DEFENDER, iExperience);
    iExperience = Rules::Combat::Get().CalculateExperienceEarned(true, pkAttacker, pkDefender,
            CombatTypes::COMBAT_BOMBARD, CombatVersusTypes::COMBAT_UNIT_VS_UNIT,
            iTotalDamageToDefender >= Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS(),
            PlayerTypes::NO_PLAYER);
    pkCombatResults->SetExperience(MEMBER_ATTACKER, iExperience);
    pkCombatResults->SetAttackerAdvances(false);
    pkCombatResults->SetDefenderRetaliates(false);
    return true;
}

// Linux XP2 RVA 0x28d1b80
bool Manager::GenerateBombardUnitVsDistrictCombatResults(Results* pkCombatResults,
        bool bUseAverageDamage, bool bAbridgedResults) {
    auto* pkAttacker = pkCombatResults->GetUnit(MEMBER_ATTACKER);
    auto* pkDefender = pkCombatResults->GetDistrict(MEMBER_DEFENDER);
    auto* pkPlot = Context::Globals::GetMap()->GetPlot(pkCombatResults->GetLocation());
    GameCore::DefenseTypes eDefenseType = Rules::Combat::Get().GetDefenseType(pkDefender,
        pkCombatResults->GetLocation(), pkAttacker, CombatTypes::COMBAT_BOMBARD);
    FixedPoint xAttackerStrength(pkAttacker->GetBombardCombat());
    FixedPoint xDefenderStrength = pkDefender->GetBaseDefenseStrength();
    FixedPoint xAttackerStrengthModifier(0);
    FixedPoint xDefenseStrengthModifier = pkDefender->GetBaseDefenseStrengthModifiers(
        bAbridgedResults ? nullptr : pkCombatResults, false);
    auto* pInstance = Context::Globals::GetGame();
    auto* gameEffects = pInstance->GetGameEffects();
    auto& combatProposals = gameEffects->GetCombatProposals();
    GameEffects::ProposedCombat combat(pkAttacker, pkDefender, pkPlot,
        CombatTypes::COMBAT_BOMBARD);
    unsigned int handle = combatProposals.ProposeCombat(combat);
    if (!bAbridgedResults) {
        xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
            pkCombatResults->GetLocation(), pkDefender, eDefenseType, CombatTypes::COMBAT_BOMBARD,
            handle, pkCombatResults, true);
        xDefenseStrengthModifier += Rules::Combat::Get().GetDefenseStrengthModifier(
            pkDefender, eDefenseType, pkAttacker, CombatTypes::COMBAT_BOMBARD, handle,
            pkCombatResults, MEMBER_DEFENDER);
    } else {
        xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
            pkCombatResults->GetLocation(), pkDefender, eDefenseType, CombatTypes::COMBAT_BOMBARD,
            handle, nullptr, true);
        xDefenseStrengthModifier += Rules::Combat::Get().GetDefenseStrengthModifier(
            pkDefender, eDefenseType, pkAttacker, CombatTypes::COMBAT_BOMBARD, handle, nullptr,
            MEMBER_DEFENDER);
    }
    combatProposals.ForgetCombat(handle);

    int iDamageToDistrict = Rules::Combat::Get().CalculateDamage(pkAttacker,
        xAttackerStrength + xAttackerStrengthModifier, pkDefender,
        xDefenderStrength + xDefenseStrengthModifier,
        DefenseTypes::DISTRICT_DEFENSE_GARRISON, CombatTypes::COMBAT_BOMBARD,
        bUseAverageDamage);
    int iTotalDamageToDistrict = iDamageToDistrict + pkDefender->GetDamage(
        DefenseTypes::DISTRICT_DEFENSE_GARRISON);
    int iDamageToDistrictDefenses = Rules::Combat::Get().CalculateDamage(pkAttacker,
        xAttackerStrength + xAttackerStrengthModifier, pkDefender,
        xDefenderStrength + xDefenseStrengthModifier,
        DefenseTypes::DISTRICT_DEFENSE_OUTER, CombatTypes::COMBAT_BOMBARD,
        bUseAverageDamage);
    int iTotalDamageToDistrictDefenses = iDamageToDistrictDefenses + pkDefender->GetDamage(
        DefenseTypes::DISTRICT_DEFENSE_OUTER);

    pkCombatResults->SetType(CombatTypes::COMBAT_BOMBARD);
    pkCombatResults->SetDamageTo(MEMBER_DEFENDER, iDamageToDistrict);
    pkCombatResults->SetFinalDamageTo(MEMBER_DEFENDER, iTotalDamageToDistrict);
    pkCombatResults->SetDefenseDamageTo(MEMBER_DEFENDER, iDamageToDistrictDefenses);
    pkCombatResults->SetFinalDefenseDamageTo(MEMBER_DEFENDER, iTotalDamageToDistrictDefenses);
    pkCombatResults->SetDamageTo(MEMBER_ATTACKER, 0);
    pkCombatResults->SetFinalDamageTo(MEMBER_ATTACKER, 0);
    pkCombatResults->SetDefenseType(eDefenseType);
    pkCombatResults->SetCombatStrength(MEMBER_ATTACKER, xAttackerStrength.AsInt());
    pkCombatResults->SetCombatStrength(MEMBER_DEFENDER, xDefenderStrength.AsInt());
    pkCombatResults->SetStrengthModifier(MEMBER_ATTACKER, xAttackerStrengthModifier.Round());
    pkCombatResults->SetStrengthModifier(MEMBER_DEFENDER, xDefenseStrengthModifier.Round());
    pkCombatResults->SetMaxHitPoints(MEMBER_ATTACKER, pkAttacker->GetMaxDamage());
    pkCombatResults->SetMaxHitPoints(MEMBER_DEFENDER,
        pkDefender->GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON));
    pkCombatResults->SetMaxDefenseHitPoints(MEMBER_DEFENDER,
        pkDefender->GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_OUTER));
    if (pkDefender->GetDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON) <
        pkDefender->GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON)) {
        int iExperience = Rules::Combat::Get().CalculateExperienceEarned(true, pkAttacker, nullptr,
            CombatTypes::COMBAT_BOMBARD, CombatVersusTypes::COMBAT_UNIT_VS_DISTRICT, false,
            pkDefender->GetOwner());
        pkCombatResults->SetExperience(MEMBER_ATTACKER, iExperience);
    }
    pkCombatResults->SetExperience(MEMBER_DEFENDER, 0);
    pkCombatResults->SetAttackerAdvances(false);
    pkCombatResults->SetDefenderRetaliates(false);
    auto& kAttackerPlayer = Context::Globals::GetPlayer(pkAttacker->GetOwner());
    pkCombatResults->SetEra(MEMBER_ATTACKER, kAttackerPlayer.GetEra());
    auto& kDefenderPlayer = Context::Globals::GetPlayer(pkDefender->GetOwner());
    pkCombatResults->SetEra(MEMBER_DEFENDER, kDefenderPlayer.GetEra());
    return true;
}

// Linux XP2 RVA 0x28d3a60
bool Manager::GenerateAirUnitVsDistrictCombatResults(Results* pkCombatResults,
        bool bUseAverageDamage, bool bAbridgedResults) {
    auto* pkAttacker = pkCombatResults->GetUnit(MEMBER_ATTACKER);
    auto* pkDefender = pkCombatResults->GetDistrict(MEMBER_DEFENDER);
    auto* pkInterceptor = pkCombatResults->GetUnit(MEMBER_INTERCEPTOR);
    auto* pkAntiAir = pkCombatResults->GetUnit(MEMBER_ANTI_AIR);
    auto* pkPlot = Context::Globals::GetMap()->GetPlot(pkCombatResults->GetLocation());
    FixedPoint xAttackerStrength(pkAttacker->GetCombat(true));
    FixedPoint xDefenderStrength = pkDefender->GetBaseDefenseStrength();
    FixedPoint xAttackerStrengthModifier(0);
    FixedPoint xDefenseStrengthModifier = pkDefender->GetBaseDefenseStrengthModifiers(
        bAbridgedResults ? nullptr : pkCombatResults, false);
    auto* pInstance = Context::Globals::GetGame();
    auto* gameEffects = pInstance->GetGameEffects();
    auto& combatProposals = gameEffects->GetCombatProposals();
    int iDamageToAttacker = 0;
    int iDamageToInterceptor = 0;
    int iTotalDamageToInterceptor = 0;
    FixedPoint xDamagePenalty(0);
    FixedPoint xInterceptorDamagePenalty(0);

    if (pkInterceptor) {
        FixedPoint xInterceptorStrength;
        FixedPoint xInterceptorStrengthModifier;
        GameEffects::ProposedCombat combat(pkAttacker, pkInterceptor, pkPlot,
            CombatTypes::COMBAT_MELEE);
        const auto handle = combatProposals.ProposeCombat(combat);
        xInterceptorStrength = pkInterceptor->GetCombat(false);
        if (!bAbridgedResults) {
            xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(
                pkAttacker, pkCombatResults->GetLocation(), pkInterceptor,
                CombatTypes::COMBAT_MELEE, handle, pkCombatResults, false);
            xInterceptorStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(
                pkInterceptor, pkPlot, pkAttacker, CombatTypes::COMBAT_MELEE, handle,
                pkCombatResults, MEMBER_INTERCEPTOR);
        } else {
            xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(
                pkAttacker, pkCombatResults->GetLocation(), pkInterceptor,
                CombatTypes::COMBAT_MELEE, handle, nullptr, true);
            xInterceptorStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(
                pkInterceptor, pkPlot, pkAttacker, CombatTypes::COMBAT_MELEE, handle, nullptr,
                MEMBER_DEFENDER);
        }
        int iDamageToAttackerFromInterceptor = Rules::Combat::Get().CalculateUnitVsUnitDamage(
            xAttackerStrength, xAttackerStrengthModifier, xInterceptorStrength,
            xInterceptorStrengthModifier, bUseAverageDamage);
        iDamageToAttacker += iDamageToAttackerFromInterceptor;
        if (!bAbridgedResults) {
            int iPercentDamaged = (pkAttacker->GetDamage() + iDamageToAttacker) * 100 /
                Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
            xInterceptorDamagePenalty = Rules::Combat::Get().GetStrengthReductionForDamage(
                iPercentDamaged,
                pkAttacker->GetCombatModifiers().GetStrengthReductionForDamageModifier(), -1,
                nullptr);
            auto szString = Localization::Lookup("LOC_COMBAT_PREVIEW_DAMAGE_FROM_INTERCEPTOR");
            szString << xInterceptorDamagePenalty.Round();
            pkCombatResults->AddPreviewText(MEMBER_ATTACKER, Member::INTERCEPTOR, szString);
        }
        iDamageToInterceptor = Rules::Combat::Get().CalculateUnitVsUnitDamage(
            xInterceptorStrength, xInterceptorStrengthModifier, xAttackerStrength,
            xAttackerStrengthModifier,
            bUseAverageDamage);
        iTotalDamageToInterceptor = pkInterceptor->GetDamage() + iDamageToInterceptor;
        pkCombatResults->SetDamageTo(MEMBER_INTERCEPTOR, iDamageToInterceptor);
        pkCombatResults->SetDamageFrom(MEMBER_INTERCEPTOR, iDamageToAttackerFromInterceptor);
        pkCombatResults->SetFinalDamageTo(MEMBER_INTERCEPTOR, iTotalDamageToInterceptor);
        pkCombatResults->SetCombatStrength(MEMBER_INTERCEPTOR, xInterceptorStrength.AsInt());
        pkCombatResults->SetStrengthModifier(MEMBER_INTERCEPTOR,
            xInterceptorStrengthModifier.Round());
        pkCombatResults->SetMaxHitPoints(MEMBER_INTERCEPTOR, pkInterceptor->GetMaxDamage());
        const int iExperience = Rules::Combat::Get().CalculateExperienceEarned(false, pkAttacker,
            pkInterceptor, CombatTypes::COMBAT_MELEE, CombatVersusTypes::COMBAT_UNIT_VS_UNIT,
            iTotalDamageToInterceptor >= Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS(),
            PlayerTypes::NO_PLAYER);
        pkCombatResults->SetExperience(MEMBER_INTERCEPTOR, iExperience);
        combatProposals.ForgetCombat(handle);
    }

    if (pkAntiAir) {
        GameEffects::ProposedCombat combat(pkAttacker, pkAntiAir, pkPlot,
            CombatTypes::COMBAT_RANGED);
        const auto handle = combatProposals.ProposeCombat(combat);
        FixedPoint xAntiAirStrength(pkAntiAir->GetAntiAirCombat());
        FixedPoint xAntiAirStrengthModifier;
        if (!bAbridgedResults) {
            xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(
                pkAttacker, pkCombatResults->GetLocation(), pkAntiAir, CombatTypes::COMBAT_RANGED,
                handle, pkCombatResults, false);
            xAntiAirStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(
                pkAntiAir, pkPlot, pkAttacker, CombatTypes::COMBAT_RANGED, handle, pkCombatResults,
                MEMBER_ANTI_AIR);
        } else {
            xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(
                pkAttacker, pkCombatResults->GetLocation(), pkAntiAir, CombatTypes::COMBAT_RANGED,
                handle, nullptr, true);
            xAntiAirStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(
                pkAntiAir, pkPlot, pkAttacker, CombatTypes::COMBAT_RANGED, handle, nullptr,
                MEMBER_DEFENDER);
        }
        int iDamageToAttackerFromAA = Rules::Combat::Get().CalculateUnitVsUnitDamage(
            xAttackerStrength, xAttackerStrengthModifier, xAntiAirStrength,
            xAntiAirStrengthModifier,
            bUseAverageDamage);
        iDamageToAttacker += iDamageToAttackerFromAA;
        if (!bAbridgedResults) {
            int iPercentDamaged = (pkAttacker->GetDamage() + iDamageToAttacker) * 100 /
                Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
            auto szString = Localization::Lookup("LOC_COMBAT_PREVIEW_DAMAGE_FROM_ANTI_AIR");
            szString << (Rules::Combat::Get().GetStrengthReductionForDamage(iPercentDamaged,
                pkAttacker->GetCombatModifiers().GetStrengthReductionForDamageModifier(), -1,
                nullptr) - xInterceptorDamagePenalty).Round();
            pkCombatResults->AddPreviewText(MEMBER_ATTACKER, Member::ANTI_AIR, szString);
        }
        pkCombatResults->SetDamageFrom(MEMBER_ANTI_AIR, iDamageToAttackerFromAA);
        pkCombatResults->SetCombatStrength(MEMBER_ANTI_AIR, xAntiAirStrength.AsInt());
        pkCombatResults->SetStrengthModifier(MEMBER_ANTI_AIR, xAntiAirStrengthModifier.Round());
        if (pkAntiAir->GetCombat(false) > 0) {
            const int iExperience = Rules::Combat::Get().CalculateExperienceEarned(false, pkAttacker,
                pkAntiAir, CombatTypes::COMBAT_RANGED, CombatVersusTypes::COMBAT_UNIT_VS_UNIT,
                false, PlayerTypes::NO_PLAYER);
            pkCombatResults->SetExperience(MEMBER_ANTI_AIR, iExperience);
        }
        combatProposals.ForgetCombat(handle);
    }

    CombatTypes eCombat = CombatTypes::COMBAT_MELEE;
    int iRangedStrength = pkAttacker->GetRangedCombat();
    int iBombardStrength = pkAttacker->GetBombardCombat();
    if (iRangedStrength > iBombardStrength) {
        xAttackerStrength = FixedPoint(iRangedStrength);
        eCombat = CombatTypes::COMBAT_RANGED;
    } else if (iBombardStrength > iRangedStrength) {
        xAttackerStrength = FixedPoint(iBombardStrength);
        eCombat = CombatTypes::COMBAT_BOMBARD;
    }
    auto eDefenseType = Rules::Combat::Get().GetDefenseType(pkDefender,
        pkCombatResults->GetLocation(), pkAttacker, eCombat);
    GameEffects::ProposedCombat combat(pkAttacker, pkDefender, pkPlot, eCombat);
    const auto handle = combatProposals.ProposeCombat(combat);
    if (!pkAttacker->GetCombatModifiers().IsNoReductionForDamage()) {
        int iPercentDamaged = (pkAttacker->GetDamage() + iDamageToAttacker) * 100 /
            Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
        xDamagePenalty = xDamagePenalty -
            Rules::Combat::Get().GetStrengthReductionForDamage(iPercentDamaged,
                pkAttacker->GetCombatModifiers().GetStrengthReductionForDamageModifier(), -1,
                nullptr);
    }
    if (!bAbridgedResults) {
        xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
            pkCombatResults->GetLocation(), pkDefender, eDefenseType, eCombat, handle,
            pkCombatResults, true);
        xAttackerStrengthModifier += xDamagePenalty;
        xDefenseStrengthModifier += Rules::Combat::Get().GetDefenseStrengthModifier(pkDefender,
            eDefenseType, pkAttacker, eCombat, handle, pkCombatResults, MEMBER_DEFENDER);
    } else {
        xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
            pkCombatResults->GetLocation(), pkDefender, eDefenseType, eCombat, handle, nullptr,
            true);
        xAttackerStrengthModifier += xDamagePenalty;
        xDefenseStrengthModifier += Rules::Combat::Get().GetDefenseStrengthModifier(pkDefender,
            eDefenseType, pkAttacker, eCombat, handle, nullptr, MEMBER_DEFENDER);
    }
    combatProposals.ForgetCombat(handle);

    int iTotalDamageToAttacker = pkAttacker->GetDamage() + iDamageToAttacker;
    int iDamageToDistrict = Rules::Combat::Get().CalculateDamage(pkAttacker,
        xAttackerStrength + xAttackerStrengthModifier, pkDefender,
        xDefenderStrength + xDefenseStrengthModifier,
        DefenseTypes::DISTRICT_DEFENSE_GARRISON, eCombat, bUseAverageDamage);
    int iDamageToDistrictDefenses = Rules::Combat::Get().CalculateDamage(pkAttacker,
        xAttackerStrength + xAttackerStrengthModifier, pkDefender,
        xDefenderStrength + xDefenseStrengthModifier,
        DefenseTypes::DISTRICT_DEFENSE_OUTER, eCombat, bUseAverageDamage);
    int iTotalDamageToDistrict = pkDefender->GetDamage(
        DefenseTypes::DISTRICT_DEFENSE_GARRISON) + iDamageToDistrict;
    int iTotalDamageToDistrictDefenses = pkDefender->GetDamage(
        DefenseTypes::DISTRICT_DEFENSE_OUTER) + iDamageToDistrictDefenses;

    pkCombatResults->SetType(CombatTypes::COMBAT_AIR);
    pkCombatResults->SetDamageTo(MEMBER_DEFENDER, iDamageToDistrict);
    pkCombatResults->SetFinalDamageTo(MEMBER_DEFENDER, iTotalDamageToDistrict);
    pkCombatResults->SetDefenseDamageTo(MEMBER_DEFENDER, iDamageToDistrictDefenses);
    pkCombatResults->SetFinalDefenseDamageTo(MEMBER_DEFENDER, iTotalDamageToDistrictDefenses);
    pkCombatResults->SetDamageTo(MEMBER_ATTACKER, iDamageToAttacker);
    pkCombatResults->SetFinalDamageTo(MEMBER_ATTACKER, iTotalDamageToAttacker);
    pkCombatResults->SetFinalDamageTo(MEMBER_INTERCEPTOR, iTotalDamageToInterceptor);
    pkCombatResults->SetCombatStrength(MEMBER_ATTACKER, xAttackerStrength.AsInt());
    pkCombatResults->SetCombatStrength(MEMBER_DEFENDER, xDefenderStrength.AsInt());
    pkCombatResults->SetStrengthModifier(MEMBER_ATTACKER, xAttackerStrengthModifier.Round());
    pkCombatResults->SetStrengthModifier(MEMBER_DEFENDER, xDefenseStrengthModifier.Round());
    pkCombatResults->SetMaxHitPoints(MEMBER_ATTACKER, pkAttacker->GetMaxDamage());
    pkCombatResults->SetMaxHitPoints(MEMBER_DEFENDER,
        pkDefender->GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON));
    pkCombatResults->SetMaxDefenseHitPoints(MEMBER_DEFENDER,
        pkDefender->GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_OUTER));
    if (pkDefender->GetDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON) <
            pkDefender->GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON)) {
        const int iExperience = Rules::Combat::Get().CalculateExperienceEarned(true, pkAttacker,
            nullptr, eCombat, CombatVersusTypes::COMBAT_UNIT_VS_DISTRICT,
            iTotalDamageToAttacker >= Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS(),
            pkDefender->GetOwner());
        pkCombatResults->SetExperience(MEMBER_ATTACKER, iExperience);
    }
    pkCombatResults->SetExperience(MEMBER_DEFENDER, 0);
    pkCombatResults->SetAttackerAdvances(false);
    pkCombatResults->SetDefenderRetaliates(false);
    auto& kAttackerPlayer = Context::Globals::GetPlayer(pkAttacker->GetOwner());
    pkCombatResults->SetEra(MEMBER_ATTACKER, kAttackerPlayer.GetEra());
    auto& kDefenderPlayer = Context::Globals::GetPlayer(pkDefender->GetOwner());
    pkCombatResults->SetEra(MEMBER_DEFENDER, kDefenderPlayer.GetEra());
    return true;
}

// Linux XP2 RVA 0x28d2a40
bool Manager::GenerateAirUnitVsUnitCombatResults(Results* pkCombatResults,
        bool bUseAverageDamage, bool bAbridgedResults) {
    auto* pkAttacker = pkCombatResults->GetUnit(MEMBER_ATTACKER);
    auto* pkDefender = pkCombatResults->GetUnit(MEMBER_DEFENDER);
    auto* pkInterceptor = pkCombatResults->GetUnit(MEMBER_INTERCEPTOR);
    auto* pkAntiAir = pkCombatResults->GetUnit(MEMBER_ANTI_AIR);
    auto* pkPlot = Context::Globals::GetMap()->GetPlot(pkCombatResults->GetLocation());
    bool bDefenderCausesDamage = false;
    const auto& definition = pkDefender->GetDefinition();
    const auto* promotionClass = definition ? definition->GetPromotionClass() : nullptr;
    bool bIgnoreDefenderEmbarked = false;
    if (promotionClass && std::strcmp(promotionClass, "PROMOTION_CLASS_AIR_FIGHTER") == 0) {
        bDefenderCausesDamage = true;
        bIgnoreDefenderEmbarked = true;
    }

    FixedPoint xAttackerStrength(pkAttacker->GetCombat(true));
    FixedPoint xDefenderStrength(pkDefender->GetCombat(bIgnoreDefenderEmbarked));
    FixedPoint xDefenseStrengthModifier(0);
    FixedPoint xAttackerStrengthModifier(0);
    FixedPoint xDefenseAntiAir(pkDefender->GetAntiAirCombat());
    if (!bDefenderCausesDamage && xDefenseAntiAir > FixedPoint(0)) {
        xDefenderStrength = xDefenseAntiAir;
        bDefenderCausesDamage = true;
    }

    auto* pInstance = Context::Globals::GetGame();
    auto* gameEffects = pInstance->GetGameEffects();
    auto& combatProposals = gameEffects->GetCombatProposals();
    int iDamageToAttacker = 0;
    int iDamageToDefender = 0;
    int iDamageToInterceptor = 0;
    int iTotalDamageToInterceptor = 0;
    FixedPoint xDamagePenalty;
    FixedPoint xInterceptorDamagePenalty(0);

    if (pkInterceptor) {
        GameEffects::ProposedCombat combat(pkAttacker, pkInterceptor, pkPlot,
            CombatTypes::COMBAT_MELEE);
        const auto handle = combatProposals.ProposeCombat(combat);
        FixedPoint xInterceptorStrength(pkInterceptor->GetCombat(false));
        FixedPoint xInterceptorStrengthModifier;
        if (!bAbridgedResults) {
            xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(
                pkAttacker, pkCombatResults->GetLocation(), pkInterceptor,
                CombatTypes::COMBAT_MELEE, handle, pkCombatResults, false);
            xInterceptorStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(
                pkInterceptor, pkPlot, pkAttacker, CombatTypes::COMBAT_MELEE, handle,
                pkCombatResults, MEMBER_INTERCEPTOR);
        } else {
            xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(
                pkAttacker, pkCombatResults->GetLocation(), pkInterceptor,
                CombatTypes::COMBAT_MELEE, handle, nullptr, true);
            xInterceptorStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(
                pkInterceptor, pkPlot, pkAttacker, CombatTypes::COMBAT_MELEE, handle, nullptr,
                MEMBER_DEFENDER);
        }
        int iDamageToAttackerFromInterceptor = Rules::Combat::Get().CalculateUnitVsUnitDamage(
            xAttackerStrength, xAttackerStrengthModifier, xInterceptorStrength,
            xInterceptorStrengthModifier, bUseAverageDamage);
        iDamageToAttacker += iDamageToAttackerFromInterceptor;
        if (!bAbridgedResults) {
            int iPercentDamaged = (pkAttacker->GetDamage() + iDamageToAttacker) * 100 /
                Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
            xInterceptorDamagePenalty = Rules::Combat::Get().GetStrengthReductionForDamage(
                iPercentDamaged,
                pkAttacker->GetCombatModifiers().GetStrengthReductionForDamageModifier(), -1,
                nullptr);
            auto szString = Localization::Lookup("LOC_COMBAT_PREVIEW_DAMAGE_FROM_INTERCEPTOR");
            szString << xInterceptorDamagePenalty.Round();
            pkCombatResults->AddPreviewText(MEMBER_ATTACKER, Member::INTERCEPTOR, szString);
        }
        iDamageToInterceptor = Rules::Combat::Get().CalculateUnitVsUnitDamage(
            xInterceptorStrength, xInterceptorStrengthModifier, xAttackerStrength,
            xAttackerStrengthModifier,
            bUseAverageDamage);
        iTotalDamageToInterceptor = pkInterceptor->GetDamage() + iDamageToInterceptor;
        pkCombatResults->SetDamageTo(MEMBER_INTERCEPTOR, iDamageToInterceptor);
        pkCombatResults->SetDamageFrom(MEMBER_INTERCEPTOR, iDamageToAttackerFromInterceptor);
        pkCombatResults->SetFinalDamageTo(MEMBER_INTERCEPTOR, iTotalDamageToInterceptor);
        pkCombatResults->SetCombatStrength(MEMBER_INTERCEPTOR, xInterceptorStrength.AsInt());
        pkCombatResults->SetStrengthModifier(MEMBER_INTERCEPTOR,
            xInterceptorStrengthModifier.Round());
        pkCombatResults->SetMaxHitPoints(MEMBER_INTERCEPTOR, pkInterceptor->GetMaxDamage());
        const int iExperience = Rules::Combat::Get().CalculateExperienceEarned(false, pkAttacker,
            pkInterceptor, CombatTypes::COMBAT_MELEE, CombatVersusTypes::COMBAT_UNIT_VS_UNIT,
            false,
            PlayerTypes::NO_PLAYER);
        pkCombatResults->SetExperience(MEMBER_INTERCEPTOR, iExperience);
        combatProposals.ForgetCombat(handle);
    }

    if (pkAntiAir) {
        GameEffects::ProposedCombat combat(pkAttacker, pkAntiAir, pkPlot,
            CombatTypes::COMBAT_RANGED);
        const auto handle = combatProposals.ProposeCombat(combat);
        FixedPoint xAntiAirStrength(pkAntiAir->GetAntiAirCombat());
        FixedPoint xAntiAirStrengthModifier;
        if (!bAbridgedResults) {
            xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(
                pkAttacker, pkCombatResults->GetLocation(), pkAntiAir, CombatTypes::COMBAT_RANGED,
                handle, pkCombatResults, false);
            xAntiAirStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(
                pkAntiAir, pkPlot, pkAttacker, CombatTypes::COMBAT_RANGED, handle, pkCombatResults,
                MEMBER_ANTI_AIR);
        } else {
            xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(
                pkAttacker, pkCombatResults->GetLocation(), pkAntiAir, CombatTypes::COMBAT_RANGED,
                handle, nullptr, true);
            xAntiAirStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(
                pkAntiAir, pkPlot, pkAttacker, CombatTypes::COMBAT_RANGED, handle, nullptr,
                MEMBER_DEFENDER);
        }
        int iDamageToAttackerFromAA = Rules::Combat::Get().CalculateUnitVsUnitDamage(
            xAttackerStrength, xAttackerStrengthModifier, xAntiAirStrength,
            xAntiAirStrengthModifier,
            bUseAverageDamage);
        iDamageToAttacker += iDamageToAttackerFromAA;
        if (!bAbridgedResults) {
            int iPercentDamaged = (pkAttacker->GetDamage() + iDamageToAttacker) * 100 /
                Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
            auto szString = Localization::Lookup("LOC_COMBAT_PREVIEW_DAMAGE_FROM_ANTI_AIR");
            szString << (Rules::Combat::Get().GetStrengthReductionForDamage(iPercentDamaged,
                pkAttacker->GetCombatModifiers().GetStrengthReductionForDamageModifier(), -1,
                nullptr) - xInterceptorDamagePenalty).Round();
            pkCombatResults->AddPreviewText(MEMBER_ATTACKER, Member::ANTI_AIR, szString);
        }
        pkCombatResults->SetDamageFrom(MEMBER_ANTI_AIR, iDamageToAttackerFromAA);
        pkCombatResults->SetCombatStrength(MEMBER_ANTI_AIR, xAntiAirStrength.AsInt());
        pkCombatResults->SetStrengthModifier(MEMBER_ANTI_AIR, xAntiAirStrengthModifier.Round());
        if (pkAntiAir->GetCombat(false) > 0) {
            const int iExperience = Rules::Combat::Get().CalculateExperienceEarned(false, pkAttacker,
                pkAntiAir, CombatTypes::COMBAT_RANGED, CombatVersusTypes::COMBAT_UNIT_VS_UNIT,
                false, PlayerTypes::NO_PLAYER);
            pkCombatResults->SetExperience(MEMBER_ANTI_AIR, iExperience);
        }
        combatProposals.ForgetCombat(handle);
    }

    CombatTypes eCombat = CombatTypes::NO_COMBAT;
    if (pkDefender->GetDomain() == DomainTypes::DOMAIN_AIR) {
        eCombat = CombatTypes::COMBAT_MELEE;
    } else {
        int iRangedStrength = pkAttacker->GetRangedCombat();
        int iBombardStrength = pkAttacker->GetBombardCombat();
        if (iRangedStrength > iBombardStrength) {
            xAttackerStrength = FixedPoint(iRangedStrength);
            eCombat = CombatTypes::COMBAT_RANGED;
        } else if (iBombardStrength > iRangedStrength) {
            xAttackerStrength = FixedPoint(iBombardStrength);
            eCombat = CombatTypes::COMBAT_BOMBARD;
        }
    }
    GameEffects::ProposedCombat combat(pkAttacker, pkDefender, pkPlot, eCombat);
    const auto handle = combatProposals.ProposeCombat(combat);
    xDamagePenalty = FixedPoint(0);
    if (!pkAttacker->GetCombatModifiers().IsNoReductionForDamage()) {
        const int iPercentDamaged = (pkAttacker->GetDamage() + iDamageToAttacker) * 100 /
            Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
        xDamagePenalty = xDamagePenalty -
            Rules::Combat::Get().GetStrengthReductionForDamage(
                iPercentDamaged,
                pkAttacker->GetCombatModifiers().GetStrengthReductionForDamageModifier(), -1,
                nullptr);
    }
    if (bAbridgedResults) {
        xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
            pkCombatResults->GetLocation(), pkDefender, eCombat, handle, nullptr, true);
        xAttackerStrengthModifier += xDamagePenalty;
        xDefenseStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(pkDefender,
            pkPlot, pkAttacker, eCombat, handle, nullptr, MEMBER_DEFENDER);
    } else {
        xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(pkAttacker,
            pkCombatResults->GetLocation(), pkDefender, eCombat, handle, pkCombatResults, true);
        xAttackerStrengthModifier += xDamagePenalty;
        auto&& v_ = Rules::Combat::Get();
        xDefenseStrengthModifier = v_.GetDefenseStrengthModifier(pkDefender,
            pkPlot, pkAttacker, eCombat, handle, pkCombatResults, MEMBER_DEFENDER);
    }
    combatProposals.ForgetCombat(handle);

    iDamageToDefender = Rules::Combat::Get().CalculateUnitVsUnitDamage(
        xDefenderStrength, xDefenseStrengthModifier, xAttackerStrength,
        xAttackerStrengthModifier, bUseAverageDamage);
    int iTotalDamageToDefender = pkDefender->GetDamage() + iDamageToDefender;
    if (bDefenderCausesDamage) {
        const int iDamageFromDefender = Rules::Combat::Get().CalculateUnitVsUnitDamage(
            xAttackerStrength, xAttackerStrengthModifier, xDefenderStrength,
            xDefenseStrengthModifier, bUseAverageDamage);
        iDamageToAttacker += iDamageFromDefender;
        pkCombatResults->SetDamageFrom(MEMBER_DEFENDER, iDamageFromDefender);
    }
    pkCombatResults->SetType(CombatTypes::COMBAT_AIR);
    pkCombatResults->SetDamageTo(MEMBER_DEFENDER, iDamageToDefender);
    pkCombatResults->SetFinalDamageTo(MEMBER_DEFENDER, iTotalDamageToDefender);
    pkCombatResults->SetDamageTo(MEMBER_ATTACKER, iDamageToAttacker);
    pkCombatResults->SetFinalDamageTo(MEMBER_ATTACKER, (pkAttacker->GetDamage() + iDamageToAttacker));
    pkCombatResults->SetCombatStrength(MEMBER_ATTACKER, xAttackerStrength.AsInt());
    pkCombatResults->SetCombatStrength(MEMBER_DEFENDER, xDefenderStrength.AsInt());
    pkCombatResults->SetStrengthModifier(MEMBER_ATTACKER, xAttackerStrengthModifier.Round());
    pkCombatResults->SetStrengthModifier(MEMBER_DEFENDER, xDefenseStrengthModifier.Round());
    pkCombatResults->SetMaxHitPoints(MEMBER_ATTACKER, pkAttacker->GetMaxDamage());
    pkCombatResults->SetMaxHitPoints(MEMBER_DEFENDER, pkDefender->GetMaxDamage());
    int iExperience = Rules::Combat::Get().CalculateExperienceEarned(false, pkAttacker, pkDefender,
        eCombat, CombatVersusTypes::COMBAT_UNIT_VS_UNIT, false, PlayerTypes::NO_PLAYER);
    pkCombatResults->SetExperience(MEMBER_DEFENDER, iExperience);
    iExperience = Rules::Combat::Get().CalculateExperienceEarned(true, pkAttacker, pkDefender,
        eCombat, CombatVersusTypes::COMBAT_UNIT_VS_UNIT,
        iTotalDamageToDefender >= Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS(),
        PlayerTypes::NO_PLAYER);
    pkCombatResults->SetExperience(MEMBER_ATTACKER, iExperience);
    pkCombatResults->SetAttackerAdvances(false);
    pkCombatResults->SetDefenderRetaliates(eCombat == CombatTypes::COMBAT_MELEE);
    return true;
}

// Linux XP2 RVA 0x28d20e0
bool Manager::GenerateAirUnitVsLocationCombatResults(Results* pkCombatResults,
        bool bUseAverageDamage, bool bAbridgedResults) {
    auto* pkAttacker = pkCombatResults->GetUnit(MEMBER_ATTACKER);
    auto* pkInterceptor = pkCombatResults->GetUnit(MEMBER_INTERCEPTOR);
    auto* pkAntiAir = pkCombatResults->GetUnit(MEMBER_ANTI_AIR);
    auto* pkPlot = Context::Globals::GetMap()->GetPlot(pkCombatResults->GetLocation());
    FixedPoint xAttackerStrength(pkAttacker->GetCombat(true));
    FixedPoint xAttackerStrengthModifier(0);
    FixedPoint xInterceptorStrength(0);
    FixedPoint xInterceptorStrengthModifier(0);
    auto* pInstance = Context::Globals::GetGame();
    auto* gameEffects = pInstance->GetGameEffects();
    auto& combatProposals = gameEffects->GetCombatProposals();
    int iDamageToAttacker = 0;
    int iDamageToInterceptor = 0;
    FixedPoint xDamagePenalty;
    FixedPoint xInterceptorDamagePenalty;

    if (pkInterceptor) {
        GameEffects::ProposedCombat combat(pkAttacker, pkInterceptor, pkPlot,
            CombatTypes::COMBAT_MELEE);
        const auto handle = combatProposals.ProposeCombat(combat);
        xInterceptorStrength = pkInterceptor->GetCombat(false);
        if (!bAbridgedResults) {
            xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(
                pkAttacker, pkCombatResults->GetLocation(), pkInterceptor, CombatTypes::COMBAT_MELEE,
                handle, pkCombatResults, true);
            xInterceptorStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(
                pkInterceptor, pkPlot, pkAttacker, CombatTypes::COMBAT_MELEE, handle,
                pkCombatResults, MEMBER_DEFENDER);
        } else {
            xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(
                pkAttacker, pkCombatResults->GetLocation(), pkInterceptor, CombatTypes::COMBAT_MELEE,
                handle, nullptr, true);
            xInterceptorStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(
                pkInterceptor, pkPlot, pkAttacker, CombatTypes::COMBAT_MELEE, handle, nullptr,
                MEMBER_DEFENDER);
        }
        int iDamageToAttackerFromInterceptor = Rules::Combat::Get().CalculateUnitVsUnitDamage(
            xAttackerStrength, xAttackerStrengthModifier, xInterceptorStrength,
            xInterceptorStrengthModifier, bUseAverageDamage);
        iDamageToAttacker += iDamageToAttackerFromInterceptor;
        iDamageToInterceptor = Rules::Combat::Get().CalculateUnitVsUnitDamage(
            xInterceptorStrength, xInterceptorStrengthModifier, xAttackerStrength,
            xAttackerStrengthModifier, bUseAverageDamage);
        pkCombatResults->SetDamageTo(MEMBER_INTERCEPTOR, iDamageToInterceptor);
        pkCombatResults->SetDamageFrom(MEMBER_INTERCEPTOR, iDamageToAttackerFromInterceptor);
        pkCombatResults->SetFinalDamageTo(MEMBER_INTERCEPTOR, pkInterceptor->GetDamage() + iDamageToInterceptor);
        pkCombatResults->SetCombatStrength(MEMBER_INTERCEPTOR, xInterceptorStrength.AsInt());
        pkCombatResults->SetStrengthModifier(MEMBER_INTERCEPTOR,
            xInterceptorStrengthModifier.Round());
        pkCombatResults->SetMaxHitPoints(MEMBER_INTERCEPTOR, pkInterceptor->GetMaxDamage());
        int iAttackerExperience = Rules::Combat::Get().CalculateExperienceEarned(true, pkAttacker, pkInterceptor,
            CombatTypes::COMBAT_MELEE, CombatVersusTypes::COMBAT_UNIT_VS_UNIT,
            pkCombatResults->GetFinalDamageTo(MEMBER_ATTACKER) >=
                Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS(), PlayerTypes::NO_PLAYER);
        pkCombatResults->SetExperience(MEMBER_ATTACKER, iAttackerExperience);
        int iInterceptorExperience = Rules::Combat::Get().CalculateExperienceEarned(false, pkAttacker, pkInterceptor,
            CombatTypes::COMBAT_MELEE, CombatVersusTypes::COMBAT_UNIT_VS_UNIT,
            pkCombatResults->GetFinalDamageTo(MEMBER_INTERCEPTOR) >=
                Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS(), PlayerTypes::NO_PLAYER);
        pkCombatResults->SetExperience(MEMBER_INTERCEPTOR, iInterceptorExperience);
        combatProposals.ForgetCombat(handle);
    }

    if (pkAntiAir) {
        GameEffects::ProposedCombat combat(pkAttacker, pkAntiAir, pkPlot,
            CombatTypes::COMBAT_RANGED);
        const auto handle = combatProposals.ProposeCombat(combat);
        FixedPoint xAntiAirStrength(pkAntiAir->GetAntiAirCombat());
        FixedPoint xAntiAirStrengthModifier;
        if (!bAbridgedResults) {
            xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(
                pkAttacker, pkCombatResults->GetLocation(), pkAntiAir, CombatTypes::COMBAT_RANGED,
                handle, pkCombatResults, true);
            xAntiAirStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(
                pkAntiAir, pkPlot, pkAttacker, CombatTypes::COMBAT_RANGED, handle,
                pkCombatResults, MEMBER_DEFENDER);
        } else {
            xAttackerStrengthModifier = Rules::Combat::Get().GetAttackStrengthModifier(
                pkAttacker, pkCombatResults->GetLocation(), pkAntiAir, CombatTypes::COMBAT_RANGED,
                handle, nullptr, true);
            xAntiAirStrengthModifier = Rules::Combat::Get().GetDefenseStrengthModifier(
                pkAntiAir, pkPlot, pkAttacker, CombatTypes::COMBAT_RANGED, handle, nullptr,
                MEMBER_DEFENDER);
        }
        int iDamageToAttackerFromAA = Rules::Combat::Get().CalculateUnitVsUnitDamage(
            xAttackerStrength, xAttackerStrengthModifier, xAntiAirStrength,
            xAntiAirStrengthModifier, bUseAverageDamage);
        iDamageToAttacker += iDamageToAttackerFromAA;
        if (!bAbridgedResults) {
            int iPercentDamaged = (pkAttacker->GetDamage() + iDamageToAttacker) * 100 /
                Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
            FixedPoint xAntiAirDamagePenalty = Rules::Combat::Get().GetStrengthReductionForDamage(
                iPercentDamaged,
                pkAttacker->GetCombatModifiers().GetStrengthReductionForDamageModifier(), -1,
                nullptr);
            auto szString = Localization::Lookup("LOC_COMBAT_PREVIEW_DAMAGE_FROM_ANTI_AIR");
            szString << (xAntiAirDamagePenalty - xInterceptorDamagePenalty).Round();
            pkCombatResults->AddPreviewText(MEMBER_ATTACKER, Member::ANTI_AIR, szString);
        }
        pkCombatResults->SetDamageFrom(MEMBER_ANTI_AIR, iDamageToAttackerFromAA);
        pkCombatResults->SetCombatStrength(MEMBER_ANTI_AIR, xAntiAirStrength.AsInt());
        pkCombatResults->SetStrengthModifier(MEMBER_ANTI_AIR, xAntiAirStrengthModifier.Round());
        if (pkAntiAir->GetCombat(false) > 0) {
            int iExperience = Rules::Combat::Get().CalculateExperienceEarned(false, pkAttacker, pkAntiAir,
                CombatTypes::COMBAT_RANGED, CombatVersusTypes::COMBAT_UNIT_VS_UNIT, false,
                PlayerTypes::NO_PLAYER);
            pkCombatResults->SetExperience(MEMBER_DEFENDER, iExperience);
        }
        combatProposals.ForgetCombat(handle);
    }

    pkCombatResults->SetDamageTo(MEMBER_ATTACKER, iDamageToAttacker);
    pkCombatResults->SetFinalDamageTo(MEMBER_ATTACKER,
        pkAttacker->GetDamage() + iDamageToAttacker);
    pkCombatResults->SetCombatStrength(MEMBER_ATTACKER, xAttackerStrength.AsInt());
    pkCombatResults->SetStrengthModifier(MEMBER_ATTACKER, xAttackerStrengthModifier.Round());
    pkCombatResults->SetMaxHitPoints(MEMBER_ATTACKER, pkAttacker->GetMaxDamage());
    if (pkCombatResults->GetWMDType() != WMDTypes::NO_WMD) {
        Rules::Combat::Get().CanDeployWMD(pkAttacker, iDamageToAttacker, pkCombatResults);
    } else {
        if (Rules::Combat::Get().CanAirPillage(pkAttacker, iDamageToAttacker, pkCombatResults->GetLocation()))
            pkCombatResults->SetLocationIsPillaged(true);
    }
    return true;
}

// Linux XP2 RVA 0x28d8050
void Manager::AwardJointWarExperience(PlayerTypes eCombatant, PlayerTypes eOpponent,
        PlotCoord kLocation, int iExperience) {
    const auto* map = Context::Globals::GetMap();
    int iJointExperienceRange = 0;
    auto aPlunderPartners = Context::Globals::GetPlayer(eCombatant).GetDiplomacy().GetJointWarExperiencePartners(
        eOpponent, iJointExperienceRange);
    Unit::Instance* pkClosestUnit = nullptr;
    int iClosestUnitDistance = iJointExperienceRange + 1;
    for (PlayerTypes ePartner : aPlunderPartners) {
        if (ePartner == eCombatant) continue;
        auto& kPartner = Context::Globals::EditPlayer(ePartner);
        for (auto iterator = kPartner.EditUnits().Begin();
             iterator != kPartner.EditUnits().End(); ++iterator) {
            if (!iterator->IsCombat()) continue;
            if (iterator->GetExperience().CanPromote()) continue;
            int iDistance = map->GetPlotDistance(iterator->GetLocation(), kLocation);
            if (iDistance >= iClosestUnitDistance) continue;
            iClosestUnitDistance = iDistance;
            pkClosestUnit = &*iterator;
        }
    }
    if (!pkClosestUnit) return;
    pkClosestUnit->EditExperience().ChangeExperience(iExperience);
    if (!Context::Globals::ObserverCanSeePlayer(eCombatant)) return;
    Localization::String szMessage;
    if (pkClosestUnit->GetExperience().CanPromote()) {
        {
            const Localization::String szLookup =
                Localization::Lookup("LOC_WORLD_UNIT_EXPERIENCE_INCREASE_LEVEL_FLOATER");
            szMessage = szLookup;
        }
        szMessage << iExperience;
    } else {
        {
            const Localization::String szLookup =
                Localization::Lookup("LOC_WORLD_UNIT_EXPERIENCE_INCREASE_FLOATER");
            szMessage = szLookup;
        }
        szMessage << iExperience;
    }
    Reporting::Event::Send(Reporting::Event::Type(0x45b517d6u,
        static_cast<uint>(iExperience)), pkClosestUnit->GetComponentID(),
        pkClosestUnit->GetLocation(), szMessage);
}

// Linux XP2 RVA 0x28d5eb0
void Manager::ApplyWarWeariness(const Results& kResults) {
    Unit::Instance* pkAttacker = nullptr;
    Unit::Instance* pkDefender = nullptr;
    PlayerTypes eAttackingPlayer = PlayerTypes::NO_PLAYER;
    PlayerTypes eDefendingPlayer = PlayerTypes::NO_PLAYER;
    PlotCoord kCombatLocation = kResults.GetLocation();

    switch (kResults.GetType()) {
    case CombatTypes::COMBAT_MELEE:
        switch (kResults.GetVersusType()) {
        case CombatVersusTypes::COMBAT_UNIT_VS_UNIT:
            pkAttacker = kResults.GetUnit(MEMBER_ATTACKER);
            pkDefender = kResults.GetUnit(MEMBER_DEFENDER);
            eAttackingPlayer = pkAttacker->GetOwner();
            eDefendingPlayer = pkDefender->GetOwner();
            break;
        case CombatVersusTypes::COMBAT_DISTRICT_VS_UNIT:
            pkDefender = kResults.GetUnit(MEMBER_DEFENDER);
            eAttackingPlayer = kResults.GetDistrict(MEMBER_ATTACKER)->GetOwner();
            eDefendingPlayer = pkDefender->GetOwner();
            break;
        case CombatVersusTypes::COMBAT_UNIT_VS_DISTRICT:
            pkAttacker = kResults.GetUnit(MEMBER_ATTACKER);
            eAttackingPlayer = pkAttacker->GetOwner();
            eDefendingPlayer = kResults.GetCombatMember(MEMBER_DEFENDER)->GetPlayer();
            break;
        default: return;
        }
        break;
    case CombatTypes::COMBAT_AIR:
    case CombatTypes::COMBAT_RANGED:
    case CombatTypes::COMBAT_BOMBARD:
    case CombatTypes::COMBAT_ICBM:
        switch (kResults.GetVersusType()) {
        case CombatVersusTypes::COMBAT_UNIT_VS_UNIT:
            pkAttacker = kResults.GetUnit(MEMBER_ATTACKER);
            pkDefender = kResults.GetUnit(MEMBER_DEFENDER);
            eAttackingPlayer = pkAttacker->GetOwner();
            eDefendingPlayer = pkDefender->GetOwner();
            break;
        case CombatVersusTypes::COMBAT_DISTRICT_VS_UNIT:
            pkDefender = kResults.GetUnit(MEMBER_DEFENDER);
            eAttackingPlayer = kResults.GetDistrict(MEMBER_ATTACKER)->GetOwner();
            eDefendingPlayer = pkDefender->GetOwner();
            break;
        case CombatVersusTypes::COMBAT_UNIT_VS_DISTRICT:
            pkAttacker = kResults.GetUnit(MEMBER_ATTACKER);
            eAttackingPlayer = pkAttacker->GetOwner();
            eDefendingPlayer = kResults.GetDistrict(MEMBER_DEFENDER)->GetOwner();
            break;
        case CombatVersusTypes::COMBAT_UNIT_VS_LOCATION:
            pkAttacker = kResults.GetUnit(MEMBER_ATTACKER);
            eAttackingPlayer = pkAttacker->GetOwner();
            eDefendingPlayer = Context::Globals::GetMap()->GetPlot(kCombatLocation)->GetOwner();
            break;
        case CombatVersusTypes::COMBAT_DISTRICT_VS_LOCATION:
            eAttackingPlayer = kResults.GetDistrict(MEMBER_ATTACKER)->GetOwner();
            eDefendingPlayer = Context::Globals::GetMap()->GetPlot(kCombatLocation)->GetOwner();
            break;
        default: return;
        }
        break;
    default: return;
    }
    if (eAttackingPlayer == PlayerTypes::NO_PLAYER ||
        !Context::Globals::GetPlayer(eAttackingPlayer).IsMajor() ||
        eDefendingPlayer == PlayerTypes::NO_PLAYER ||
        !Context::Globals::GetPlayer(eDefendingPlayer).IsMajor())
        return;

    {
        bool bDomestic;
        int iAttackerWeariness;
        if (pkAttacker && IsInAlliedLand(kCombatLocation, pkAttacker)) {
            iAttackerWeariness = Context::Globals::GetParameters()->
                WAR_WEARINESS_PER_COMBAT_IN_ALLIED_LANDS();
            bDomestic = true;
        } else {
            iAttackerWeariness = Context::Globals::GetParameters()->
                WAR_WEARINESS_PER_COMBAT_IN_FOREIGN_LANDS();
            bDomestic = false;
        }
        if (pkAttacker && pkAttacker->IsDead())
            iAttackerWeariness += Context::Globals::GetParameters()->WAR_WEARINESS_PER_UNIT_KILLED();
        if (kResults.GetWMDType() != WMDTypes::NO_WMD)
            iAttackerWeariness += Context::Globals::GetParameters()->WAR_WEARINESS_PER_WMD_LAUNCHED();

        auto& kDiplomacy = Context::Globals::EditPlayer(eAttackingPlayer).EditDiplomacy();
        const auto warType = Game::DiplomaticRelations::Get().GetWarType(eAttackingPlayer,
            eDefendingPlayer);
        int iMultiplierFromWar = kDiplomacy.ComputeDOWWarmongerPoints(eDefendingPlayer, warType);
        auto eEra = Game::Eras::Get().GetCurrentEra();
        const Definition::EraReference kEraRef = Definitions::GetEraDefinitions().At(
            static_cast<uint>(eEra));
        int iEraWarmongerPoints = kEraRef->GetWarmongerPoints();
        iMultiplierFromWar *= iEraWarmongerPoints;
        iMultiplierFromWar /= 100;
        iMultiplierFromWar += Context::Globals::GetParameters()->WAR_WEARINESS_WARMONGER_BASE();
        iAttackerWeariness *= iMultiplierFromWar;
        int iModifiers = kDiplomacy.GetOverallWarWearinessMultiplier() +
            Context::Globals::GetPlayer(eDefendingPlayer).GetDiplomacy().GetEnemyWarWearinessMultiplier();
        if (bDomestic) iModifiers += kDiplomacy.GetDomesticWarWearinessMultiplier();
        if (iModifiers > -100) {
            iAttackerWeariness = iAttackerWeariness * (100 + iModifiers) / 100;
            if (iAttackerWeariness > 0)
                kDiplomacy.ChangeWarWearinessFrom(eDefendingPlayer, iAttackerWeariness, "Attacking");
        }
    }

    {
        bool bDomestic;
        int iDefenderWeariness;
        if (pkDefender && IsInAlliedLand(kCombatLocation, pkDefender)) {
            iDefenderWeariness = Context::Globals::GetParameters()->
                WAR_WEARINESS_PER_COMBAT_IN_ALLIED_LANDS();
            bDomestic = true;
        } else {
            iDefenderWeariness = Context::Globals::GetParameters()->
                WAR_WEARINESS_PER_COMBAT_IN_FOREIGN_LANDS();
            bDomestic = false;
        }
        if (pkDefender && pkDefender->IsDead())
            iDefenderWeariness += Context::Globals::GetParameters()->WAR_WEARINESS_PER_UNIT_KILLED();

        auto& kDefenderDiplomacy = Context::Globals::EditPlayer(eDefendingPlayer).EditDiplomacy();
        const auto& kAttackerDiplomacy = Context::Globals::GetPlayer(eAttackingPlayer).GetDiplomacy();
        const auto defenderWarType = Game::DiplomaticRelations::Get().GetWarType(eDefendingPlayer,
            eAttackingPlayer);
        const int iDefenderWarMultiplier = kDefenderDiplomacy.ComputeDOWWarmongerPoints(
            eAttackingPlayer, defenderWarType);
        iDefenderWeariness *= Context::Globals::GetParameters()->WAR_WEARINESS_WARMONGER_BASE() -
            iDefenderWarMultiplier;
        int iDefenderMultiplier = kDefenderDiplomacy.GetOverallWarWearinessMultiplier() +
            kAttackerDiplomacy.GetEnemyWarWearinessMultiplier();
        if (bDomestic)
            iDefenderMultiplier += kDefenderDiplomacy.GetDomesticWarWearinessMultiplier();
        if (iDefenderMultiplier > -100) {
            iDefenderWeariness = iDefenderWeariness * (100 + iDefenderMultiplier) / 100;
            if (iDefenderWeariness > 0)
                kDefenderDiplomacy.ChangeWarWearinessFrom(eAttackingPlayer, iDefenderWeariness,
                    "Getting Attacked");
        }
    }
}

// Linux XP2 RVA 0x28cd150
void Manager::AddSupportMembers(Results* pkCombatResults, uint uiOptions) {
    if (!pkCombatResults) return;
    auto type = pkCombatResults->GetType();
    if (type == CombatTypes::NO_COMBAT) type = GetCombatTypeFromMembers(*pkCombatResults);
    pkCombatResults->ClearSupportMembers();
    if (type != CombatTypes::COMBAT_AIR && type != CombatTypes::COMBAT_ICBM) return;
    auto* attacker = pkCombatResults->GetUnit(MEMBER_ATTACKER);
    auto* district = pkCombatResults->GetDistrict(MEMBER_DEFENDER);
    if (pkCombatResults->GetUnit(MEMBER_DEFENDER) && !district) {
        if (!attacker) return;
        PlotCoord location = pkCombatResults->GetLocation();
        if (!location.IsValid()) location = pkCombatResults->GetLocation(MEMBER_DEFENDER);
        if (!location.IsValid()) return;
        if (auto* interceptor = GetBestInterceptor(location, pkCombatResults->GetUnit(MEMBER_DEFENDER), PlayerTypes::NO_PLAYER,
                                                   attacker->GetOwner(), attacker, uiOptions))
            pkCombatResults->SetUnit(MEMBER_INTERCEPTOR, interceptor);
        if (auto* antiAir = GetBestAntiAir(location, pkCombatResults->GetUnit(MEMBER_DEFENDER), PlayerTypes::NO_PLAYER,
                                           attacker->GetOwner(), attacker, uiOptions))
            pkCombatResults->SetUnit(MEMBER_ANTI_AIR, antiAir);
    } else {
        if (!attacker) return;
        PlotCoord location = pkCombatResults->GetLocation();
        if (!location.IsValid()) location = pkCombatResults->GetLocation(MEMBER_DEFENDER);
        if (!location.IsValid()) return;
        if (type != CombatTypes::COMBAT_ICBM) {
            if (auto* interceptor = GetBestInterceptor(location, nullptr, PlayerTypes::NO_PLAYER,
                                                       attacker->GetOwner(), attacker, uiOptions)) {
                Unit::Operations::Manager::Edit().SetAutomateType(interceptor, UnitAutomateTypes::NO_AUTOMATE);
                pkCombatResults->SetUnit(MEMBER_INTERCEPTOR, interceptor);
            }
        }
        if (auto* antiAir = GetBestAntiAir(location, nullptr, PlayerTypes::NO_PLAYER,
                                           attacker->GetOwner(), attacker, uiOptions))
            pkCombatResults->SetUnit(MEMBER_ANTI_AIR, antiAir);
    }
}

// Linux XP2 RVA 0x28ce400
bool Manager::WMDStrikeInto(Unit::Instance* pkAttacker, const PlotCoord& kLocation, WMDTypes eWMD) {
    bool bResult = false;
    bool bDoCombat = false;
    Results kCombatResults;
    kCombatResults.SetLocation(kLocation);
    kCombatResults.SetUnit(MEMBER_ATTACKER, pkAttacker);
    kCombatResults.SetWMDType(eWMD);
    if (pkAttacker->GetDomain() == DomainTypes::DOMAIN_AIR)
        kCombatResults.SetType(CombatTypes::COMBAT_AIR);
    else
        kCombatResults.SetType(CombatTypes::COMBAT_ICBM);
    AddSupportMembers(&kCombatResults, NO_OPTIONS);

    auto* pkInterceptor = kCombatResults.GetUnit(MEMBER_INTERCEPTOR);
    if (pkInterceptor)
        Unit::Operations::Manager::Edit().SetAutomateType(pkInterceptor, UnitAutomateTypes::NO_AUTOMATE);

    if (GenerateCombatResults(&kCombatResults, false, true))
        bDoCombat = true;
    if (bDoCombat) {
        ResolveCombat(kCombatResults);
        bResult = true;
    }
    return bResult;
}

// Linux XP2 RVA 0x28ce4f0
bool Manager::WMDStrikeInto(District::Instance* pkDistrict, const PlotCoord& kSourceLocation,
        const PlotCoord& kTargetLocation, WMDTypes eWMD) {
    Results results;
    results.SetLocation(kTargetLocation);
    results.SetAltSourceLocation(kSourceLocation);
    results.SetDistrict(MEMBER_ATTACKER, pkDistrict);
    results.SetWMDType(eWMD);
    results.SetType(CombatTypes::COMBAT_ICBM);
    if (auto* antiAir = GetBestAntiAir(kTargetLocation, nullptr, PlayerTypes::NO_PLAYER,
                                       pkDistrict->GetOwner(), pkDistrict, NO_OPTIONS))
        results.SetUnit(MEMBER_ANTI_AIR, antiAir);
    if (GenerateCombatResults(&results, false, true)) {
        ResolveCombat(results);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x28ccc20
bool Manager::TestPriorityTargetAttackInto(const Unit::Instance* pkAttacker, const PlotCoord& kLocation) {
    if (pkAttacker->GetAttacksRemaining() <= 0) return false;
    auto* district = GetEnemyDistrict(kLocation, pkAttacker->GetOwner());
    if (district && district->IsDefensible()) return false;
    auto* defender = GetBestDefender(kLocation, PlayerTypes::NO_PLAYER, pkAttacker->GetOwner(), pkAttacker, ((!Rules::Combat::Get().CanAttackDomain(pkAttacker, DomainTypes::DOMAIN_AIR, 0) << 4) |
                         MUST_BE_AT_WAR | CAN_BE_NON_COMBAT | BYPASS_COMBAT_UNIT));
    if (!defender || defender->IsCombat()) return false;
    return Rules::Combat::Get().CanAttackTarget(pkAttacker, defender, GetCombatType(pkAttacker, defender));
}

// Linux XP2 RVA 0x28cc330
bool Manager::TestAttackInto(const Unit::Instance* pkAttacker, const PlotCoord& kLocation) {
    if (pkAttacker->GetAttacksRemaining() <= 0 || !pkAttacker->CanAttack()) return false;
    if (Unit::Placement::IsValidLocation(pkAttacker->GetFormation(), kLocation, 1 /* VALIDATE_ALLOW_ATTACK */,
                                         nullptr, INT_MAX, {}) != 1 /* VALID_LOCATION */)
        return false;
    if (pkAttacker->GetReligion().GetReligiousStrength() > 0) {
        if (auto* religious = GetBestReligiousDefender(kLocation, PlayerTypes::NO_PLAYER, pkAttacker->GetOwner(),
                                                      pkAttacker, CAN_BE_NON_COMBAT))
            return Rules::Combat::Get().CanAttackTarget(pkAttacker, religious, CombatTypes::COMBAT_RELIGIOUS);
    }
    if (GetEnemyDistrict(kLocation, pkAttacker->GetOwner()) && GetEnemyDistrict(kLocation, pkAttacker->GetOwner())->IsDefensible())
        return Rules::Combat::Get().CanAttackTarget(pkAttacker, GetEnemyDistrict(kLocation, pkAttacker->GetOwner()), CombatTypes::COMBAT_MELEE);
    auto* defender = GetBestDefender(kLocation, PlayerTypes::NO_PLAYER, pkAttacker->GetOwner(), pkAttacker, ((!Rules::Combat::Get().CanAttackDomain(pkAttacker, DomainTypes::DOMAIN_AIR, 0) << 4) |
                         MUST_BE_AT_WAR | CAN_BE_NON_COMBAT));
    if (defender) return Rules::Combat::Get().CanAttackTarget(pkAttacker, defender, CombatTypes::COMBAT_MELEE);
    return false;
}

// Linux XP2 RVA 0x28ccde0
bool Manager::TestRangedAttackInto(const Unit::Instance* pkAttacker, const PlotCoord& kLocation) {
    if (pkAttacker->GetAttacksRemaining() <= 0) return false;
    auto type = CombatTypes::NO_COMBAT;
    if (pkAttacker->GetRangedCombat() > pkAttacker->GetBombardCombat()) type = CombatTypes::COMBAT_RANGED;
    else if (pkAttacker->GetBombardCombat() > pkAttacker->GetRangedCombat()) type = CombatTypes::COMBAT_BOMBARD;
    auto* district = GetEnemyDistrict(kLocation, pkAttacker->GetOwner());
    if (district && district->IsDefensible()) {
        if (type == CombatTypes::NO_COMBAT) type = GetCombatType(pkAttacker, district);
        return Rules::Combat::Get().CanAttackTarget(pkAttacker, district, type);
    }
    const uint options = (!Rules::Combat::Get().CanAttackDomain(pkAttacker, DomainTypes::DOMAIN_AIR, 0) << 4) |
                         MUST_BE_AT_WAR;
    auto* defender = GetBestDefender(kLocation, PlayerTypes::NO_PLAYER, pkAttacker->GetOwner(), pkAttacker, options);
    if (!defender) return false;
    if (type == CombatTypes::NO_COMBAT) type = GetCombatType(pkAttacker, defender);
    return Rules::Combat::Get().CanAttackTarget(pkAttacker, defender, type);
}

// Linux XP2 RVA 0x28ce260
bool Manager::TestAirAttackInto(const Unit::Instance* pkAttacker, const PlotCoord& kLocation) {
    if (pkAttacker->GetAttacksRemaining() <= 0) return false;
    const auto& diplomacy = Context::Globals::GetPlayer(pkAttacker->GetOwner()).GetDiplomacy();
    auto* district = GetEnemyDefensibleDistrict(kLocation, pkAttacker->GetOwner());
    if (district && district->IsComplete() && !diplomacy.AreTeamsFriendly(district->GetOwner()) &&
        Rules::Combat::Get().CanAttackTarget(pkAttacker, district, GetCombatType(pkAttacker, district)))
        return true;
    auto* defender = GetBestDefender(kLocation, PlayerTypes::NO_PLAYER, pkAttacker->GetOwner(),
                                     pkAttacker, CAN_BE_NON_COMBAT);
    if (!defender) return Rules::Combat::Get().CanAirPillage(pkAttacker, 0, kLocation);
    if (diplomacy.AreTeamsFriendly(defender->GetOwner())) return false;
    return Rules::Combat::Get().CanAttackTarget(pkAttacker, defender, GetCombatType(pkAttacker, defender));
}

// Linux XP2 RVA 0x28ccaf0
bool Manager::PriorityTargetAttackInto(Unit::Instance* pkAttacker, const PlotCoord& kLocation) {
    Results results;
    const auto type = pkAttacker->GetBombardCombat() > pkAttacker->GetRangedCombat()
        ? CombatTypes::COMBAT_BOMBARD : CombatTypes::COMBAT_RANGED;
    const uint options = (!Rules::Combat::Get().CanAttackDomain(pkAttacker, DomainTypes::DOMAIN_AIR, 0) << 4) |
                         MUST_BE_AT_WAR | CAN_BE_NON_COMBAT | BYPASS_COMBAT_UNIT;
    auto* defender = GetBestDefender(kLocation, PlayerTypes::NO_PLAYER, pkAttacker->GetOwner(), pkAttacker, options);
    if (!defender || !GenerateCombatResults(type, pkAttacker, defender, &results, NO_OPTIONS)) return false;
    Unit::Operations::Manager::Edit().SetAutomateType(defender, UnitAutomateTypes::NO_AUTOMATE);
    pkAttacker->SetFortifyTurns(0);
    Unit::Operations::Manager::Edit().SetAutomateType(pkAttacker, UnitAutomateTypes::NO_AUTOMATE);
    Unit::Placement::CompleteMovement(pkAttacker);
    ResolveCombat(results);
    return true;
}

// Linux XP2 RVA 0x28cc5a0
bool Manager::RangedAttackInto(Unit::Instance* pkAttacker, const PlotCoord& kLocation) {
    Results results;
    const auto type = pkAttacker->GetBombardCombat() > pkAttacker->GetRangedCombat()
        ? CombatTypes::COMBAT_BOMBARD : CombatTypes::COMBAT_RANGED;
    if (auto* district = GetEnemyDefensibleDistrict(kLocation, pkAttacker->GetOwner())) {
        if (!GenerateCombatResults(type, pkAttacker, district, &results, NO_OPTIONS)) return false;
    } else {
        const uint options = (!Rules::Combat::Get().CanAttackDomain(pkAttacker, DomainTypes::DOMAIN_AIR, 0) << 4) |
                         MUST_BE_AT_WAR;
        auto* defender = GetBestDefender(kLocation, PlayerTypes::NO_PLAYER, pkAttacker->GetOwner(), pkAttacker,
        options);
        if (!defender || !GenerateCombatResults(type, pkAttacker, defender, &results, NO_OPTIONS)) return false;
        Unit::Operations::Manager::Edit().SetAutomateType(defender, UnitAutomateTypes::NO_AUTOMATE);
    }
    pkAttacker->SetFortifyTurns(0);
    pkAttacker->SetForfeitHiddenVisibility();
    Unit::Operations::Manager::Edit().SetAutomateType(pkAttacker, UnitAutomateTypes::NO_AUTOMATE);
    Unit::Placement::CompleteMovement(pkAttacker);
    ResolveCombat(results);
    return true;
}

// Linux XP2 RVA 0x28cdcb0
bool Manager::AirAttackInto(Unit::Instance* pkAttacker, const PlotCoord& kLocation) {
    bool pillage = false;
    Results results;
    auto* combatResults = &results;
    combatResults->SetLocation(kLocation);
    combatResults->SetUnit(MEMBER_ATTACKER, pkAttacker);
    combatResults->SetType(CombatTypes::COMBAT_AIR);
    auto* district = GetEnemyDistrict(kLocation, pkAttacker->GetOwner());
    if (district && district->IsDefensible()) {
        combatResults->SetDistrict(MEMBER_DEFENDER, district);
        AddSupportMembers(combatResults, NO_OPTIONS);
        if (auto* interceptor = combatResults->GetUnit(MEMBER_INTERCEPTOR))
            Unit::Operations::Manager::Edit().SetAutomateType(interceptor, UnitAutomateTypes::NO_AUTOMATE);
    } else {
        const bool isBomber = pkAttacker->GetBombardCombat() > pkAttacker->GetRangedCombat();
        const uint options = (!Rules::Combat::Get().CanAttackDomain(pkAttacker, DomainTypes::DOMAIN_AIR, 0) << 4) |
                             MUST_BE_AT_WAR | CAN_BE_NON_COMBAT;
        auto* defender = GetBestDefender(kLocation, PlayerTypes::NO_PLAYER, pkAttacker->GetOwner(),
                                             pkAttacker, options);
        if (defender) {
            Unit::Operations::Manager::Edit().SetAutomateType(defender, UnitAutomateTypes::NO_AUTOMATE);
            combatResults->SetUnit(MEMBER_DEFENDER, defender);
        } else if (isBomber) {
            if (district) {
                pillage = true;
            } else {
                const auto* plot = Context::Globals::GetMap()->GetPlot(kLocation);
                pillage = plot->GetImprovementType() != ImprovementTypes::NO_IMPROVEMENT && !plot->IsImprovementPillaged();
            }
        }
        AddSupportMembers(combatResults, NO_OPTIONS);
        if (auto* interceptor = combatResults->GetUnit(MEMBER_INTERCEPTOR))
            Unit::Operations::Manager::Edit().SetAutomateType(interceptor, UnitAutomateTypes::NO_AUTOMATE);
    }
    if (!GenerateCombatResults(combatResults, false, true) && !pillage) return false;
    ResolveCombat(*combatResults);
    return true;
}

// Linux XP2 RVA 0x28cedd0
bool Manager::IsEnemy(PlayerTypes ePlayer1, PlayerTypes ePlayer2) {
    return Context::Globals::GetPlayer(ePlayer1).IsAtWarWith(ePlayer2);
}

// Linux XP2 RVA 0x28cf040
bool Manager::IsEnemyCity(const PlotCoord& kLocation, PlayerTypes ePlayer) {
    const auto city = Context::Globals::GetMap()->GetCities().GetCity(kLocation);
    if (city.IsValid()) return IsEnemy(city.GetOwner(), ePlayer);
    return false;
}

// Linux XP2 RVA 0x28cc4c0
District::Instance* Manager::GetEnemyDistrict(const PlotCoord& kLocation, PlayerTypes ePlayer) {
    if (!kLocation.IsValid()) return nullptr;
    const auto id = Context::Globals::GetMap()->GetCities().GetCityAttributes(kLocation).GetDistrict();
    if (!id.IsValid() || !IsEnemy(id.GetOwner(), ePlayer)) return nullptr;
    return City::CManager::EditDistrict(id);
}

// Linux XP2 RVA 0x28cf0e0
District::Instance* Manager::GetDefensibleDistrict(const PlotCoord& kLocation) {
    if (!kLocation.IsValid()) return nullptr;
    const auto id = Context::Globals::GetMap()->GetCities().GetCityAttributes(kLocation).GetDistrict();
    if (!id.IsValid()) return nullptr;
    auto* district = City::CManager::EditDistrict(id);
    if (district) {
        if (district->IsDefensible()) return district;
    }
    return nullptr;
}

// Linux XP2 RVA 0x28df930
void Manager::KillCaptureGarrisonUnits(District::Instance* pkDistrict, PlayerTypes eCapturingPlayer,
        Unit::Instance* pkCapturingUnit, bool bIsCityCapture) {
    KillCaptureGarrisonUnits(pkDistrict, eCapturingPlayer, pkCapturingUnit, 0, bIsCityCapture);
    KillCaptureGarrisonUnits(pkDistrict, eCapturingPlayer, pkCapturingUnit, 3, bIsCityCapture);
    KillCaptureGarrisonUnits(pkDistrict, eCapturingPlayer, pkCapturingUnit, 1, bIsCityCapture);
}

// Linux XP2 RVA 0x28dfc30
void Manager::KillCaptureGarrisonUnits(District::Instance* pkDistrict, PlayerTypes eCapturingPlayer,
        Unit::Instance* pkCapturingUnit, uint uiLayerID, bool bIsCityCapture) {
    const PlayerTypes eDistrictOwner = pkDistrict->GetOwner();
    Player::CityID kOfflimitsCity;
    if (bIsCityCapture) {
        kOfflimitsCity.SetOwner(pkDistrict->GetOwner());
        kOfflimitsCity.SetID(pkDistrict->GetCityID());
    }

    const Map::ComponentIDFixedVector plotUnits(Map::GetInstance().GetUnits().GetUnits(
        pkDistrict->GetLocation(), uiLayerID));
    for (int i = static_cast<int>(plotUnits.size() - 1); i >= 0; --i) {
        auto* unit = Context::Globals::GetPlayer(plotUnits[i].GetOwner()).GetUnits().Find(plotUnits[i].GetID());
        if (!unit || unit->GetOwner() != eDistrictOwner) continue;
        if (TryCaptureUnit(unit, pkCapturingUnit, unit->GetLocation(), UnitTypes::NO_UNIT,
                false, kOfflimitsCity) == CaptureResultTypes::CAPTURE_RESULT_FAILED) {
            Unit::Manager::Edit().Kill(unit, true, PlayerTypes::NO_PLAYER);
            Localization::String szDeathReport;
            szDeathReport = Localization::Lookup("LOC_COMBAT_YOUR_UNIT_DIED_DEFENDING");
            szDeathReport << Unit::CManager::GetOwnerCivilizationAdjective(unit)
                          << Unit::CManager::GetTypeName(unit);
            szDeathReport << Unit::CManager::GetOwnerCivilizationAdjective(pkCapturingUnit)
                          << Unit::CManager::GetTypeName(pkCapturingUnit) << 0;
            SendUnitDeathNotification(unit, pkCapturingUnit, unit->GetLocation(), szDeathReport);

            if (unit->GetReligion().GetReligiousStrength() > 0) {
                auto& kPlayer = Context::Globals::GetPlayer(eCapturingPlayer);
                kPlayer.EditReligion().ApplyReligiousCombatImpact(
                    ReligionTypes::NO_RELIGION, unit->GetReligion().GetReligionType(),
                    pkDistrict->GetLocation(), eCapturingPlayer, true);
            }
        }
    }
}

// Linux XP2 RVA 0x28ca1d0
CaptureResultTypes Manager::TryCaptureUnit(Unit::Instance* pkUnit,
        Unit::Instance* pkCapturingUnit, PlotCoord kTargetLocation,
        UnitTypes eCaptureUnitType, bool bCombatCapture, Player::CityID kOfflimitsCity) {
    if (!pkUnit || !pkCapturingUnit || !kTargetLocation.IsValid())
        return CaptureResultTypes::CAPTURE_RESULT_FAILED;

    if (pkUnit->GetDefinition()->IsSpy())
        return CaptureResultTypes::CAPTURE_RESULT_FAILED;

    if (pkUnit->GetDefinition()->IsCanRetreatWhenCaptured()) {
        const PlotCoord kBestRetreatLocation = Rules::Movement::Get().GetBestRetreatLocation(
            pkUnit, kOfflimitsCity);
        if (!kBestRetreatLocation.IsValid()) return CaptureResultTypes::CAPTURE_RESULT_FAILED;
        const auto eResult = Unit::Placement::Set(pkUnit, kBestRetreatLocation, 0, 0);
        if (eResult != 1)
            return CaptureResultTypes::CAPTURE_RESULT_FAILED;
        pkUnit->FinishMoves();
        Unit::Operations::Manager::Edit().Clear(pkUnit);
        auto* pkGame = Context::Globals::GetGame();
        if (pkGame) {
            auto& kSignals = pkGame->GetSignals();
            kSignals.OnUnitRetreated.Dispatch(pkUnit);
        }
        return CaptureResultTypes::CAPTURE_RESULT_RETREATED;
    }

    if (pkCapturingUnit->GetFormationUnitCount() > 1) {
        if (!pkCapturingUnit->GetFormation()->CanAddUnit(pkUnit))
            return CaptureResultTypes::CAPTURE_RESULT_FAILED;
    }

    const Player::ComponentID originalUnitId(pkUnit->GetComponentID());
    UnitTypes eNewUnit = UnitTypes::NO_UNIT;
    const auto& captureTypes = Definitions::GetUnitDefinitions().At(
        static_cast<uint>(pkUnit->GetType()))->GetCaptureCollection();
    for (const auto& captureType : captureTypes) {
        const auto potentialCapture = static_cast<UnitTypes>(
            captureType->GetBecomeUnitReference()->GetCollectionIndex());
        eNewUnit = potentialCapture;
        break;
    }

    if (pkUnit->IsCombat() && pkUnit->GetDomain() == pkCapturingUnit->GetDomain()) {
        if (!pkCapturingUnit->GetCombatModifiers().CanCaptureCombatUnits() && !bCombatCapture)
            return CaptureResultTypes::CAPTURE_RESULT_FAILED;
        if (pkUnit->IsBarbarian()) return CaptureResultTypes::CAPTURE_RESULT_FAILED;
        const int iCaptureChance = Rules::Combat::Get().GetCaptureChance(pkUnit, pkCapturingUnit);
        const int iDiceRoll = Context::Globals::GetGame()->GetRandNum(100, "Unit Capture Chance");
        if (iDiceRoll > iCaptureChance) return CaptureResultTypes::CAPTURE_RESULT_FAILED;
        if (eCaptureUnitType == UnitTypes::NO_UNIT) eCaptureUnitType = pkUnit->GetType();
        eNewUnit = eCaptureUnitType;
        const int iCombat = Definitions::GetUnitDefinitions().At(
            static_cast<uint>(eNewUnit))->GetCombat();
        const int iDamage = iCombat > 0
            ? static_cast<int>(static_cast<float>(Context::Globals::GetParameters()->
                COMBAT_MAX_HIT_POINTS()) * 0.75f) : 0;
        pkUnit->SetDamage(iDamage);
    }
    if (eNewUnit == UnitTypes::NO_UNIT) return CaptureResultTypes::CAPTURE_RESULT_FAILED;

    const PlayerTypes originalOwner = pkUnit->GetOriginalOwner();
    (void)originalOwner;
    const PlayerTypes ePreCaptureOwner = pkUnit->GetOwner();
    const int iBuildCharges = pkUnit->GetBuildCharges();
    const int iDamage = pkUnit->GetDamage();
    const bool bEmbarked = pkUnit->IsEmbarked();
    Game::Instance::Edit().EditGlobalAi().GetMayhemTracker().LogCapture(pkCapturingUnit, pkUnit);
    Unit::Manager::Edit().Kill(pkUnit, true, PlayerTypes::NO_PLAYER);
    const PlayerTypes capturingPlayer = pkCapturingUnit->GetOwner();
    auto& player = Context::Globals::GetPlayer(capturingPlayer);
    auto* capturedUnit = Unit::Manager::Edit().InitUnit(&player, eNewUnit, PlotCoord());
    if (capturedUnit) {
        capturedUnit->SetOriginalOwner(ePreCaptureOwner);
        if (pkCapturingUnit->IsBarbarian())
            capturedUnit->SetBarbarianTribeIndex(pkCapturingUnit->GetBarbarianTribeIndex());
        if (Unit::Placement::IsValidLocation(capturedUnit, kTargetLocation, 0, nullptr,
                INT_MAX, {})) {
            Unit::Placement::Set(capturedUnit, kTargetLocation, 1, 0);
            if (iBuildCharges > 0)
                capturedUnit->ChangeBuildCharges(iBuildCharges - capturedUnit->GetBuildCharges());
            capturedUnit->SetDamage(iDamage);
            capturedUnit->SetEmbarked(bEmbarked);
            capturedUnit->EditReligion() = pkUnit->GetReligion();
            capturedUnit->FinishMoves();
            capturedUnit->SetProcessedTurn(true);

            AI::GameModifierAnalysis treeTrigger;
            treeTrigger.UnitList.push_back(capturedUnit->GetID());
            if (pkCapturingUnit->GetAiController() == UINT32_MAX || pkCapturingUnit->IsBarbarian())
                treeTrigger.UnitList.push_back(pkCapturingUnit->GetID());
            Context::Globals::GetGame()->GetSignals().OnUnitInitialized.Dispatch(capturedUnit, nullptr);
            player.GetSignals().OnAiUnitEvent.Dispatch(AI::AI_EVENT_UNIT_CAPTURED, &treeTrigger);
            Reporting::Event::Send(0x664a37b6u, originalUnitId,
                static_cast<int>(ePreCaptureOwner), static_cast<int>(capturingPlayer));

            Localization::String szMessage;
            Localization::String szSummary;
            szMessage = Localization::Lookup("LOC_NOTIFICATION_UNIT_CAPTURED_MESSAGE");
            szSummary = Localization::Lookup("LOC_NOTIFICATION_UNIT_CAPTURED_SUMMARY");
            szSummary << Unit::CManager::GetTypeName(capturedUnit)
                << Unit::CManager::GetTypeName(pkCapturingUnit)
                << Context::Globals::GetPlayer(capturingPlayer).GetCivilizationDescription();
            Reporting::Notification::Send(ePreCaptureOwner,
                0x3c00afddu, kTargetLocation, szMessage, szSummary);
        } else {
            Unit::Manager::Edit().Kill(capturedUnit, true, PlayerTypes::NO_PLAYER);
        }
    }
    return CaptureResultTypes::CAPTURE_RESULT_CAPTURED;
}

// Linux XP2 RVA 0x28dff70
bool Manager::IsInAlliedLand(PlotCoord kLocation, const Unit::Instance* pkUnit) {
    if (pkUnit) {
        const auto owner = Context::Globals::GetMap()->GetPlot(kLocation)->GetOwner();
        if (owner == pkUnit->GetOwner()) return true;
        if (owner != PlayerTypes::NO_PLAYER &&
            Context::Globals::GetPlayer(pkUnit->GetOwner()).GetDiplomacy().HasAllied(owner))
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x28df180
PlunderTypes Manager::GetPlunderType(const Unit::Instance* pkUnit, const PlotCoord& kLocation) {
    const auto* plot = Context::Globals::GetMap()->GetPlot(kLocation);
    const auto district = plot->GetCityAttributes().GetDistrictType();
    const auto improvement = plot->GetImprovementType();
    if (district != DistrictTypes::NO_DISTRICT) {
        if (const auto* def = Definitions::GetDistrictDefinitions().At(static_cast<uint>(district)))
            return Definition::Utility::NameToPlunderType(def->GetPlunderTypeHash());
    } else if (const auto* def = Definitions::GetImprovementDefinitions().At(static_cast<uint>(improvement))) {
        return Definition::Utility::NameToPlunderType(def->GetPlunderTypeHash());
    }
    return PlunderTypes::NO_PLUNDER;
}

// Linux XP2 RVA 0x28df980
void Manager::RemoveDefensiveBuildings(District::Instance* pkDistrict) {
    const auto* district = Definitions::GetDistrictDefinitions().At(static_cast<uint>(pkDistrict->GetType()));
    if (!district->IsCaptureRemovesCityDefenses()) return;
    auto* city = pkDistrict->EditCity();
    const auto& buildings = Definitions::GetBuildingDefinitions();
    for (auto it = buildings.begin(); it != buildings.end(); ++it) {
        const auto building = static_cast<BuildingTypes>((*it)->GetCollectionIndex());
        if (!city->GetBuildings().HasBuilding(building)) continue;
        const auto outerDefense = (*it)->GetOuterDefenseHitPoints();
        if (!outerDefense.IsValid()) continue;
        auto outerDefenseValue = (*it)->GetOuterDefenseHitPoints();
        if (outerDefenseValue.Get() <= 0) continue;
        city->EditBuildings().RemoveBuilding(building);
    }
}

// Linux XP2 RVA 0x28dfaa0
void Manager::DestroyBuildingsOnCapture(District::Instance* pkDistrict) {
    const auto* district = Definitions::GetDistrictDefinitions().At(static_cast<uint>(pkDistrict->GetType()));
    const auto& buildingDefinitions = Definitions::GetBuildingDefinitions();
    if (!district->IsCaptureRemovesBuildings()) return;
    auto* city = pkDistrict->EditCity();
    ::Types::Vector<BuildingTypes, ::Types::LinearAlloc::Default<1, 0>> buildingsAtLocation;
    city->GetBuildings().GetBuildingsAtLocation(pkDistrict->GetPlot()->GetIndex(), buildingsAtLocation);
    auto end = buildingsAtLocation.end();
    auto it = buildingsAtLocation.begin();
    for (; it != end; ++it) {
        const auto building = *it;
        if (buildingDefinitions.At(static_cast<uint>(building))->IsCapital()) {
            city->EditBuildings().RemoveBuilding(building);
            continue;
        }
        if (buildingDefinitions.At(static_cast<uint>(building))->IsIsWonder()) continue;
        const auto* buildingXP2 = Definitions::GetBuilding_XP2Definitions().Find(
            buildingDefinitions.At(static_cast<uint>(building))->GetBuildingTypeHash());
        if (buildingXP2 && !buildingXP2->IsPillage()) continue;
        city->EditBuildings().SetPillaged(building, true, false, PlayerTypes::NO_PLAYER);
    }
}

// Linux XP2 RVA 0x28df520
void Manager::ExecutePostPillageEffects(Unit::Instance* pkPillagingUnit,
        const PlotCoord& kPillageLocation) {
    if (!pkPillagingUnit || !kPillageLocation.IsValid() ||
        pkPillagingUnit->GetOwner() == PlayerTypes::NO_PLAYER)
        return;

    const Player::Instance& kPlayer = Context::Globals::GetPlayer(pkPillagingUnit->GetOwner());
    const Player::CulturalIdentity& kIdentity = kPlayer.GetCulturalIdentity();
    (void)kIdentity;
    const Map::Plot::Instance* pkPlot =
        Context::Globals::GetMap()->GetPlot(kPillageLocation);
    City::Instance* pkCity = City::CManager::EditCity(
        pkPlot->GetCityAttributes().GetOwningCity());
    if (!pkCity) return;

    int iLoyaltyChange = 0;
    if (pkCity->GetOwner() == pkPillagingUnit->GetOwner()) {
        iLoyaltyChange = kPlayer.GetCulturalIdentity().GetPostPillageLocalLoyalty();
    } else if (kPlayer.GetDiplomacy().IsAtWarWith(pkCity->GetOwner())) {
        iLoyaltyChange = kPlayer.GetCulturalIdentity().GetPostPillageForeignLoyalty();
    }

    if (iLoyaltyChange != 0) {
        pkCity->EditCulturalIdentity().ChangeLoyalty(FixedPointT<8u>(iLoyaltyChange));
        if (Context::Globals::GetLocalPlayerVisibility().IsVisible(kPillageLocation)) {
            Localization::String szString;
            if (iLoyaltyChange > 0) {
                {
                    const Localization::String szLookup =
                        Localization::Lookup("LOC_POST_COMBAT_LOYALTY_PLUS");
                    szString = szLookup;
                }
                szString << iLoyaltyChange;
            } else {
                {
                    const Localization::String szLookup =
                        Localization::Lookup("LOC_POST_COMBAT_LOYALTY_MINUS");
                    szString = szLookup;
                }
                szString << iLoyaltyChange;
            }
            Reporting::Event::Send(0x45b517d6u,
                pkPillagingUnit->GetComponentID(), pkCity->GetLocation(), szString);
        }
    }

    if (!kPlayer.GetDiplomacy().IsAtWarWith(pkCity->GetOwner())) return;
    const Data::TypedVariant* pkHealAmount =
        pkPillagingUnit->EditDynamicProperties().FindVariant(0x2c0247e5u);
    if (!pkHealAmount) return;
    const int iHealAmount = static_cast<int>(*pkHealAmount);
    if (iHealAmount == 0) return;

    const int iPreHealDamage = pkPillagingUnit->GetDamage();
    pkPillagingUnit->ChangeDamage(-iHealAmount);
    const int iDamageHealed = iPreHealDamage - pkPillagingUnit->GetDamage();
    Context::Globals::GetGame()->GetSignals().UnitHealed.Dispatch(
        pkPillagingUnit, iHealAmount, iDamageHealed);
}

// Linux XP2 RVA 0x28de530
void Manager::AwardPlunder(Unit::Instance* pkUnit, const PlotCoord& kLocation) {
    const Map::Instance* pkMap = Context::Globals::GetMap();
    const Map::Plot::Instance* pkPlot = pkMap->GetPlot(kLocation);
    const DistrictTypes eDistrict = pkPlot->GetCityAttributes().GetDistrictType();
    const ImprovementTypes eImprovement = pkPlot->GetImprovementType();
    Player::Instance& kPlayer = Context::Globals::GetPlayer(pkUnit->GetOwner());
    const bool bIsDistrict = eDistrict != DistrictTypes::NO_DISTRICT;
    const auto eEventType = bIsDistrict
        ? static_cast<Events::EventTypes>(0x6d7163b0u)
        : static_cast<Events::EventTypes>(0x30ae2a3du);
    const PlunderTypes ePlunderType = GetPlunderType(pkUnit, kLocation);

    for (int i = 0; i < static_cast<int>(PlunderTypes::NUM_PLUNDER_TYPES); ++i) {
        Localization::String szString;
        Localization::String szFloaterString;
        int iPlunderAmount = 0;
        if (static_cast<int>(ePlunderType) == i) {
            if (ePlunderType == PlunderTypes::PLUNDER_HEAL)
                iPlunderAmount = GetPlunderAmount(pkUnit, pkPlot->GetLocation(), false);
            else
                iPlunderAmount = GetPlunderAmount(pkUnit, pkPlot->GetLocation(), true);
        }

        int iJointPlunderMultiplier = 0;
        auto aPlunderPartners = kPlayer.GetDiplomacy().GetJointWarPlunderPartners(
            pkPlot->GetOwner(), iJointPlunderMultiplier);
        if (i == static_cast<int>(PlunderTypes::PLUNDER_HEAL))
            iPlunderAmount += GetAdditionalPlunderAmounts(pkUnit, pkPlot->GetLocation(),
                false, static_cast<PlunderTypes>(i));
        else
            iPlunderAmount += GetAdditionalPlunderAmounts(pkUnit, pkPlot->GetLocation(),
                true, static_cast<PlunderTypes>(i));
        if (iPlunderAmount > 0) {
            switch (static_cast<PlunderTypes>(i)) {
            case PlunderTypes::PLUNDER_CULTURE:
                kPlayer.EditCulture().ChangeCurrentCulturalProgress(FixedPoint(iPlunderAmount));
                for (const PlayerTypes ePartner : aPlunderPartners) {
                    if (ePartner != pkUnit->GetOwner())
                        Context::Globals::EditPlayer(ePartner).EditCulture()
                            .ChangeCurrentCulturalProgress(FixedPoint(
                                iPlunderAmount * iJointPlunderMultiplier / 100));
                }
                szString = Localization::Lookup("LOC_PLUNDER_CULTURE");
                szString << iPlunderAmount;
                szFloaterString = Localization::Lookup("LOC_KILL_CULTURE");
                szFloaterString << iPlunderAmount;
                break;
            case PlunderTypes::PLUNDER_FAITH:
                kPlayer.EditReligion().ChangeFaithBalance(FixedPoint(iPlunderAmount));
                for (const PlayerTypes ePartner : aPlunderPartners) {
                    if (ePartner != pkUnit->GetOwner())
                        Context::Globals::EditPlayer(ePartner).EditReligion()
                            .ChangeFaithBalance(FixedPoint(
                                iPlunderAmount * iJointPlunderMultiplier / 100));
                }
                szString = Localization::Lookup("LOC_PLUNDER_FAITH");
                szString << iPlunderAmount;
                szFloaterString = Localization::Lookup("LOC_KILL_FAITH");
                szFloaterString << iPlunderAmount;
                break;
            case PlunderTypes::PLUNDER_GOLD:
                kPlayer.EditTreasury().ChangeGoldBalance(FixedPoint(iPlunderAmount));
                for (const PlayerTypes ePartner : aPlunderPartners) {
                    if (ePartner != pkUnit->GetOwner())
                        Context::Globals::EditPlayer(ePartner).EditTreasury()
                            .ChangeGoldBalance(FixedPoint(
                                iPlunderAmount * iJointPlunderMultiplier / 100));
                }
                szString = Localization::Lookup("LOC_PLUNDER_GOLD");
                szString << iPlunderAmount;
                szFloaterString = Localization::Lookup("LOC_KILL_GOLD");
                szFloaterString << iPlunderAmount;
                break;
            case PlunderTypes::PLUNDER_HEAL:
                iPlunderAmount = GetPlunderAmount(pkUnit, kLocation, false);
                pkUnit->ChangeDamage(-iPlunderAmount);
                szString = Localization::Lookup("LOC_PLUNDER_UNIT_HEALED");
                szString << Unit::CManager::GetTypeName(pkUnit);
                break;
            case PlunderTypes::PLUNDER_SCIENCE:
                kPlayer.EditTechs().ChangeCurrentResearchProgress(FixedPoint(iPlunderAmount));
                for (const PlayerTypes ePartner : aPlunderPartners) {
                    if (ePartner != pkUnit->GetOwner())
                        Context::Globals::EditPlayer(ePartner).EditTechs()
                            .ChangeCurrentResearchProgress(FixedPoint(
                                iPlunderAmount * iJointPlunderMultiplier / 100));
                }
                szString = Localization::Lookup("LOC_PLUNDER_SCIENCE");
                szString << iPlunderAmount;
                szFloaterString = Localization::Lookup("LOC_KILL_SCIENCE");
                szFloaterString << iPlunderAmount;
                break;
            default:
                break;
            }

            Reporting::Status::Send(static_cast<uint>(eEventType), pkUnit->GetOwner(), szString);
            if (!szFloaterString.IsEmpty() &&
                    Context::Globals::GetLocalPlayerVisibility().IsVisible(pkUnit->GetLocation())) {
                Reporting::Event::Send(0x45b517d6u,
                    pkUnit->GetComponentID(), pkUnit->GetLocation(), szFloaterString);
            }

            if (pkUnit->GetReligion().GetDistrictFaithOnPlunder() != 0 && eDistrict != DistrictTypes::NO_DISTRICT) {
                Localization::String szString;
                Localization::String szFloaterString;
                const int iPlunderAmount =
                    pkUnit->GetReligion().GetDistrictFaithOnPlunder();
                kPlayer.EditReligion().ChangeFaithBalance(FixedPoint(
                    pkUnit->GetReligion().GetDistrictFaithOnPlunder()));
                szString = Localization::Lookup("LOC_PLUNDER_FAITH");
                szString << iPlunderAmount;
                szFloaterString = Localization::Lookup("LOC_KILL_FAITH");
                szFloaterString << iPlunderAmount;
                Reporting::Status::Send(static_cast<uint>(eEventType), pkUnit->GetOwner(), szString);
                if (!szFloaterString.IsEmpty() &&
                    Context::Globals::GetLocalPlayerVisibility().IsVisible(pkUnit->GetLocation())) {
                    Reporting::Event::Send(0x45b517d6u, pkUnit->GetComponentID(),
                        pkUnit->GetLocation(), szFloaterString);
                }
            } else if (pkUnit->GetReligion().GetImprovementFaithOnPlunder() != 0 &&
                    eImprovement != ImprovementTypes::NO_IMPROVEMENT) {
                Localization::String szString;
                Localization::String szFloaterString;
                const int iPlunderAmount =
                    pkUnit->GetReligion().GetImprovementFaithOnPlunder();
                kPlayer.EditReligion().ChangeFaithBalance(FixedPoint(iPlunderAmount));
                szString = Localization::Lookup("LOC_PLUNDER_FAITH");
                szString << iPlunderAmount;
                szFloaterString = Localization::Lookup("LOC_KILL_FAITH");
                szFloaterString << iPlunderAmount;
                Reporting::Status::Send(static_cast<uint>(eEventType), pkUnit->GetOwner(), szString);
                if (!szFloaterString.IsEmpty() &&
                    Context::Globals::GetLocalPlayerVisibility().IsVisible(pkUnit->GetLocation())) {
                    Reporting::Event::Send(0x45b517d6u, pkUnit->GetComponentID(),
                        pkUnit->GetLocation(), szFloaterString);
                }
            }
        }
    }
}

// Linux XP2 RVA 0x28df210
int Manager::GetPlunderAmount(const Unit::Instance* pkUnit, const PlotCoord& kLocation,
        bool bAdjustForGameSpeedAndTechProgression) {
    const auto* plot = Context::Globals::GetMap()->GetPlot(kLocation);
    const auto district = plot->GetCityAttributes().GetDistrictType();
    const auto improvement = plot->GetImprovementType();
    int amount = 0;
    bool bIsDistrict = false;
    if (district != DistrictTypes::NO_DISTRICT) {
        if (bAdjustForGameSpeedAndTechProgression)
            amount = Rules::Combat::Get().CalculatePlunder(pkUnit, district);
        else
            amount = Definitions::GetDistrictDefinitions().Find(static_cast<uint>(district))->GetPlunderAmount();
        bIsDistrict = true;
    } else if (improvement != ImprovementTypes::NO_IMPROVEMENT) {
        if (bAdjustForGameSpeedAndTechProgression)
            amount = Rules::Combat::Get().CalculatePlunder(pkUnit, improvement);
        else
            amount = Definitions::GetImprovementDefinitions().Find(static_cast<uint>(improvement))->GetPlunderAmount();
    }
    auto& player = Context::Globals::GetPlayer(pkUnit->GetOwner());
    if (bIsDistrict) {
        if (player.GetPillageDistrictModifiers() > 0)
            amount = (100 + player.GetPillageDistrictModifiers()) * amount / 100;
    } else if (player.GetPillageImprovementModifiers() > 0) {
        amount = (100 + player.GetPillageImprovementModifiers()) * amount / 100;
    }
    return amount;
}

// Linux XP2 RVA 0x28df340
int Manager::GetAdditionalPlunderAmounts(const Unit::Instance* pkUnit, const PlotCoord& kLocation,
        bool bAdjustForGameSpeedAndTechProgression, PlunderTypes ePlunderType) {
    const auto* plot = Context::Globals::GetMap()->GetPlot(kLocation);
    const auto district = plot->GetCityAttributes().GetDistrictType();
    const auto improvement = plot->GetImprovementType();
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> amounts;
    int total = 0;
    if (pkUnit && plot && pkUnit->GetOwner() != PlayerTypes::NO_PLAYER) {
        auto& player = Context::Globals::GetPlayer(pkUnit->GetOwner());
        if (district != DistrictTypes::NO_DISTRICT)
            amounts = player.GetAdditionalPillagingAmountDistrict(district, ePlunderType);
        else
            amounts = player.GetAdditionalPillagingAmountImprovement(improvement, ePlunderType);
        for (int i = 0; i < amounts.size(); ++i) {
            if (bAdjustForGameSpeedAndTechProgression)
                total += Rules::Combat::Get().CalculateAdditionalPlunder(pkUnit, improvement, amounts[i]);
            else
                total += amounts[i];
        }
        if (player.GetPillageImprovementModifiers() > 0)
            total = (100 + player.GetPillageImprovementModifiers()) * total / 100;
    }
    return total;
}

// Linux XP2 RVA 0x28ceb00
bool Manager::IsEnemyOrZOC(PlayerTypes ePlayer, const PlotCoord& kLocation) {
    if (GetBestDefender(kLocation, PlayerTypes::NO_PLAYER, ePlayer, nullptr, MUST_BE_AT_WAR)) return true;
    const auto domain = Map::GetInstance().GetPlot(kLocation)->IsWater() ? DomainTypes::DOMAIN_SEA : DomainTypes::DOMAIN_LAND;
    return Rules::Movement::Get().IsInEnemyZOC(ePlayer, domain, ReligionTypes::NO_RELIGION,
                                              LayeredPlotCoord(kLocation, 0), nullptr, false);
}

// Linux XP2 RVA 0x28ce9d0
bool Manager::IsEnemyAt(const Unit::Instance* pkAttacker, const PlotCoord& kLocation) {
    const auto* defender = GetBestDefender(kLocation, PlayerTypes::NO_PLAYER, pkAttacker->GetOwner(),
                                           pkAttacker, MUST_BE_AT_WAR | CAN_SEE_PLOT);
    if (defender && (defender->GetDomain() != DomainTypes::DOMAIN_AIR ||
                     defender->GetActivityType() == UnitActivityTypes::ACTIVITY_INTERCEPT))
        return true;
    const auto* district = GetEnemyDistrict(kLocation, pkAttacker->GetOwner());
    return district && (district->IsCityCenter() ||
                        (!district->HasMaxDamage() && district->IsComplete() && !district->IsPillaged()));
}

// Linux XP2 RVA 0x28cd010
bool Manager::TestRangedAttackInto(const District::Instance* pkAttacker, const PlotCoord& kLocation) {
    const auto* district = GetEnemyDistrict(kLocation, pkAttacker->GetOwner());
    if (district && district->IsDefensible()) return false;
    return GetBestDefender(kLocation, PlayerTypes::NO_PLAYER, pkAttacker, MUST_BE_AT_WAR) != nullptr;
}

// Linux XP2 RVA 0x28cc710
bool Manager::RangedAttackInto(District::Instance* pkAttacker, const PlotCoord& kLocation) {
    Results results;
    if (GetEnemyDefensibleDistrict(kLocation, pkAttacker->GetOwner())) return false;
    auto* defender = GetBestDefender(kLocation, PlayerTypes::NO_PLAYER, pkAttacker, MUST_BE_AT_WAR | CAN_BE_NON_COMBAT);
    if (!defender || !GenerateCombatResults(CombatTypes::COMBAT_RANGED, pkAttacker, defender, &results, NO_OPTIONS))
        return false;
    Unit::Operations::Manager::Edit().SetAutomateType(defender, UnitAutomateTypes::NO_AUTOMATE);
    ResolveCombat(results);
    return true;
}

// Linux XP2 RVA 0x28cf160
CombatTypes Manager::GetCombatType(const District::Instance* pkAttacker, const Unit::Instance* pkDefender) {
    CombatTypes type = CombatTypes::NO_COMBAT;
    if (pkAttacker && pkAttacker->CanAttack() && pkAttacker->GetAttackRange() > 0)
        type = CombatTypes::COMBAT_RANGED;
    return type;
}

// Linux XP2 RVA 0x28ccce0
CombatTypes Manager::GetCombatType(const Unit::Instance* pkAttacker, const Unit::Instance* pkDefender) {
    if (!pkAttacker) return CombatTypes::NO_COMBAT;
    if (pkAttacker->GetDomain() != DomainTypes::DOMAIN_AIR) {
        if (!pkDefender) return CombatTypes::NO_COMBAT;
        if (pkAttacker->GetReligion().GetReligiousStrength() > 0 && pkDefender->GetReligion().GetReligiousStrength() > 0)
            return CombatTypes::COMBAT_RELIGIOUS;
        if (pkAttacker->GetRangedCombat() > 0 && pkAttacker->GetRangedCombat() > pkAttacker->GetBombardCombat() &&
            pkAttacker->GetRangedCombat() > pkAttacker->GetCombat(false))
            return CombatTypes::COMBAT_RANGED;
        if (pkAttacker->GetBombardCombat() > 0 && pkAttacker->GetBombardCombat() > pkAttacker->GetRangedCombat() &&
            pkAttacker->GetBombardCombat() > pkAttacker->GetCombat(false))
            return CombatTypes::COMBAT_BOMBARD;
        return CombatTypes::COMBAT_MELEE;
    }
    return CombatTypes::COMBAT_AIR;
}

// Linux XP2 RVA 0x28ccf20
CombatTypes Manager::GetCombatType(const Unit::Instance* pkAttacker, const District::Instance* pkDefender) {
    if (!pkAttacker) return CombatTypes::NO_COMBAT;
    if (pkAttacker->GetDomain() != DomainTypes::DOMAIN_AIR) {
        if (!pkDefender) return CombatTypes::NO_COMBAT;
        if (pkAttacker->GetRangedCombat() > 0 && pkAttacker->GetRangedCombat() > pkAttacker->GetBombardCombat() &&
            pkAttacker->GetRangedCombat() > pkAttacker->GetCombat(false))
            return CombatTypes::COMBAT_RANGED;
        if (pkAttacker->GetBombardCombat() > 0 && pkAttacker->GetBombardCombat() > pkAttacker->GetRangedCombat() &&
            pkAttacker->GetBombardCombat() > pkAttacker->GetCombat(false))
            return CombatTypes::COMBAT_BOMBARD;
        if (pkAttacker->GetReligion().GetReligiousStrength() > 0) return CombatTypes::COMBAT_RELIGIOUS;
        return CombatTypes::COMBAT_MELEE;
    }
    return CombatTypes::COMBAT_AIR;
}

// Linux XP2 RVA 0x28ceba0
uint Manager::GetDefenderCount(const PlotCoord& kLocation, PlayerTypes eDefendingPlayer, bool bIncludeReligious) {
    if (!kLocation.IsValid()) return 0;
    uint count = 0;
    const auto& units = Map::GetInstance().GetUnits();
    for (int layer = 0; layer < units.GetLayerCount(); ++layer) {
        const auto& ids = units.GetUnitsByIndex(kLocation, layer);
        for (auto it = ids.begin(); it != ids.end(); ++it) {
            const auto* unit = Unit::CManager::GetUnit(*it);
            if (unit && !unit->IsDelayedDeath() &&
                (unit->IsCombat() || (bIncludeReligious && unit->GetReligion().GetReligiousStrength() > 0)))
                ++count;
        }
    }
    return count;
}

// Linux XP2 RVA 0x28ceef0
Unit::Instance* Manager::GetBestReligiousDefender(const Map::ComponentIDFixedVector& kPlotUnits,
        PlayerTypes eDefendingPlayer, PlayerTypes eAttackingPlayer, const Unit::Instance* pkAttacker, uint uiOptions) {
    const auto* visibility = eAttackingPlayer == PlayerTypes::NO_PLAYER
        ? nullptr : &Context::Globals::GetPlayerVisibility(eAttackingPlayer);
    Unit::Instance* best = nullptr;
    for (auto it = kPlotUnits.begin(); it != kPlotUnits.end(); ++it) {
        auto* unit = Unit::CManager::EditUnit(*it);
        if (!unit || unit->IsDelayedDeath() || unit->GetOwner() == eAttackingPlayer) continue;
        if (eDefendingPlayer != PlayerTypes::NO_PLAYER && unit->GetOwner() != eDefendingPlayer) continue;
        if (!(uiOptions & CAN_BE_NON_COMBAT) && !unit->IsCombat()) continue;
        if (visibility && !visibility->IsVisible(unit)) continue;
        if ((uiOptions & MUST_BE_ABLE_TO_MOVE) && (!unit->CanMove() || unit->IsCargo())) continue;
        if (Rules::Combat::Get().IsBetterReligiousDefenderThan(unit, best, pkAttacker)) best = unit;
    }
    return best;
}

// Linux XP2 RVA 0x28cecc0
bool Manager::IsUnitVisible(PlayerTypes eAttackingPlayer, const Unit::Instance* pkUnit, uint uiOptions) {
    if (eAttackingPlayer != PlayerTypes::NO_PLAYER) {
        const auto& kAttackingPlayerVis = Context::Globals::GetPlayerVisibility(eAttackingPlayer);
        if (pkUnit) {
            PlotCoord kLocation = pkUnit->GetLocation();
            if (kLocation.IsValid() && ((uiOptions & CAN_SEE_PLOT) || kAttackingPlayerVis.IsVisible(kLocation))) {
                if (pkUnit->GetOwner() == eAttackingPlayer || (uiOptions & CAN_SEE_PLOT) ||
                    !pkUnit->HasHiddenVisibility() ||
                    kAttackingPlayerVis.IsLayerVisible(kLocation, kAttackingPlayerVis.GetParent()
                        .GetHiddenVisibilityLayerID(static_cast<HiddenVisibilityTypes>(0)))) {
                    const auto* pUnitDef = pkUnit->GetDefinition();
                    if (pUnitDef) {
                        if (pkUnit->GetDefinition()->IsTeamVisibility()) {
                            if (pkUnit->GetOwner() != eAttackingPlayer) return false;
                        }
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x28cd8b0
Unit::Instance* Manager::GetBestAntiAir(const PlotCoord& kLocation, const Unit::Instance* pkDefender,
        PlayerTypes eDefendingPlayer, PlayerTypes eAttackingPlayer, const Unit::Instance* pkAttacker,
        uint uiOptions) {
    const auto* map = Context::Globals::GetMap();
    const uint layer = pkAttacker ? pkAttacker->GetLocationLayer() : 0;
    const auto& units = map->GetUnits().GetUnits(kLocation, layer);
    const auto* visibility = eAttackingPlayer != PlayerTypes::NO_PLAYER && (uiOptions & USE_ATTACKER_VISIBLITY)
        ? &Context::Globals::GetPlayerVisibility(eAttackingPlayer) : nullptr;
    Unit::Instance* best = nullptr;
    for (auto it = units.begin(); it != units.end(); ++it) {
        auto* unit = Unit::CManager::EditUnit(*it);
        if (!unit || unit->IsDelayedDeath() || unit->GetOwner() == eAttackingPlayer) continue;
        if (unit->GetDefinition()->GetAntiAirCombat() <= 0) continue;
        if (unit->IsEmbarked() && !unit->GetCombatModifiers().CanFightWhileEmbarked()) continue;
        if (eDefendingPlayer != PlayerTypes::NO_PLAYER && unit->GetOwner() != eDefendingPlayer) continue;
        if (eAttackingPlayer != PlayerTypes::NO_PLAYER && (uiOptions & MUST_BE_AT_WAR) &&
            !IsEnemy(unit->GetOwner(), eAttackingPlayer)) continue;
        if (visibility && !visibility->IsVisible(unit)) continue;
        if ((uiOptions & MUST_BE_ABLE_TO_MOVE) && (!unit->CanMove() || unit->IsCargo())) continue;
        if (Rules::Combat::Get().IsBetterAntiAirThan(unit, best, pkAttacker) && unit != pkDefender)
            best = unit;
    }
    if (best) return best;
    for (int direction = 0; direction < 6; ++direction) {
        const auto& adjacentUnits = map->GetUnits().GetUnits(
            map->GetAdjacentPlotLocation(kLocation, static_cast<DirectionTypes>(direction)), layer);
        for (auto it = adjacentUnits.begin(); it != adjacentUnits.end(); ++it) {
            auto* unit = Unit::CManager::EditUnit(*it);
            if (!unit || unit->IsDelayedDeath() || unit->GetOwner() == eAttackingPlayer) continue;
            if (unit->GetDefinition()->GetAntiAirCombat() <= 0) continue;
            if (unit->IsEmbarked() && !unit->GetCombatModifiers().CanFightWhileEmbarked()) continue;
            if (eDefendingPlayer != PlayerTypes::NO_PLAYER && unit->GetOwner() != eDefendingPlayer) continue;
            if (eAttackingPlayer != PlayerTypes::NO_PLAYER && (uiOptions & MUST_BE_AT_WAR) &&
                !IsEnemy(unit->GetOwner(), eAttackingPlayer)) continue;
            if (visibility && !visibility->IsVisible(unit)) continue;
            if ((uiOptions & MUST_BE_ABLE_TO_MOVE) && (!unit->CanMove() || unit->IsCargo())) continue;
            if (Rules::Combat::Get().IsBetterAntiAirThan(unit, best, pkAttacker) && unit != pkDefender)
                best = unit;
        }
    }
    return best;
}

// Linux XP2 RVA 0x28ce5f0
Unit::Instance* Manager::GetBestAntiAir(const PlotCoord& kLocation, const Unit::Instance* pkDefender,
        PlayerTypes eDefendingPlayer, PlayerTypes eAttackingPlayer, const District::Instance* pkAttacker,
        uint uiOptions) {
    const auto* map = Context::Globals::GetMap();
    const auto& units = map->GetUnits().GetUnits(kLocation, uint{0});
    const auto* visibility = eAttackingPlayer != PlayerTypes::NO_PLAYER && (uiOptions & USE_ATTACKER_VISIBLITY)
        ? &Context::Globals::GetPlayerVisibility(eAttackingPlayer) : nullptr;
    Unit::Instance* best = nullptr;
    for (auto it = units.begin(); it != units.end(); ++it) {
        auto* unit = Unit::CManager::EditUnit(*it);
        if (!unit || unit->IsDelayedDeath() || unit->GetOwner() == eAttackingPlayer) continue;
        if (unit->GetDefinition()->GetAntiAirCombat() <= 0) continue;
        if (eDefendingPlayer != PlayerTypes::NO_PLAYER && unit->GetOwner() != eDefendingPlayer) continue;
        if (eAttackingPlayer != PlayerTypes::NO_PLAYER && (uiOptions & MUST_BE_AT_WAR) &&
            !IsEnemy(unit->GetOwner(), eAttackingPlayer)) continue;
        if (visibility && !visibility->IsVisible(unit)) continue;
        if ((uiOptions & MUST_BE_ABLE_TO_MOVE) && (!unit->CanMove() || unit->IsCargo())) continue;
        if (Rules::Combat::Get().IsBetterAntiAirThan(unit, best, pkAttacker)) best = unit;
    }
    if (best) return best;
    for (int direction = 0; direction < 6; ++direction) {
        const auto& adjacentUnits = map->GetUnits().GetUnits(
            map->GetAdjacentPlotLocation(kLocation, static_cast<DirectionTypes>(direction)), uint{0});
        for (auto it = adjacentUnits.begin(); it != adjacentUnits.end(); ++it) {
            auto* unit = Unit::CManager::EditUnit(*it);
            if (!unit || unit->IsDelayedDeath() || unit->GetOwner() == eAttackingPlayer) continue;
            if (unit->GetDefinition()->GetAntiAirCombat() <= 0) continue;
            if (eDefendingPlayer != PlayerTypes::NO_PLAYER && unit->GetOwner() != eDefendingPlayer) continue;
            if (eAttackingPlayer != PlayerTypes::NO_PLAYER && (uiOptions & MUST_BE_AT_WAR) &&
                !IsEnemy(unit->GetOwner(), eAttackingPlayer)) continue;
            if (visibility && !visibility->IsVisible(unit)) continue;
            if ((uiOptions & MUST_BE_ABLE_TO_MOVE) && (!unit->CanMove() || unit->IsCargo())) continue;
            if (Rules::Combat::Get().IsBetterAntiAirThan(unit, best, pkAttacker)) best = unit;
        }
    }
    return best;
}

} // namespace GameCore::Combat

void GameCore::Combat::Manager::Uninitialize() {
}

namespace GameCore::Combat {

// Linux XP2 RVA 0x28cc2b0
bool Manager::AttackInto(Unit::Instance* pkUnit, int iX, int iY, bool* bAttackerTeleported) {
    return AttackInto(pkUnit, PlotCoord(iX, iY), bAttackerTeleported);
}

// Linux XP2 RVA 0x28cc2f0
bool Manager::AttackInto(Unit::Instance* pkUnit, const Map::Plot::Instance* pkPlot, bool* bAttackerTeleported) {
    return pkPlot && AttackInto(pkUnit, pkPlot->GetLocation(), bAttackerTeleported);
}

// Linux XP2 RVA 0x28cca30
bool Manager::RangedAttackInto(Unit::Instance* pkUnit, int iX, int iY) {
    return RangedAttackInto(pkUnit, PlotCoord(iX, iY));
}

// Linux XP2 RVA 0x28cca60
bool Manager::RangedAttackInto(Unit::Instance* pkUnit, const Map::Plot::Instance* pkPlot) {
    return pkPlot && RangedAttackInto(pkUnit, pkPlot->GetLocation());
}

// Linux XP2 RVA 0x28cca90
bool Manager::RangedAttackInto(District::Instance* pkDistrict, int iX, int iY) {
    return RangedAttackInto(pkDistrict, PlotCoord(iX, iY));
}

// Linux XP2 RVA 0x28ccac0
bool Manager::RangedAttackInto(District::Instance* pkDistrict, const Map::Plot::Instance* pkPlot) {
    return pkPlot && RangedAttackInto(pkDistrict, pkPlot->GetLocation());
}

// Linux XP2 RVA 0x28cd070
bool Manager::TestRangedAttackInto(const Unit::Instance* pkUnit, int iX, int iY) {
    return TestRangedAttackInto(pkUnit, PlotCoord(iX, iY));
}

// Linux XP2 RVA 0x28cd0a0
bool Manager::TestRangedAttackInto(const Unit::Instance* pkUnit, const Map::Plot::Instance* pkPlot) {
    if (!pkPlot) return false;
    const int x = pkPlot->GetX();
    return TestRangedAttackInto(pkUnit, x, pkPlot->GetY());
}

// Linux XP2 RVA 0x28cd0e0
bool Manager::TestRangedAttackInto(const District::Instance* pkDistrict, int iX, int iY) {
    return TestRangedAttackInto(pkDistrict, PlotCoord(iX, iY));
}

// Linux XP2 RVA 0x28cd110
bool Manager::TestRangedAttackInto(const District::Instance* pkDistrict, const Map::Plot::Instance* pkPlot) {
    if (!pkPlot) return false;
    const int x = pkPlot->GetX();
    return TestRangedAttackInto(pkDistrict, x, pkPlot->GetY());
}

// Linux XP2 RVA 0x28ce200
bool Manager::AirAttackInto(Unit::Instance* pkUnit, int iX, int iY) {
    return AirAttackInto(pkUnit, PlotCoord(iX, iY));
}

// Linux XP2 RVA 0x28ce230
bool Manager::AirAttackInto(Unit::Instance* pkUnit, const Map::Plot::Instance* pkPlot) {
    return pkPlot && AirAttackInto(pkUnit, pkPlot->GetLocation());
}

// Linux XP2 RVA 0x28ce3a0
bool Manager::TestAirAttackInto(const Unit::Instance* pkUnit, int iX, int iY) {
    return TestAirAttackInto(pkUnit, PlotCoord(iX, iY));
}

// Linux XP2 RVA 0x28ce3d0
bool Manager::TestAirAttackInto(const Unit::Instance* pkUnit, const Map::Plot::Instance* pkPlot) {
    return pkPlot && TestAirAttackInto(pkUnit, pkPlot->GetLocation());
}

// Linux XP2 RVA 0x28ce960
bool Manager::WMDStrikeInto(Unit::Instance* pkUnit, int iX, int iY, WMDTypes eWMD) {
    return WMDStrikeInto(pkUnit, PlotCoord(iX, iY), eWMD);
}

// Linux XP2 RVA 0x28ce990
bool Manager::WMDStrikeInto(Unit::Instance* pkUnit, const Map::Plot::Instance* pkPlot, WMDTypes eWMD) {
    return pkPlot && WMDStrikeInto(pkUnit, pkPlot->GetLocation(), eWMD);
}

// Linux XP2 RVA 0x28ceac0
bool Manager::IsEnemyAt(const Unit::Instance* pkUnit, const Map::Plot::Instance* pkPlot) {
    if (!pkPlot) return false;
    const int x = pkPlot->GetX();
    return IsEnemyAt(pkUnit, x, pkPlot->GetY());
}

// Linux XP2 RVA 0x28cedf0
bool Manager::HasReligiousDefender(const Map::ComponentIDFixedVector& kPlotUnits, PlayerTypes eDefendingPlayer,
        PlayerTypes eAttackingPlayer, uint uiOptions) {
    const auto* visibility = eAttackingPlayer == PlayerTypes::NO_PLAYER
        ? nullptr : &Context::Globals::GetPlayerVisibility(eAttackingPlayer);
    for (auto it = kPlotUnits.begin(); it != kPlotUnits.end(); ++it) {
        auto* unit = Unit::CManager::EditUnit(*it);
        if (!unit || unit->IsDelayedDeath() || unit->GetOwner() == eAttackingPlayer) continue;
        if (eDefendingPlayer != PlayerTypes::NO_PLAYER && unit->GetOwner() != eDefendingPlayer) continue;
        if (visibility && !visibility->IsVisible(unit)) continue;
        if ((uiOptions & MUST_BE_ABLE_TO_MOVE) && (!unit->CanMove() || unit->IsCargo())) continue;
        if (unit->GetReligion().GetReligiousStrength() <= 0) continue;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x28c9da0
District::Instance* Manager::GetEnemyDefensibleDistrict(const PlotCoord& kLocation, PlayerTypes ePlayer) {
    auto* district = GetEnemyDistrict(kLocation, ePlayer);
    if (district) {
        if (district->IsDefensible()) return district;
    }
    return nullptr;
}

// Linux XP2 RVA 0x28cf0a0
bool Manager::IsEnemyDefensibleDistrict(const PlotCoord& kLocation, PlayerTypes ePlayer) {
    if (!kLocation.IsValid() || ePlayer == PlayerTypes::NO_PLAYER) return false;
    const auto* district = GetEnemyDistrict(kLocation, ePlayer);
    return district && district->IsDefensible();
}

// Linux XP2 RVA 0x28d56a0
void Manager::ResolveReligiousCombat(const Results& kResults, uint uiParentEventID) {
    switch (kResults.GetVersusType()) {
    case CombatVersusTypes::COMBAT_UNIT_VS_UNIT:
        ResolveReligiousUnitVsUnitCombat(kResults, uiParentEventID);
        return;
    default: return;
    }
}

} // namespace GameCore::Combat
