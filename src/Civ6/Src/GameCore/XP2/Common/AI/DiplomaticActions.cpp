#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::AI { class Diplomatic; }
namespace GameCore::Player { class Instance; }

#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::AI {

class DenouncementEvaluator {
public:
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *);
    // XP2 declaration 0x2088110
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x2088120
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool);
    static void PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &);
    // XP2 declaration 0x2088170
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance &, const GameCore::Player::Instance &, int &, uint &, GameCore::AI::DealDirection);
};

} // namespace GameCore::AI

#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticActionHandler.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticActionHandler.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.parts/BoostSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/DiplomaticEvaluators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/Diplomatic.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticState.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiCongressSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiUnitEfficiency.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiProjectModifiers.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategicUnitProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategicRegions.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategic.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/RegionEvaluator.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/StateVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.parts/TriggeredTreeInfo.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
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
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/Types/Types_BitField.parts/DynamicBitField.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/CityPlanner.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/CitySiteEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/Diplomatic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticActionEvaluators.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticState.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticTransition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/MayhemTracker.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/StateVector.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/TriggeredTransition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.parts/UnitProduction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/VictoryStrategy.parts/VictoryStrategy.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelationship.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::AI { class Diplomatic; }
namespace GameCore::Player { class Instance; }

namespace GameCore::AI {

class ResearchAgreementEvaluator {
public:
    // XP2 declaration 0x208a590
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x208a630
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x208a6d0
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool);
    // XP2 declaration 0x2092310
    static void PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &);
    // XP2 declaration 0x208a6e0
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x208a6f0
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction);
};

} // namespace GameCore::AI

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetEmbassy.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetDelegation.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Economic.h"

namespace GameCore::AI { class Diplomatic; }
namespace GameCore::Player { class Instance; }

namespace GameCore::AI {

class DefensivePactEvaluator {
public:
    // XP2 declaration 0x2087d30
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x2087dd0
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x2087e70
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool);
    // XP2 declaration 0x20922d0
    static void PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &);
    // XP2 declaration 0x2087ec0
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x20922e0
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction);
};

} // namespace GameCore::AI

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetFriend.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"

namespace GameCore::AI { class Diplomatic; }
namespace GameCore::Player { class Instance; }

namespace GameCore::AI {

class DeclareFriendEvaluator {
public:
    // XP2 declaration 0x2086450
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x2086640
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x20867d0
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool isPrepped);
    // XP2 declaration 0x2092f30
    static void PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &);
    // XP2 declaration 0x2086890
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x2092f40
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction);
};

} // namespace GameCore::AI

namespace GameCore::AI { class Diplomatic; }
namespace GameCore::Player { class Instance; }

namespace GameCore::AI {

class DemandTributeEvaluator {
public:
    // XP2 declaration 0x2087ed0
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x2087f40
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x20880b0
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool);
    // XP2 declaration 0x2092290
    static void PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &);
    // XP2 declaration 0x2088100
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x20922a0
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction);
};

} // namespace GameCore::AI

#include "Reconstruction/inc/GameCore/AI/DiploActions/Functions.hpp"

namespace GameCore::AI { class Diplomatic; }
namespace GameCore::Player { class Instance; }

namespace GameCore::AI {

class DiplomaticDelegationEvaluator {
public:
    // XP2 declaration 0x20881d0
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x2088230
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x2088390
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool);
    // XP2 declaration 0x2092ef0
    static void PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &);
    // XP2 declaration 0x20884e0
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x2092f00
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction);
};

} // namespace GameCore::AI

namespace GameCore::AI { class Diplomatic; }
namespace GameCore::Player { class Instance; }

namespace GameCore::AI {

class DiplomaticEmbassyEvaluator {
public:
    // XP2 declaration 0x20885b0
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x2088610
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x2088770
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool);
    // XP2 declaration 0x2091d30
    static void PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &);
    // XP2 declaration 0x20888c0
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x2091d80
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction);
};

} // namespace GameCore::AI

namespace GameCore::AI { class Diplomatic; }
namespace GameCore::Player { class Instance; }

namespace GameCore::AI {

class KeepPromiseDontConvertEvaluator {
public:
    // XP2 declaration 0x208bff0
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x2093530
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *);
    // XP2 declaration 0x208c090
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool);
    // XP2 declaration 0x2093540
    static void PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &);
    // XP2 declaration 0x208c0e0
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x2093550
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction);
};

} // namespace GameCore::AI

namespace GameCore::AI { class Diplomatic; }
namespace GameCore::Player { class Instance; }

namespace GameCore::AI {

class KeepPromiseDontDigArtifactsEvaluator {
public:
    // XP2 declaration 0x208c0f0
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x2093560
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *);
    // XP2 declaration 0x208c190
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool);
    // XP2 declaration 0x2093570
    static void PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &);
    // XP2 declaration 0x208c1e0
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x2093580
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction);
};

} // namespace GameCore::AI

namespace GameCore::AI { class Diplomatic; }
namespace GameCore::Player { class Instance; }

namespace GameCore::AI {

class KeepPromiseDontSettleTooNearEvaluator {
public:
    // XP2 declaration 0x208c1f0
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x2093590
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *);
    // XP2 declaration 0x208c290
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool);
    // XP2 declaration 0x20935a0
    static void PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &);
    // XP2 declaration 0x208c2e0
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x20935b0
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction);
};

} // namespace GameCore::AI

namespace GameCore::AI { class Diplomatic; }
namespace GameCore::Player { class Instance; }

namespace GameCore::AI {

class KeepPromiseDontSpyEvaluator {
public:
    // XP2 declaration 0x208bef0
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x2093500
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *);
    // XP2 declaration 0x208bf90
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool);
    // XP2 declaration 0x2093510
    static void PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &);
    // XP2 declaration 0x208bfe0
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x2093520
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction);
};

} // namespace GameCore::AI

namespace GameCore::AI { class Diplomatic; }
namespace GameCore::Player { class Instance; }

namespace GameCore::AI {

class MakeAllianceEvaluator {
public:
    // XP2 declaration 0x2089720
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x2089830
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x2089940
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent, bool);
    // XP2 declaration 0x2092f10
    static void PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &);
    // XP2 declaration 0x2089950
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x2092f20
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction);
};

} // namespace GameCore::AI

#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"

namespace GameCore::AI { class Diplomatic; }
namespace GameCore::Player { class Instance; }

namespace GameCore::AI {

class OpenBordersEvaluator {
public:
    // XP2 declaration 0x208a200
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x208a2a0
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x208a570
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool);
    // XP2 declaration 0x20922b0
    static void PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &);
    // XP2 declaration 0x208a580
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x20922c0
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction);
};

} // namespace GameCore::AI

#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"

namespace GameCore::AI { class Diplomatic; }
namespace GameCore::Player { class Instance; }

namespace GameCore::AI {

class ThirdPartyWarEvaluator {
public:
    // XP2 declaration 0x20892a0
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic *);
    // XP2 declaration 0x20892b0
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x20893e0
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool);
    // XP2 declaration 0x2092300
    static void PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &);
    // XP2 declaration 0x20893f0
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x2089400
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction);
};

} // namespace GameCore::AI

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStateAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include <algorithm>
#include <cmath>
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledgeOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivArmyKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetsIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetListAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/TradeKnowledge.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceFounded.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceCulturalIdentity.inl"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionCombatBonus.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.parts/DiplomaticState.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStateAction.parts/DiplomaticStateAction.inl"
#include "Reconstruction/src/GameCore/Definition/GrievanceEra.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/EraReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/ArmyKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityTradeInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Economic.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/Military.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/Research.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/Targets.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/TechAnalyzer.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.parts/DiplomaticState.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStateAction.parts/DiplomaticStateAction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"

namespace GameCore::AI {
inline void DeclareFriendEvaluator::PrepareAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}
}
namespace GameCore::AI {
inline GameCore::FixedPoint DeclareFriendEvaluator::EvaluateDeal(
    const GameCore::Player::Instance &, const GameCore::Player::Instance &, int &, uint &,
    GameCore::AI::DealDirection) {
    return 0;
}
}

namespace GameCore::AI {
inline void DefensivePactEvaluator::PrepareAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}
}
namespace GameCore::AI {
inline void DefensivePactEvaluator::TakeAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}
}
namespace GameCore::AI {
inline GameCore::FixedPoint DefensivePactEvaluator::EvaluateDeal(
    const GameCore::Player::Instance &, const GameCore::Player::Instance &, int &, uint &,
    GameCore::AI::DealDirection) {
    return 0;
}
}

namespace GameCore::AI {
inline void DemandTributeEvaluator::PrepareAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}
}
namespace GameCore::AI {
inline void DemandTributeEvaluator::TakeAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}
}
namespace GameCore::AI {
inline GameCore::FixedPoint DemandTributeEvaluator::EvaluateDeal(
    const GameCore::Player::Instance &, const GameCore::Player::Instance &, int &, uint &,
    GameCore::AI::DealDirection) {
    return 0;
}
}

namespace GameCore::AI {
inline void DiplomaticDelegationEvaluator::PrepareAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}
}
namespace GameCore::AI {
inline GameCore::FixedPoint DiplomaticDelegationEvaluator::EvaluateDeal(
    const GameCore::Player::Instance &, const GameCore::Player::Instance &, int &, uint &,
    GameCore::AI::DealDirection) {
    return 0;
}
}

namespace GameCore::AI {
inline void DiplomaticEmbassyEvaluator::PrepareAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}
}
namespace GameCore::AI {
inline GameCore::FixedPoint DiplomaticEmbassyEvaluator::EvaluateDeal(
    const GameCore::Player::Instance &, const GameCore::Player::Instance &, int &, uint &,
    GameCore::AI::DealDirection) {
    return 0;
}
}

namespace GameCore::AI {
inline void MakeAllianceEvaluator::PrepareAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}
}
namespace GameCore::AI {
inline void MakeAllianceEvaluator::TakeAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}
}
namespace GameCore::AI {
inline GameCore::FixedPoint MakeAllianceEvaluator::EvaluateDeal(
    const GameCore::Player::Instance &, const GameCore::Player::Instance &, int &, uint &,
    GameCore::AI::DealDirection) {
    return 0;
}
}

namespace GameCore::AI {
inline void OpenBordersEvaluator::PrepareAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}
}
namespace GameCore::AI {
inline void OpenBordersEvaluator::TakeAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}
}
namespace GameCore::AI {
inline GameCore::FixedPoint OpenBordersEvaluator::EvaluateDeal(
    const GameCore::Player::Instance &, const GameCore::Player::Instance &, int &, uint &,
    GameCore::AI::DealDirection) {
    return 0;
}
}

namespace GameCore::AI {
inline void ResearchAgreementEvaluator::PrepareAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}
}
namespace GameCore::AI {
inline void ResearchAgreementEvaluator::TakeAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}
}

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetFriend.inl"

namespace GameCore::AI { class Diplomatic; }
namespace GameCore::Player { class Instance; }

namespace GameCore::AI {

class DeclareWarEvaluator {
public:
    // XP2 declaration 0x2092b70
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *, GameCore::WarTypes);
    // XP2 declaration 0x2086900
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo, GameCore::WarTypes warType);
    // XP2 declaration 0x2086ba0
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool isPrepped, GameCore::WarTypes warType);
    // XP2 declaration 0x2086c40
    static void PrepareAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x2086d70
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent, GameCore::WarTypes warType);
    // XP2 declaration 0x2092a30
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction);
};

} // namespace GameCore::AI

namespace GameCore::AI { class Diplomatic; }
namespace GameCore::Player { class Instance; }

namespace GameCore::AI {

class DefaultDiplomaticActionEvaluator {
public:
    // XP2 declaration 0x2092340
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *);
    // XP2 declaration 0x2092360
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *);
    // XP2 declaration 0x2092370
    static bool IsReady(const GameCore::Player::Instance &, const GameCore::Player::Instance &, bool);
    // XP2 declaration 0x2092380
    static void PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &);
    // XP2 declaration 0x2092390
    static void TakeAction(GameCore::Player::Instance &, const GameCore::Player::Instance &);
    // XP2 declaration 0x20923a0
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction);
};

} // namespace GameCore::AI

namespace GameCore::AI { class Diplomatic; }
namespace GameCore::Player { class Instance; }

namespace GameCore::AI {

class GrantInfluenceEvaluator {
public:
    // XP2 declaration 0x20935c0
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *);
    // XP2 declaration 0x208bbc0
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x208be20
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool);
    // XP2 declaration 0x208be70
    static void PrepareAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x208be80
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x20935d0
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction);
};

} // namespace GameCore::AI

namespace GameCore::AI { class Diplomatic; }
namespace GameCore::Player { class Instance; }

namespace GameCore::AI {

class JointWarEvaluator {
public:
    // XP2 declaration 0x2088990
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic *);
    // XP2 declaration 0x20889a0
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x2088bb0
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool);
    // XP2 declaration 0x20922f0
    static void PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &);
    // XP2 declaration 0x2088bc0
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x2088bd0
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction);
};

} // namespace GameCore::AI

namespace GameCore::AI { class Diplomatic; }
namespace GameCore::Player { class Instance; }

namespace GameCore::AI {

class MinorCivWarEvaluator {
public:
    // XP2 declaration 0x20935e0
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *);
    // XP2 declaration 0x208b430
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x208b740
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool);
    // XP2 declaration 0x208b7d0
    static void PrepareAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x208b800
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x20935f0
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction);
};

} // namespace GameCore::AI

namespace GameCore::AI { class Diplomatic; }
namespace GameCore::Player { class Instance; }

namespace GameCore::AI {

class ProposeAllianceEvaluator {
public:
    // XP2 declaration 0x2089960
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo, GameCore::AllianceTypes allianceType);
    // XP2 declaration 0x2089ba0
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo, GameCore::AllianceTypes allianceType);
    // XP2 declaration 0x2089de0
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent, bool, GameCore::AllianceTypes allianceType);
    // XP2 declaration 0x2093040
    static void PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &);
    // XP2 declaration 0x2089df0
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent, GameCore::AllianceTypes allianceType);
    // XP2 declaration 0x2093090
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction);
};

} // namespace GameCore::AI

#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ProposeDealEvaluator.hpp"

namespace GameCore::AI { class Diplomatic; }
namespace GameCore::Player { class Instance; }

namespace GameCore::AI {

class ProposePeaceEvaluator {
public:
    // XP2 declaration 0x20877b0
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic *);
    // XP2 declaration 0x2087800
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x2087810
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool);
    // XP2 declaration 0x2092ed0
    static void PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &);
    // XP2 declaration 0x20879d0
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x2092ee0
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction);
};

} // namespace GameCore::AI

namespace GameCore::AI { class Diplomatic; }
namespace GameCore::Player { class Instance; }

namespace GameCore::AI {

class RequestAssistanceEvaluator {
public:
    // XP2 declaration 0x208b1d0
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x208b2e0
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo);
    // XP2 declaration 0x208b3d0
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool);
    // XP2 declaration 0x2092320
    static void PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &);
    // XP2 declaration 0x208b420
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x2092330
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction);
};

} // namespace GameCore::AI

namespace GameCore::AI { class Diplomatic; }
namespace GameCore::Player { class Instance; }

namespace GameCore::AI {

class SurpriseWarEvaluator {
public:
    // XP2 declaration 0x20925f0
    static GameCore::FixedPoint Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *, GameCore::WarTypes warType);
    // XP2 declaration 0x208b840
    static GameCore::FixedPoint Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo, GameCore::WarTypes warType);
    // XP2 declaration 0x208b9c0
    static bool IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool isPrepped, GameCore::WarTypes warType);
    // XP2 declaration 0x208ba50
    static void PrepareAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent);
    // XP2 declaration 0x208bb80
    static void TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent, GameCore::WarTypes warType);
    // XP2 declaration 0x20924b0
    static GameCore::FixedPoint EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, uint & secondData, GameCore::AI::DealDirection direction);
};

// Linux XP2 RVA 0x20925f0
inline GameCore::FixedPoint SurpriseWarEvaluator::Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *, GameCore::WarTypes) {
    return 0;
}

} // namespace GameCore::AI

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction_XP1.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.parts/Alliance.inl"

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetWarState.h"
namespace GameCore::AI {
inline void DeclareWarEvaluator::TakeAction(
    GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & opponent,
    GameCore::WarTypes warType) {
    GameCore::Diplomacy::Manager::SendAction(
        GameCore::Diplomacy::Action::SetWarState::Create(
            owner.GetID(), opponent.GetID(), warType, false));
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint DeclareWarEvaluator::Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *, GameCore::WarTypes) {
    return 0;
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint DeclareWarEvaluator::EvaluateDeal(
    const GameCore::Player::Instance &, const GameCore::Player::Instance &, int &, uint &,
    GameCore::AI::DealDirection) {
    return 0;
}
}

namespace GameCore::AI {
inline void SurpriseWarEvaluator::TakeAction(
    GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & opponent,
    GameCore::WarTypes) {
    GameCore::Diplomacy::Manager::SendAction(
        GameCore::Diplomacy::Action::SetWarState::Create(
            owner.GetID(), opponent.GetID(),
            GameCore::WarTypes::SURPRISE_WAR, false));
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint SurpriseWarEvaluator::EvaluateDeal(
    const GameCore::Player::Instance &, const GameCore::Player::Instance &, int &, uint &,
    GameCore::AI::DealDirection) {
    return 0;
}
}

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.parts/Alliance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction_XP1.parts/DiplomaticAction_XP1.auto.inl"

namespace GameCore::AI {
inline GameCore::FixedPoint DefaultDiplomaticActionEvaluator::Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    return FixedPoint{10};
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint DefaultDiplomaticActionEvaluator::Desirability(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    return FixedPoint{0};
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint DefaultDiplomaticActionEvaluator::EvaluateDeal(
    const GameCore::Player::Instance &,
    const GameCore::Player::Instance &,
    int &,
    unsigned int &,
    GameCore::AI::DealDirection) {
    return FixedPoint{0};
}
}
namespace GameCore::AI {
inline void DefaultDiplomaticActionEvaluator::PrepareAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}
}
namespace GameCore::AI {
inline void DefaultDiplomaticActionEvaluator::TakeAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}
}

namespace GameCore::AI {
inline GameCore::FixedPoint GrantInfluenceEvaluator::Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    return 0;
}
}
namespace GameCore::AI {
inline void GrantInfluenceEvaluator::PrepareAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}
}
namespace GameCore::AI {
inline GameCore::FixedPoint GrantInfluenceEvaluator::EvaluateDeal(
    const GameCore::Player::Instance &, const GameCore::Player::Instance &, int &, uint &,
    GameCore::AI::DealDirection) {
    return 0;
}
}

namespace GameCore::AI {
inline GameCore::FixedPoint JointWarEvaluator::Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    return 0;
}
}
namespace GameCore::AI {
inline void JointWarEvaluator::PrepareAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}
}
namespace GameCore::AI {
inline void JointWarEvaluator::TakeAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}
}

namespace GameCore::AI {
inline GameCore::FixedPoint KeepPromiseDontConvertEvaluator::Desirability(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    return FixedPoint{0};
}
}
namespace GameCore::AI {
inline void KeepPromiseDontConvertEvaluator::PrepareAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}
}
namespace GameCore::AI {
inline void KeepPromiseDontConvertEvaluator::TakeAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}
}
namespace GameCore::AI {
inline GameCore::FixedPoint KeepPromiseDontConvertEvaluator::EvaluateDeal(
    const GameCore::Player::Instance &, const GameCore::Player::Instance &, int &, uint &,
    GameCore::AI::DealDirection) {
    return 0;
}
}

namespace GameCore::AI {
inline GameCore::FixedPoint KeepPromiseDontDigArtifactsEvaluator::Desirability(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    return FixedPoint{0};
}
}
namespace GameCore::AI {
inline void KeepPromiseDontDigArtifactsEvaluator::PrepareAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}
}
namespace GameCore::AI {
inline void KeepPromiseDontDigArtifactsEvaluator::TakeAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}
}
namespace GameCore::AI {
inline GameCore::FixedPoint KeepPromiseDontDigArtifactsEvaluator::EvaluateDeal(
    const GameCore::Player::Instance &, const GameCore::Player::Instance &, int &, uint &,
    GameCore::AI::DealDirection) {
    return 0;
}
}

namespace GameCore::AI {
inline GameCore::FixedPoint KeepPromiseDontSettleTooNearEvaluator::Desirability(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    return FixedPoint{0};
}
}
namespace GameCore::AI {
inline void KeepPromiseDontSettleTooNearEvaluator::PrepareAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}
}
namespace GameCore::AI {
inline void KeepPromiseDontSettleTooNearEvaluator::TakeAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}
}
namespace GameCore::AI {
inline GameCore::FixedPoint KeepPromiseDontSettleTooNearEvaluator::EvaluateDeal(
    const GameCore::Player::Instance &, const GameCore::Player::Instance &, int &, uint &,
    GameCore::AI::DealDirection) {
    return 0;
}
}

namespace GameCore::AI {
inline GameCore::FixedPoint KeepPromiseDontSpyEvaluator::Desirability(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    return FixedPoint{0};
}
}
namespace GameCore::AI {
inline void KeepPromiseDontSpyEvaluator::PrepareAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}
}
namespace GameCore::AI {
inline void KeepPromiseDontSpyEvaluator::TakeAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}
}
namespace GameCore::AI {
inline GameCore::FixedPoint KeepPromiseDontSpyEvaluator::EvaluateDeal(
    const GameCore::Player::Instance &, const GameCore::Player::Instance &, int &, uint &,
    GameCore::AI::DealDirection) {
    return 0;
}
}

namespace GameCore::AI {
inline GameCore::FixedPoint MinorCivWarEvaluator::Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    return 0;
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint MinorCivWarEvaluator::EvaluateDeal(
    const GameCore::Player::Instance &, const GameCore::Player::Instance &, int &, uint &,
    GameCore::AI::DealDirection) {
    return 0;
}
}

#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.inl"
namespace GameCore::AI {
inline bool ProposeAllianceEvaluator::IsReady(const Player::Instance &,
                                       const Player::Instance &,
                                       bool,
                                       AllianceTypes) {
    return false;
}
}
namespace GameCore::AI {
inline void ProposeAllianceEvaluator::PrepareAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}
}
namespace GameCore::AI {
inline GameCore::FixedPoint ProposeAllianceEvaluator::EvaluateDeal(
    const GameCore::Player::Instance &, const GameCore::Player::Instance &, int &, uint &,
    GameCore::AI::DealDirection) {
    return 0;
}
}

#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
namespace GameCore::AI {
inline GameCore::FixedPoint ProposeDealEvaluator::EvaluateDeal(
    const GameCore::Player::Instance &,
    const GameCore::Player::Instance &,
    int &,
    unsigned int &,
    GameCore::AI::DealDirection) {
    return FixedPoint(0);
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint ProposeDealEvaluator::Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    return FixedPoint(0);
}
}
namespace GameCore::AI {
inline void ProposeDealEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {}
}

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
namespace GameCore::AI {
inline void ProposePeaceEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {}
}
namespace GameCore::AI {
inline GameCore::FixedPoint ProposePeaceEvaluator::EvaluateDeal(const GameCore::Player::Instance &, const GameCore::Player::Instance &, int &, unsigned int &, GameCore::AI::DealDirection) {
    return FixedPoint(0);
}
}

namespace GameCore::AI {
inline void RequestAssistanceEvaluator::PrepareAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}
}
namespace GameCore::AI {
inline void RequestAssistanceEvaluator::TakeAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}
}
namespace GameCore::AI {
inline GameCore::FixedPoint RequestAssistanceEvaluator::EvaluateDeal(
    const GameCore::Player::Instance &, const GameCore::Player::Instance &, int &, uint &,
    GameCore::AI::DealDirection) {
    return 0;
}
}

namespace GameCore::AI {
inline GameCore::FixedPoint ThirdPartyWarEvaluator::Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    return 0;
}
}
namespace GameCore::AI {
inline void ThirdPartyWarEvaluator::PrepareAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}
}
namespace GameCore::AI {
inline void ThirdPartyWarEvaluator::TakeAction(
    GameCore::Player::Instance &, const GameCore::Player::Instance &) {}
}

#include "Reconstruction/inc/GameCore/AI/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_DealTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.parts/Agreements.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyDeal.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/GameValues.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/PlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/MapAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/PlayerID.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/WarKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.parts/Agreements.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.auto.inl"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Session.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeDeal.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeDemand.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_DiplomacySession.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelations.auto.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.parts/SecretSociety.auto.inl"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.parts/City.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourcesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityBuild.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityEvaluationJob.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/BeliefYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/ReligionBuildingYieldModifier.auto.inl"

namespace Serialization {

// Linux XP2 RVA 0x2083de0
OStream& operator<<(OStream& stream, const GameCore::AI::DiplomaticActionHandler& value) {
    const int version = 5;
    stream << version;
    EnumToStream(stream, value.m_owner);
    EnumToStream(stream, value.m_opponent);
    if (value.m_owner != GameCore::PlayerTypes::NO_PLAYER && value.m_opponent != GameCore::PlayerTypes::NO_PLAYER) {
        WriteIndexHashArray(stream, value.m_desirability.data(), GameCore::Definitions::GetDiplomaticActionDefinitions());
        WriteIndexHashArray(stream, value.m_cost.data(), GameCore::Definitions::GetDiplomaticActionDefinitions());
    }
    stream << value.m_allianceValue;
    stream << value.m_warValue;
    stream << value.m_warValuePenalties;
    stream << value.m_isInitialized;
    return stream;
}

// Linux XP2 RVA 0x2083eb0
IStream& operator>>(IStream& stream, GameCore::AI::DiplomaticActionHandler& value) {
    int version;
    stream >> version;
    value.m_isInitialized = false;
    EnumFromStream(stream, value.m_owner);
    EnumFromStream(stream, value.m_opponent);
    if (value.m_owner != GameCore::PlayerTypes::NO_PLAYER && value.m_opponent != GameCore::PlayerTypes::NO_PLAYER) {
        value.Initialize(value.m_owner, value.m_opponent);
        ReadIndexHashArrayVersioned(stream, value.m_desirability.data(),
                                    GameCore::Definitions::GetDiplomaticActionDefinitions(), version, 2,
                                    GameCore::FixedPoint(0));
        ReadIndexHashArrayVersioned(stream, value.m_cost.data(),
                                    GameCore::Definitions::GetDiplomaticActionDefinitions(), version, 2,
                                    GameCore::FixedPoint(0));
    }
    if (version <= 1) {
        value.m_desirability.resize(GameCore::Definitions::GetDiplomaticActionDefinitions().GetCount());
        stream >> value.m_desirability;
        value.m_cost.resize(GameCore::Definitions::GetDiplomaticActionDefinitions().GetCount());
        stream >> value.m_cost;
    }
    ReadVersioned(stream, value.m_allianceValue, version, 5, GameCore::FixedPoint(0));
    ReadVersioned(stream, value.m_warValue, version, 4, GameCore::FixedPoint(0));
    ReadVersioned(stream, value.m_warValuePenalties, version, 4, GameCore::FixedPoint(0));
    ReadVersioned(stream, value.m_isInitialized, version, 3,
                  value.m_owner != GameCore::PlayerTypes::NO_PLAYER && value.m_opponent != GameCore::PlayerTypes::NO_PLAYER);
    return stream;
}

} // namespace Serialization

namespace GameCore::AI {

extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_FORMAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_HOLY_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_WAR_MINOR_CIV;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR;

// Linux XP2 RVA 0x20840e0
void DiplomaticActionHandler::Initialize(GameCore::PlayerTypes owner, GameCore::PlayerTypes opponent) {
    m_evaluators = &Context::Globals::GetGame()->GetGlobalAi().GetDiplomaticActionEvaluators();
    m_owner = owner;
    m_opponent = opponent;
    if (!m_isInitialized) {
        m_desirability.assign(Definitions::GetDiplomaticActionDefinitions().GetCount(), FixedPoint{0});
        m_cost.assign(Definitions::GetDiplomaticActionDefinitions().GetCount(), FixedPoint{1000});
    }
    m_desirabilityEvaluators.resize(Definitions::GetDiplomaticActionDefinitions().GetCount());
    for (unsigned i = 0; i < Definitions::GetDiplomaticActionDefinitions().GetCount(); ++i)
        m_desirabilityEvaluators[i].Initialize(this, static_cast<DiplomaticActions>(i));
    m_isInitialized = true;
}

// Linux XP2 RVA 0x20858e0
DiplomaticActionHandler::DiplomaticActionHandler(GameCore::AI::DiplomaticActionHandler && rhs)
    : m_isInitialized(false),
      m_evaluators(nullptr),
      m_owner(static_cast<PlayerTypes>(-1)),
      m_opponent(static_cast<PlayerTypes>(-1)),
      m_allianceValue(0),
      m_warValue(0),
      m_warValuePenalties(0) {
    *this = std::move(rhs);
}

// Linux XP2 RVA 0x2085aa0
void DiplomaticActionHandler::DesirabilityEvaluator::Initialize(GameCore::AI::DiplomaticActionHandler * parent, GameCore::AI::DiplomaticActions action) {
    m_parent = parent;
    m_action = action;
}

// Linux XP2 RVA 0x2085ab0
void DiplomaticActionHandler::Uninitialize() {
    m_isInitialized = false;
    m_evaluators = nullptr;
    m_owner = m_opponent = static_cast<PlayerTypes>(-1);
    m_desirabilityEvaluators.clear();
}

// Linux XP2 RVA 0x2085cc0
void DiplomaticActionHandler::ChangeDesirability(DiplomaticActions action, FixedPoint value) {
    const int index = static_cast<int>(action);
    const int size = static_cast<int>(m_desirability.size());
    if (index >= 0 && size > index)
        m_desirability[static_cast<unsigned>(index)] += value;

    if (action != INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR) return;
    ChangeDesirability(INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR, value);
    ChangeDesirability(INDEX_DIPLOACTION_DECLARE_FORMAL_WAR, value);
    ChangeDesirability(INDEX_DIPLOACTION_DECLARE_HOLY_WAR, value);
    ChangeDesirability(INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR, value);
    ChangeDesirability(INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR, value);
    ChangeDesirability(INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR, value);
    ChangeDesirability(INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR, value);
    ChangeDesirability(INDEX_DIPLOACTION_DECLARE_WAR_MINOR_CIV, value);
    ChangeDesirability(INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR, value);
    ChangeDesirability(INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION, value);
    ChangeDesirability(INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR, value);
}

// Linux XP2 RVA 0x2085ec0
void DiplomaticActionHandler::ChangeCost(DiplomaticActions action, FixedPoint value) {
    const int index = static_cast<int>(action);
    const int size = static_cast<int>(m_cost.size());
    if (index >= 0 && size > index)
        m_cost[static_cast<unsigned>(index)] += value;

    if (action != INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR) return;
    ChangeCost(INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR, value);
    ChangeCost(INDEX_DIPLOACTION_DECLARE_FORMAL_WAR, value);
    ChangeCost(INDEX_DIPLOACTION_DECLARE_HOLY_WAR, value);
    ChangeCost(INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR, value);
    ChangeCost(INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR, value);
    ChangeCost(INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR, value);
    ChangeCost(INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR, value);
    ChangeCost(INDEX_DIPLOACTION_DECLARE_WAR_MINOR_CIV, value);
    ChangeCost(INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR, value);
    ChangeCost(INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION, value);
    ChangeCost(INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR, value);
}

// Linux XP2 RVA 0x2085ad0
void DiplomaticActionHandler::Execute(const uint32 nThreadID) {
    if (m_owner == static_cast<PlayerTypes>(-1) || m_opponent == static_cast<PlayerTypes>(-1)) return;

    const auto& owner = Context::Globals::GetPlayer(m_owner);
    m_allianceValue = ValueManager::AllianceValue(
        owner.GetGrandStrategicAI().GetPlayerDiscount(), 0, owner, m_opponent);
    m_warValue = ValueManager::WarValue(
        owner.GetGrandStrategicAI().GetPlayerDiscount(), 0, owner, m_opponent);
    m_warValuePenalties = ValueManager::WarCost(
        owner.GetGrandStrategicAI().GetPlayerDiscount(), 0, owner, m_opponent);
    for (auto& evaluator : m_desirabilityEvaluators) evaluator.Evaluate();
}

// Linux XP2 RVA 0x20860c0
GameCore::FixedPoint DiplomaticActionHandler::Desirability(
    GameCore::AI::DiplomaticActions action, int * dealInfo, uint * secondParam,
    GameCore::AI::DealDirection direction) const {
    if (!IsInitialized()) return GameCore::FixedPoint{0};
    if (!m_evaluators->MustReevaluate(action) && action != static_cast<DiplomaticActions>(-1))
        return m_desirability[unsigned(action)];

    const auto& owner = Context::Globals::GetPlayer(m_owner);
    const auto& opponent = Context::Globals::GetPlayer(m_opponent);
    int dummyVal = -1;
    if (!dealInfo) dealInfo = &dummyVal;
    uint otherDummy = ~uint{0};
    if (!secondParam) secondParam = &otherDummy;
    return m_evaluators->EvaluateDeal(action, owner, opponent, *dealInfo, *secondParam, direction);
}

// Linux XP2 RVA 0x20861a0
GameCore::FixedPoint DiplomaticActionHandler::Cost(
    GameCore::AI::DiplomaticActions action, int * dealInfo, uint * secondParam,
    GameCore::AI::DealDirection direction) const {
    if (!IsInitialized()) return GameCore::FixedPoint{0};
    if (!m_evaluators->MustReevaluate(action) && action != static_cast<DiplomaticActions>(-1))
        return m_cost[unsigned(action)];

    const auto& owner = Context::Globals::GetPlayer(m_owner);
    const auto& opponent = Context::Globals::GetPlayer(m_opponent);
    int dummyVal = -1;
    if (!dealInfo) dealInfo = &dummyVal;
    uint otherDummy = ~uint{0};
    if (!secondParam) secondParam = &otherDummy;
    return m_evaluators->EvaluateDeal(action, owner, opponent, *dealInfo, *secondParam, direction);
}

// Linux XP2 RVA 0x2086280
bool DiplomaticActionHandler::IsReady(GameCore::AI::DiplomaticActions action, bool isPrepped) const {
    if (!IsInitialized()) return false;
    const auto& owner = Context::Globals::GetPlayer(m_owner);
    const auto& opponent = Context::Globals::GetPlayer(m_opponent);
    if (owner.GetDiplomaticAI().GetPartnerActionClosed(m_opponent, action)) return false;
    return m_evaluators->IsReady(action, owner, opponent, isPrepped);
}

// Linux XP2 RVA 0x20862f0
void DiplomaticActionHandler::PrepareForAction(GameCore::AI::DiplomaticActions action) {
    if (!IsInitialized()) return;
    auto& owner = Context::Globals::GetPlayer(m_owner);
    const auto& opponent = Context::Globals::GetPlayer(m_opponent);
    m_evaluators->PrepareForAction(action, owner, opponent);
}

// Linux XP2 RVA 0x2086330
void DiplomaticActionHandler::TakeAction(GameCore::AI::DiplomaticActions action) {
    if (!IsInitialized()) return;
    auto& owner = Context::Globals::GetPlayer(m_owner);
    const auto& opponent = Context::Globals::GetPlayer(m_opponent);
    m_evaluators->TakeAction(action, owner, opponent);
}

// Linux XP2 RVA 0x2086370
DiplomaticActionHandler::DesirabilityEvaluator::DesirabilityEvaluator() {
    m_parent = nullptr;
    m_action = static_cast<DiplomaticActions>(-1);
}

// Linux XP2 RVA 0x2085c00
void DiplomaticActionHandler::DesirabilityEvaluator::Evaluate() {
    const auto& owner = Context::Globals::GetPlayer(m_parent->m_owner);
    const auto& opponent = Context::Globals::GetPlayer(m_parent->m_opponent);
    const auto& ownerDiplomacy = owner.GetDiplomaticAI();
    m_parent->m_cost[unsigned(m_action)] =
        m_parent->m_evaluators->Cost(m_action, owner, opponent, &ownerDiplomacy);
    m_parent->m_desirability[unsigned(m_action)] =
        m_parent->m_evaluators->Desirability(m_action, owner, opponent, &ownerDiplomacy);
}

// Linux XP2 RVA 0x2085990
GameCore::AI::DiplomaticActionHandler & DiplomaticActionHandler::operator=(GameCore::AI::DiplomaticActionHandler && rhs) {
    std::swap(m_isInitialized, rhs.m_isInitialized);
    std::swap(m_evaluators, rhs.m_evaluators);
    std::swap(m_owner, rhs.m_owner);
    std::swap(m_opponent, rhs.m_opponent);
    std::swap(m_allianceValue, rhs.m_allianceValue);
    std::swap(m_warValue, rhs.m_warValue);
    std::swap(m_warValuePenalties, rhs.m_warValuePenalties);
    eastl::swap(m_desirabilityEvaluators, rhs.m_desirabilityEvaluators);
    eastl::swap(m_desirability, rhs.m_desirability);
    eastl::swap(m_cost, rhs.m_cost);
    return *this;
}

DiplomaticActionHandler::~DiplomaticActionHandler() = default;
}

namespace Serialization {

// Linux XP2 RVA 0x20841f0
OStream& operator<<(OStream& stream, const GameCore::AI::ActionEvalVector& value) {
    const int version = 2;
    stream << version;
    stream << value.m_actions;
    stream << value.m_isUpdated;
    return stream;
}

// Linux XP2 RVA 0x2084240
IStream& operator>>(IStream& stream, GameCore::AI::ActionEvalVector& value) {
    int version;
    stream >> version;
    stream >> value.m_actions;
    ReadVersioned(stream, value.m_isUpdated, version, 2, false);
    return stream;
}

} // namespace Serialization

namespace GameCore::AI {

// Linux XP2 RVA 0x2084330
AutoVariableString DiplomaticActionHandler::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text.sprintf("Diplo Actions %i to %i, Init=%i, Alliance=%3.2f, War=%3.2f, War Penalty=%3.2f, Desired=",
        m_owner, m_opponent, m_isInitialized, m_allianceValue.AsFloat(), m_warValue.AsFloat(),
        m_warValuePenalties.AsFloat());
    text << m_desirability;
    text.append(", Cost=");
    text << m_cost;
    return text;
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x20842e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::DiplomaticActionHandler & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20863d0
void ActionEvalVector::Initialize(int numPlayers) {
    m_actions.resize(numPlayers);
}

// Linux XP2 RVA 0x20863e0
void ActionEvalVector::Execute(const uint32 nThreadID) {
    [[maybe_unused]] auto& globalAi = Context::Globals::GetGame()->GetGlobalAi();
    for (auto& actionEval : m_actions) {
        if (actionEval.m_owner != PlayerTypes::NO_PLAYER && actionEval.m_opponent != PlayerTypes::NO_PLAYER)
            actionEval.Execute(nThreadID);
    }
    m_isUpdated = true;
}

// Linux XP2 RVA 0x2086380
ActionEvalVector::ActionEvalVector() : m_isUpdated(false) {}

} // namespace GameCore::AI

// Linux XP2 RVA 0x2084410
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::ActionEvalVector & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore {
extern YieldTypes YIELD_GOLD;
}

namespace GameCore::AI::DiploActions {

// Linux XP2 RVA 0x20844d0
GameCore::FixedPoint GetActionCost(const GameCore::Player::Instance & a,
                                  const GameCore::Player::Instance & b,
                                  const GameCore::AI::Diplomatic * diplo,
                                  GameCore::AI::DiplomaticActions action) {
    FixedPoint cost{0};
    const int stateIndex = diplo->GetDiplomaticStateIndex(static_cast<PlayerTypes>(b.GetID()));
    if (stateIndex < 0) return FixedPoint{10000};

    auto actionFavorability = diplo->GetActionDesirability(action);
    if (actionFavorability == DiplomaticPreference::NEUTRAL)
        actionFavorability = diplo->GetPartnerActionPreference(static_cast<PlayerTypes>(b.GetID()), action);
    const auto & stateDef = Definitions::GetDiplomaticStateDefinitions().At(
        static_cast<unsigned>(stateIndex));
    for (const auto * const & stateAction : stateDef->GetValidActions()) {
        if (!stateAction || !stateAction->GetDiplomaticActionReference()) continue;
        if (stateAction->GetDiplomaticActionReference()->GetCollectionIndex() !=
            static_cast<unsigned>(action))
            continue;

        cost = stateAction->GetCost();
        if (actionFavorability == DiplomaticPreference::FAVORED) {
            FixedPoint zero{0};
            cost = zero < cost ? zero : cost;
        } else if (actionFavorability == DiplomaticPreference::DISFAVORED) {
            FixedPoint zero{0};
            cost = cost < zero ? zero : cost;
        }
        auto payment = ValueManager::NormalizeYields(
            FixedPoint{Rules::Economic::Get().GetDiplomaticActionCost(
                stateAction->GetDiplomaticActionReference()->GetDiplomaticActionTypeHash())},
            YIELD_GOLD, &a);
        if (actionFavorability == DiplomaticPreference::DISFAVORED) {
            FixedPoint zero{0};
            payment = payment < zero ? zero : payment;
        } else if (actionFavorability == DiplomaticPreference::FAVORED) {
            FixedPoint zero{0};
            payment = zero < payment ? zero : payment;
        }
        cost -= payment;
    }
    return cost;
}

// Linux XP2 RVA 0x2084750
GameCore::FixedPoint GetActionWorth(const GameCore::Player::Instance & a,
                                   const GameCore::Player::Instance & b,
                                   const GameCore::AI::Diplomatic * diplo,
                                   GameCore::AI::DiplomaticActions action) {
    FixedPoint worth{0};
    const int stateIndex = diplo->GetDiplomaticStateIndex(static_cast<PlayerTypes>(b.GetID()));
    if (stateIndex < 0) return FixedPoint{10000};

    auto actionFavorability = diplo->GetActionDesirability(action);
    if (actionFavorability == DiplomaticPreference::NEUTRAL)
        actionFavorability = diplo->GetPartnerActionPreference(static_cast<PlayerTypes>(b.GetID()), action);
    const auto & stateDef = Definitions::GetDiplomaticStateDefinitions().At(
        static_cast<unsigned>(stateIndex));
    for (const auto * const & stateAction : stateDef->GetValidActions()) {
        if (!stateAction || !stateAction->GetDiplomaticActionReference()) continue;
        if (stateAction->GetDiplomaticActionReference()->GetCollectionIndex() !=
            static_cast<unsigned>(action))
            continue;

        worth = stateAction->GetWorth();
        if (actionFavorability == DiplomaticPreference::FAVORED) {
            FixedPoint zero{0};
            worth = worth < zero ? zero : worth;
        } else if (actionFavorability == DiplomaticPreference::DISFAVORED) {
            FixedPoint zero{0};
            worth = zero < worth ? zero : worth;
        }
        auto payment = ValueManager::NormalizeYields(
            FixedPoint{Rules::Economic::Get().GetDiplomaticActionCost(
                stateAction->GetDiplomaticActionReference()->GetDiplomaticActionTypeHash())},
            YIELD_GOLD, &a);
        if (actionFavorability == DiplomaticPreference::FAVORED) {
            FixedPoint zero{0};
            payment = zero < payment ? zero : payment;
        } else if (actionFavorability == DiplomaticPreference::DISFAVORED) {
            FixedPoint zero{0};
            payment = payment < zero ? zero : payment;
        }
        worth -= payment;
    }
    worth += diplo->GetPartnerActionWorth(static_cast<PlayerTypes>(b.GetID()), action);
    return worth;
}

} // namespace GameCore::AI::DiploActions

namespace GameCore::AI {
extern DiplomaticActions INDEX_DIPLOACTION_RESEARCH_AGREEMENT;
extern DiplomaticActions INDEX_DIPLOACTION_DEFENSIVE_PACT;
extern DiplomaticActions INDEX_DIPLOACTION_ALLIANCE;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_FRIENDSHIP;
extern DiplomaticActions INDEX_DIPLOACTION_DEMAND_TRIBUTE;
extern DiplomaticActions INDEX_DIPLOACTION_DIPLOMATIC_DELEGATION;
extern DiplomaticActions INDEX_DIPLOACTION_KEEP_PROMISE_DONT_CONVERT;
extern DiplomaticActions INDEX_DIPLOACTION_KEEP_PROMISE_DONT_DIG_ARTIFACTS;
extern DiplomaticActions INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SETTLE_TOO_NEAR;
extern DiplomaticActions INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SPY;
extern DiplomaticActions INDEX_DIPLOACTION_OPEN_BORDERS;
extern DiplomaticActions INDEX_DIPLOACTION_RESIDENT_EMBASSY;
extern DiplomaticActions INDEX_DIPLOACTION_THIRD_PARTY_WAR;

bool ms_bForceDelegationWithHuman = false;
bool ms_bForceDelegationWithAI = false;

// Linux XP2 RVA 0x2086450
GameCore::FixedPoint DeclareFriendEvaluator::Cost(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    if (diplo->IsMajorThreat(static_cast<GameCore::PlayerTypes>(other.GetID())))
        return -ValueManager::INVALID_PV;

    const auto & action = INDEX_DIPLOACTION_DECLARE_FRIENDSHIP;
    GameCore::FixedPoint cost = DiploActions::GetActionCost(owner, other, diplo, action);
    cost -= DiploActions::GetThreatValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MODERATE, false);
    cost -= DiploActions::GetTrustValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MODERATE, true);
    cost -= GameCore::FixedPoint(
        diplo->WantsToBefriend(static_cast<GameCore::PlayerTypes>(other.GetID())) ? 20 : 0);

    if (owner.GetMilitaryAI().HasOperationAgainst(
            static_cast<GameCore::PlayerTypes>(other.GetID()), false, 0,
            GameCore::AI::Operation::OP_NO_POSITION))
        cost += GameCore::FixedPoint(30);

    for (const GameCore::PlayerTypes & majorCivId :
         GameCore::Player::Manager::GetInstance().GetAliveMajorIDs()) {
        if (owner.GetDiplomacy().IsAtWarWith(majorCivId))
            cost -= GameCore::FixedPoint(5);
    }
    return cost;
}

// Linux XP2 RVA 0x2086640
GameCore::FixedPoint DeclareFriendEvaluator::Desirability(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    if (diplo->IsMajorThreat(static_cast<GameCore::PlayerTypes>(other.GetID())))
        return GameCore::FixedPoint(0);

    const auto & action = INDEX_DIPLOACTION_DECLARE_FRIENDSHIP;
    GameCore::FixedPoint worth = DiploActions::GetActionWorth(owner, other, diplo, action);
    worth += DiploActions::GetThreatValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MODERATE, false);
    worth += DiploActions::GetTrustValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MODERATE, true);
    worth += GameCore::FixedPoint(
        diplo->WantsToBefriend(static_cast<GameCore::PlayerTypes>(other.GetID())) ? 20 : 0);

    for (const GameCore::PlayerTypes & majorCivId :
         GameCore::Player::Manager::GetInstance().GetAliveMajorIDs()) {
        if (owner.GetDiplomacy().IsAtWarWith(majorCivId))
            worth += GameCore::FixedPoint(20);
    }
    return worth;
}

// Linux XP2 RVA 0x2087ed0
GameCore::FixedPoint DemandTributeEvaluator::Cost(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    const auto & action = INDEX_DIPLOACTION_DEMAND_TRIBUTE;
    GameCore::FixedPoint cost = DiploActions::GetActionCost(
        owner, other, diplo, action);
    cost -= DiploActions::GetThreatValue(
        owner, other, diplo, action,
        DiploActions::ActionScaling::MODERATE, true);
    return cost;
}

// Linux XP2 RVA 0x2087f40
GameCore::FixedPoint DemandTributeEvaluator::Desirability(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    const auto & action = INDEX_DIPLOACTION_DEMAND_TRIBUTE;
    GameCore::FixedPoint worth = DiploActions::GetActionWorth(
        owner, other, diplo, action);
    worth += GameCore::FixedPoint{
        diplo->WantsToBefriend(static_cast<GameCore::PlayerTypes>(other.GetID())) ? -10 : 0};

    if (owner.GetStats().GetMilitaryStrength(
        static_cast<GameCore::DomainTypes>(-1), true) <= 2 * other.GetStats().GetMilitaryStrength(
        static_cast<GameCore::DomainTypes>(-1), true)) {
        if (owner.GetEra() == other.GetEra()) return worth;
        if (GameCore::Definitions::GetEraDefinitions()
                .At(static_cast<unsigned int>(owner.GetEra()))
                ->GetChronologyIndex() <=
            GameCore::Definitions::GetEraDefinitions()
                .At(static_cast<unsigned int>(other.GetEra()))
                ->GetChronologyIndex())
            return worth;
    }
    worth += GameCore::FixedPoint{20} - DiploActions::GetThreatValue(
        owner, other, diplo, action,
        DiploActions::ActionScaling::MODERATE, true);
    return worth;
}

// Linux XP2 RVA 0x20881d0
GameCore::FixedPoint DiplomaticDelegationEvaluator::Cost(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    FixedPoint cost = DiploActions::GetActionCost(
        owner, other, diplo, INDEX_DIPLOACTION_DIPLOMATIC_DELEGATION);
    cost -= DiploActions::GetThreatValue(
        owner, other, diplo, INDEX_DIPLOACTION_DIPLOMATIC_DELEGATION,
        DiploActions::ActionScaling::MINOR, true);
    return cost;
}

// Linux XP2 RVA 0x2088230
GameCore::FixedPoint DiplomaticDelegationEvaluator::Desirability(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    FixedPoint worth = DiploActions::GetActionWorth(
        owner, other, diplo, INDEX_DIPLOACTION_DIPLOMATIC_DELEGATION);
    worth += DiploActions::GetThreatValue(
        owner, other, diplo, INDEX_DIPLOACTION_DIPLOMATIC_DELEGATION,
        DiploActions::ActionScaling::MINOR, true);

    if (ms_bForceDelegationWithHuman && !owner.IsHuman() && other.IsHuman())
        return std::max(FixedPoint{20}, worth + FixedPoint{20});
    if (ms_bForceDelegationWithAI && !owner.IsHuman() && !other.IsHuman())
        return std::max(FixedPoint{20}, worth + FixedPoint{20});

    worth += FixedPoint{diplo->WantsToBefriend(other.GetID()) ? 20 : 0};
    return worth;
}

// Linux XP2 RVA 0x20885b0
GameCore::FixedPoint DiplomaticEmbassyEvaluator::Cost(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    FixedPoint cost = DiploActions::GetActionCost(
        owner, other, diplo, INDEX_DIPLOACTION_RESIDENT_EMBASSY);
    cost -= DiploActions::GetThreatValue(
        owner, other, diplo, INDEX_DIPLOACTION_RESIDENT_EMBASSY,
        DiploActions::ActionScaling::MINOR, true);
    return cost;
}

// Linux XP2 RVA 0x2088610
GameCore::FixedPoint DiplomaticEmbassyEvaluator::Desirability(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    FixedPoint worth = DiploActions::GetActionWorth(
        owner, other, diplo, INDEX_DIPLOACTION_RESIDENT_EMBASSY);
    worth += DiploActions::GetThreatValue(
        owner, other, diplo, INDEX_DIPLOACTION_RESIDENT_EMBASSY,
        DiploActions::ActionScaling::MINOR, true);

    if (ms_bForceDelegationWithHuman && !owner.IsHuman() && other.IsHuman())
        return std::max(FixedPoint{20}, worth + FixedPoint{20});
    if (ms_bForceDelegationWithAI && !owner.IsHuman() && !other.IsHuman())
        return std::max(FixedPoint{20}, worth + FixedPoint{20});

    worth += FixedPoint{diplo->WantsToBefriend(other.GetID()) ? 20 : 0};
    return worth;
}

// Linux XP2 RVA 0x2089720
GameCore::FixedPoint MakeAllianceEvaluator::Cost(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    if (diplo->IsMajorThreat(static_cast<GameCore::PlayerTypes>(other.GetID())))
        return -ValueManager::INVALID_PV;

    const auto & action = INDEX_DIPLOACTION_ALLIANCE;
    GameCore::FixedPoint cost = DiploActions::GetActionCost(owner, other, diplo, action);
    cost -= DiploActions::GetTrustValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MODERATE, true);

    const int bestThreat = std::min(
        diplo->GetThreatRanking(static_cast<GameCore::PlayerTypes>(owner.GetID())), diplo->GetThreatRanking(static_cast<GameCore::PlayerTypes>(other.GetID())));
    cost -= GameCore::FixedPoint{5 * (diplo->GetNumMajorsMet() + 1 - bestThreat)};
    return cost;
}

// Linux XP2 RVA 0x2089830
GameCore::FixedPoint MakeAllianceEvaluator::Desirability(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    if (diplo->IsMajorThreat(static_cast<GameCore::PlayerTypes>(other.GetID())))
        return GameCore::FixedPoint{0};

    GameCore::FixedPoint worth = DiploActions::GetActionWorth(owner, other, diplo, INDEX_DIPLOACTION_ALLIANCE);
    worth += DiploActions::GetTrustValue(
        owner, other, diplo, INDEX_DIPLOACTION_ALLIANCE, DiploActions::ActionScaling::MODERATE, true);

    int bestThreat = std::min(
        diplo->GetThreatRanking(static_cast<GameCore::PlayerTypes>(owner.GetID())),
        diplo->GetThreatRanking(static_cast<GameCore::PlayerTypes>(other.GetID())));
    worth += GameCore::FixedPoint{5 * (diplo->GetNumMajorsMet() + 1 - bestThreat)};
    return worth;
}

bool ms_bForceOpenBordersWithHuman = false;

// Linux XP2 RVA 0x208a200
GameCore::FixedPoint OpenBordersEvaluator::Cost(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    GameCore::FixedPoint cost = DiploActions::GetActionCost(
        owner, other, diplo, INDEX_DIPLOACTION_OPEN_BORDERS);
    cost -= DiploActions::GetThreatValue(
        owner, other, diplo, INDEX_DIPLOACTION_OPEN_BORDERS,
        DiploActions::ActionScaling::MODERATE, false);
    cost -= DiploActions::GetTrustValue(
        owner, other, diplo, INDEX_DIPLOACTION_OPEN_BORDERS,
        DiploActions::ActionScaling::MINOR, true);
    return cost;
}

// Linux XP2 RVA 0x208a2a0
GameCore::FixedPoint OpenBordersEvaluator::Desirability(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    GameCore::FixedPoint worth = DiploActions::GetActionWorth(
        owner, other, diplo, INDEX_DIPLOACTION_OPEN_BORDERS);
    worth += DiploActions::GetThreatValue(
        owner, other, diplo, INDEX_DIPLOACTION_OPEN_BORDERS,
        DiploActions::ActionScaling::MODERATE, false);

    if (ms_bForceOpenBordersWithHuman && !owner.IsHuman() && other.IsHuman())
        return std::max(worth + GameCore::FixedPoint{20}, GameCore::FixedPoint{20});

    int minDistanceToBorders = -1;
    const auto * map = Context::Globals::GetMap();
    for (const auto & knownCity : owner.GetTargets().GetKnowledgeBase().GetKnownCities()) {
        if (knownCity.GetOwner() != static_cast<GameCore::PlayerTypes>(other.GetID())) continue;

        const GameCore::PlotCoord & loc = knownCity.GetLocation();
        for (const GameCore::City::Instance & myCity : owner.GetCities()) {
            if (minDistanceToBorders < 0 ||
                map->GetPlotDistance(loc, myCity.GetLocation()) < minDistanceToBorders) {
                minDistanceToBorders = map->GetPlotDistance(loc, myCity.GetLocation());
            }
        }
    }

    if (minDistanceToBorders > 0 && minDistanceToBorders < 40)
        worth += GameCore::FixedPoint{(40 - minDistanceToBorders) >> 1};
    if (diplo->WantsToBefriend(static_cast<GameCore::PlayerTypes>(other.GetID())))
        worth += GameCore::FixedPoint{10};
    return worth;
}

// Linux XP2 RVA 0x208a6f0
GameCore::FixedPoint ResearchAgreementEvaluator::EvaluateDeal(
    const GameCore::Player::Instance & a, const GameCore::Player::Instance & b,
    int & dealData, uint &, GameCore::AI::DealDirection direction) {
    const GameCore::TechTypes tech =
        GameCore::Definitions::GetTechnologyDefinitions().Find(static_cast<uint>(dealData))
            ? static_cast<GameCore::TechTypes>(
                  GameCore::Definitions::GetTechnologyDefinitions().Find(static_cast<uint>(dealData))->GetCollectionIndex())
            : static_cast<GameCore::TechTypes>(-1);
    if (direction == GameCore::AI::DealDirection::FROM_B_TO_A) {
        GameCore::FixedPoint cost = Cost(a, b, &a.GetDiplomaticAI());
        if (tech == static_cast<GameCore::TechTypes>(-1)) {
            cost = -GameCore::AI::ValueManager::INVALID_PV;
        } else {
            if (!a.GetTechs().CanResearch(tech)) cost += GameCore::FixedPoint(50);
        }
        return cost;
    }
    GameCore::FixedPoint desirability = Desirability(a, b, &a.GetDiplomaticAI());
    if (tech == static_cast<GameCore::TechTypes>(-1)) {
        const GameCore::TechTypes best = a.GetResearchAI().GetBestResearchAgreementTech(b.GetID());
        if (best != static_cast<GameCore::TechTypes>(-1)) {
            dealData = static_cast<int>(best);
            return desirability + GameCore::FixedPoint(a.GetTechs().CanResearch(best) ? 50 : 0);
        }
    } else {
        if (!a.GetTechs().CanResearch(tech)) desirability += GameCore::FixedPoint(50);
    }
    return desirability;
}

// Linux XP2 RVA 0x208bff0
GameCore::FixedPoint KeepPromiseDontConvertEvaluator::Cost(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    const auto & action = INDEX_DIPLOACTION_KEEP_PROMISE_DONT_CONVERT;
    GameCore::FixedPoint cost = DiploActions::GetActionCost(owner, other, diplo, action);
    cost -= DiploActions::GetThreatValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MINOR, false);
    cost -= DiploActions::GetTrustValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MAJOR, true);
    return cost;
}

// Linux XP2 RVA 0x208c0f0
GameCore::FixedPoint KeepPromiseDontDigArtifactsEvaluator::Cost(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    const auto & action = INDEX_DIPLOACTION_KEEP_PROMISE_DONT_DIG_ARTIFACTS;
    GameCore::FixedPoint cost = DiploActions::GetActionCost(owner, other, diplo, action);
    cost -= DiploActions::GetThreatValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MINOR, false);
    cost -= DiploActions::GetTrustValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MAJOR, true);
    return cost;
}

// Linux XP2 RVA 0x208c1f0
GameCore::FixedPoint KeepPromiseDontSettleTooNearEvaluator::Cost(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    const auto & action = INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SETTLE_TOO_NEAR;
    GameCore::FixedPoint cost = DiploActions::GetActionCost(owner, other, diplo, action);
    cost -= DiploActions::GetThreatValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MINOR, false);
    cost -= DiploActions::GetTrustValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MAJOR, true);
    return cost;
}

// Linux XP2 RVA 0x208bef0
GameCore::FixedPoint KeepPromiseDontSpyEvaluator::Cost(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    const auto & action = INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SPY;
    GameCore::FixedPoint cost = DiploActions::GetActionCost(owner, other, diplo, action);
    cost -= DiploActions::GetThreatValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MINOR, false);
    cost -= DiploActions::GetTrustValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MAJOR, true);
    return cost;
}

// Linux XP2 RVA 0x20892b0
GameCore::FixedPoint ThirdPartyWarEvaluator::Desirability(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    if (owner.GetDiplomacy().NumMajorCivWars() == 0 ||
        owner.GetDiplomacy().IsAtWarWith(other.GetID()))
        return GameCore::AI::ValueManager::INVALID_PV;

    const int VALUE_PER_MAJOR_WAR = 50;
    const GameCore::AI::DiplomaticActions * const action =
        &INDEX_DIPLOACTION_THIRD_PARTY_WAR;
    GameCore::FixedPoint worth = DiploActions::GetActionWorth(owner, other, diplo, *action);
    worth += GameCore::FixedPoint{
        owner.GetDiplomacy().NumMajorCivWars() * VALUE_PER_MAJOR_WAR};
    worth += DiploActions::GetThreatValue(
        owner, other, diplo, *action, DiploActions::ActionScaling::MAJOR, true);
    worth += DiploActions::GetTrustValue(
        owner, other, diplo, *action, DiploActions::ActionScaling::MODERATE, true);
    return worth;
}

// Linux XP2 RVA 0x20867d0
bool DeclareFriendEvaluator::IsReady(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other, bool) {
    if (!owner.GetDiplomacy().IsDiplomaticActionValid(
        INDEX_DIPLOACTION_DECLARE_FRIENDSHIP, other.GetID(), false, false, false, nullptr, true)) return false;
    if (other.IsMajor()) {
        if (owner.GetDiplomacy().GetLastTurnOfferedDeal(other.GetID()) +
            Context::Globals::GetParameters()->AI_TURNS_BETWEEN_FRIENDSHIP_OFFERS() > Context::Globals::GetGame()->GetCurrentGameTurn()) return false;
    }
    return true;
}

// Linux XP2 RVA 0x2086890
void DeclareFriendEvaluator::TakeAction(
    GameCore::Player::Instance & owner, const GameCore::Player::Instance & other) {
    Diplomacy::Manager::SendAction(
        Diplomacy::Action::SetFriend::Create(owner.GetID(), other.GetID(), true, false));
    owner.EditDiplomacy().SetLastTurnOfferedDeal(
        other.GetID(), Context::Globals::GetGame()->GetCurrentGameTurn());
}

// Linux XP2 RVA 0x2087d30
GameCore::FixedPoint DefensivePactEvaluator::Cost(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    const auto & action = INDEX_DIPLOACTION_DEFENSIVE_PACT;
    GameCore::FixedPoint value = DiploActions::GetActionCost(owner, other, diplo, action);
    value -= DiploActions::GetThreatValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MAJOR, false);
    value -= DiploActions::GetTrustValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MINOR, true);
    return value;
}

// Linux XP2 RVA 0x2087dd0
GameCore::FixedPoint DefensivePactEvaluator::Desirability(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    const auto & action = INDEX_DIPLOACTION_DEFENSIVE_PACT;
    GameCore::FixedPoint value = DiploActions::GetActionWorth(owner, other, diplo, action);
    value += DiploActions::GetThreatValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MAJOR, false);
    value += DiploActions::GetTrustValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MINOR, true);
    return value;
}

// Linux XP2 RVA 0x2087e70
bool DefensivePactEvaluator::IsReady(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other, bool) {
    return owner.GetDiplomacy().IsDiplomaticActionValid(
        INDEX_DIPLOACTION_DEFENSIVE_PACT, other.GetID(), false, false, false, nullptr, true);
}

// Linux XP2 RVA 0x20880b0
bool DemandTributeEvaluator::IsReady(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other, bool) {
    return owner.GetDiplomacy().IsDiplomaticActionValid(
        INDEX_DIPLOACTION_DEMAND_TRIBUTE, other.GetID(), false, false, false, nullptr, true);
}

// Linux XP2 RVA 0x2088390
bool DiplomaticDelegationEvaluator::IsReady(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other, bool) {
    auto&& v_ = Definitions::GetDiplomaticActionDefinitions();
    const auto * definition = v_.At(
        static_cast<unsigned int>(INDEX_DIPLOACTION_DIPLOMATIC_DELEGATION));
    if (owner.GetDiplomacy().HasDelegationAt(other.GetID())) return false;
    if (!owner.GetEconomicAI().CanAfford(
            FixedPoint(Rules::Economic::Get().GetDiplomaticActionCost(definition->GetDiplomaticActionTypeHash())),
            Economic::SAVINGS_TYPE::EXPANSION_SAVING, FixedPoint(0.5f)))
        return false;
    if (owner.GetDiplomacy().IsDiplomaticActionValid(
        INDEX_DIPLOACTION_DIPLOMATIC_DELEGATION, other.GetID(), false, false, false, nullptr, true)) return owner.GetDiplomacy().GetLastTurnOfferedDeal(other.GetID()) +
        Context::Globals::GetParameters()->AI_TURNS_BETWEEN_PEACE_OFFERS() <
        Context::Globals::GetGame()->GetCurrentGameTurn();
    return false;
}

// Linux XP2 RVA 0x20884e0
void DiplomaticDelegationEvaluator::TakeAction(
    GameCore::Player::Instance & owner, const GameCore::Player::Instance & other) {
    Diplomacy::Manager::SendAction(
        Diplomacy::Action::SetDelegation::Create(owner.GetID(), other.GetID(), true));
    owner.EditDiplomacy().SetLastTurnOfferedDeal(
        other.GetID(), Context::Globals::GetGame()->GetCurrentGameTurn());
    owner.GetEconomicAI().Spend(
        FixedPoint(Rules::Economic::Get().GetDiplomaticActionCost(
            Definitions::GetDiplomaticActionDefinitions().At(
                static_cast<unsigned int>(INDEX_DIPLOACTION_DIPLOMATIC_DELEGATION))->GetDiplomaticActionTypeHash())),
        Economic::SAVINGS_TYPE::PURCHASE_SAVING);
}

// Linux XP2 RVA 0x2088770
bool DiplomaticEmbassyEvaluator::IsReady(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other, bool) {
    auto&& v_ = Definitions::GetDiplomaticActionDefinitions();
    const auto * definition = v_.At(
        static_cast<unsigned int>(INDEX_DIPLOACTION_RESIDENT_EMBASSY));
    if (owner.GetDiplomacy().HasEmbassyAt(other.GetID())) return false;
    if (!owner.GetEconomicAI().CanAfford(
            FixedPoint(Rules::Economic::Get().GetDiplomaticActionCost(definition->GetDiplomaticActionTypeHash())),
            Economic::SAVINGS_TYPE::EXPANSION_SAVING, FixedPoint(0.5f)))
        return false;
    if (owner.GetDiplomacy().IsDiplomaticActionValid(
        INDEX_DIPLOACTION_RESIDENT_EMBASSY, other.GetID(), false, false, false, nullptr, true)) return owner.GetDiplomacy().GetLastTurnOfferedDeal(other.GetID()) +
        Context::Globals::GetParameters()->AI_TURNS_BETWEEN_PEACE_OFFERS() <
        Context::Globals::GetGame()->GetCurrentGameTurn();
    return false;
}

// Linux XP2 RVA 0x20888c0
void DiplomaticEmbassyEvaluator::TakeAction(
    GameCore::Player::Instance & owner, const GameCore::Player::Instance & other) {
    Diplomacy::Manager::SendAction(
        Diplomacy::Action::SetEmbassy::Create(owner.GetID(), other.GetID(), true));
    owner.EditDiplomacy().SetLastTurnOfferedDeal(
        other.GetID(), Context::Globals::GetGame()->GetCurrentGameTurn());
    owner.GetEconomicAI().Spend(
        FixedPoint(Rules::Economic::Get().GetDiplomaticActionCost(
            Definitions::GetDiplomaticActionDefinitions().At(
                static_cast<unsigned int>(INDEX_DIPLOACTION_RESIDENT_EMBASSY))->GetDiplomaticActionTypeHash())),
        Economic::SAVINGS_TYPE::PURCHASE_SAVING);
}

// Linux XP2 RVA 0x2089940
bool MakeAllianceEvaluator::IsReady(
    const GameCore::Player::Instance &,
    const GameCore::Player::Instance &, bool) {
    return false;
}

// Linux XP2 RVA 0x208a570
bool OpenBordersEvaluator::IsReady(
    const GameCore::Player::Instance &,
    const GameCore::Player::Instance &, bool) {
    return false;
}

// Linux XP2 RVA 0x208a590
GameCore::FixedPoint ResearchAgreementEvaluator::Cost(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    const auto & action = INDEX_DIPLOACTION_RESEARCH_AGREEMENT;
    GameCore::FixedPoint value = DiploActions::GetActionCost(owner, other, diplo, action);
    value -= DiploActions::GetThreatValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MAJOR, false);
    value -= DiploActions::GetTrustValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MODERATE, true);
    return value;
}

// Linux XP2 RVA 0x208a630
GameCore::FixedPoint ResearchAgreementEvaluator::Desirability(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    const auto & action = INDEX_DIPLOACTION_RESEARCH_AGREEMENT;
    GameCore::FixedPoint value = DiploActions::GetActionWorth(owner, other, diplo, action);
    value += DiploActions::GetThreatValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MAJOR, false);
    value += DiploActions::GetTrustValue(
        owner, other, diplo, action, DiploActions::ActionScaling::MODERATE, true);
    return value;
}

// Linux XP2 RVA 0x208a6d0
bool ResearchAgreementEvaluator::IsReady(
    const GameCore::Player::Instance &,
    const GameCore::Player::Instance &, bool) {
    return false;
}

extern DiplomaticActions INDEX_DIPLOACTION_RESIDENT_EMBASSY;
extern DiplomaticActions INDEX_DIPLOACTION_DEMAND_TRIBUTE;
extern DiplomaticActions INDEX_DIPLOACTION_OPEN_BORDERS;
extern DiplomaticActions INDEX_DIPLOACTION_DEFENSIVE_PACT;
extern DiplomaticActions INDEX_DIPLOACTION_JOINT_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_THIRD_PARTY_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_RESEARCH_AGREEMENT;
extern DiplomaticActions INDEX_DIPLOACTION_REQUEST_ASSISTANCE;
extern DiplomaticActions INDEX_DIPLOACTION_DENOUNCE;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_FORMAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_HOLY_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_MAKE_PEACE;
extern DiplomaticActions INDEX_DIPLOACTION_DIPLOMATIC_DELEGATION;
extern DiplomaticActions INDEX_DIPLOACTION_ALLIANCE;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_FRIENDSHIP;
extern DiplomaticActions INDEX_DIPLOACTION_PROPOSE_TRADE;
extern DiplomaticActions INDEX_DIPLOACTION_ALLIANCE_RESEARCH;
extern DiplomaticActions INDEX_DIPLOACTION_ALLIANCE_MILITARY;
extern DiplomaticActions INDEX_DIPLOACTION_ALLIANCE_ECONOMIC;
extern DiplomaticActions INDEX_DIPLOACTION_ALLIANCE_CULTURAL;
extern DiplomaticActions INDEX_DIPLOACTION_ALLIANCE_RELIGIOUS;
extern DiplomaticActions INDEX_DIPLOACTION_ALLIANCE_TEAMUP;
extern DiplomaticActions INDEX_DIPLOACTION_VIEW_TRADE;
extern DiplomaticActions INDEX_DIPLOACTION_VIEW_DEMAND;
extern DiplomaticActions INDEX_DIPLOACTION_USE_NUCLEAR_WEAPON;
extern DiplomaticActions INDEX_DIPLOACTION_LIBERATE_CITY;
extern DiplomaticActions INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SPY;
extern DiplomaticActions INDEX_DIPLOACTION_KEEP_PROMISE_DONT_CONVERT;
extern DiplomaticActions INDEX_DIPLOACTION_KEEP_PROMISE_DONT_DIG_ARTIFACTS;
extern DiplomaticActions INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SETTLE_TOO_NEAR;
extern DiplomaticActions INDEX_DIPLOACTION_GRANT_INFLUENCE_TOKEN;
extern DiplomaticActions INDEX_DIPLOACTION_GIFT_UNIT;
extern DiplomaticActions INDEX_DIPLOACTION_MILITARY_REQUEST;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_WAR_MINOR_CIV;

// Linux XP2 RVA 0x2084d70
DiplomaticActionEvaluators::DiplomaticActionEvaluators()
    : m_isInitialized(false) {}

// Linux XP2 RVA 0x208c880 0x208c9a0 0x208cac0 0x208cbe0 0x208cd00 0x208ce20 0x208cf40 0x208d060 0x208d180 0x208d4e0 0x208d600 0x208d720 0x208d840 0x208d960 0x208dbb0 0x208dcd0 0x208ddf0 0x208df10 0x208e030 0x208e150
template<class Evaluator>
void DiplomaticActionEvaluators::Associate(DiplomaticActions action,
                                           bool reevaluateForDeals) {
    const int index = static_cast<int>(action);
    const int size = static_cast<int>(m_desirabilities.size());
    if (index > size || index < 0) return;
    m_costs[index] = &Evaluator::Cost;
    m_desirabilities[index] = &Evaluator::Desirability;
    m_isReadies[index] = &Evaluator::IsReady;
    m_prepareActions[index] = &Evaluator::PrepareAction;
    m_takeActions[index] = &Evaluator::TakeAction;
    m_dealEvaluatorActions[index] = &Evaluator::EvaluateDeal;
    m_reevaluateForDeals[index] = reevaluateForDeals;
}

// Linux XP2 RVA 0x208d2a0 0x208d3c0
template<class Evaluator>
void DiplomaticActionEvaluators::AssociateWithWarType(
    DiplomaticActions action, WarTypes warType, bool reevaluateForDeals) {
    const int index = static_cast<int>(action);
    const int size = static_cast<int>(m_desirabilities.size());
    if (index > size || index < 0) return;
    m_costs[index] = [warType](const Player::Instance & owner,
                               const Player::Instance & other,
                               const Diplomatic * diplomatic) {
        return Evaluator::Cost(owner, other, diplomatic, warType);
    };
    m_desirabilities[index] = [warType](const Player::Instance & owner,
                                        const Player::Instance & other,
                                        const Diplomatic * diplomatic) {
        return Evaluator::Desirability(owner, other, diplomatic, warType);
    };
    m_isReadies[index] = [warType](const Player::Instance & owner,
                                   const Player::Instance & other, bool isPrep) {
        return Evaluator::IsReady(owner, other, isPrep, warType);
    };
    m_prepareActions[index] = &Evaluator::PrepareAction;
    m_takeActions[index] = [warType](Player::Instance & owner,
                                     const Player::Instance & other) {
        Evaluator::TakeAction(owner, other, warType);
    };
    m_dealEvaluatorActions[index] = &Evaluator::EvaluateDeal;
    m_reevaluateForDeals[index] = reevaluateForDeals;
}

// Linux XP2 RVA 0x208da80
template<class Evaluator>
void DiplomaticActionEvaluators::AssociateWithAllianceType(
    DiplomaticActions action, AllianceTypes allianceType, bool reevaluateForDeals) {
    const int index = static_cast<int>(action);
    const int size = static_cast<int>(m_desirabilities.size());
    if (index > size) return;
    if (index < 0 || allianceType == static_cast<AllianceTypes>(-1)) return;
    m_costs[index] = [allianceType](const Player::Instance & owner,
                                    const Player::Instance & other,
                                    const Diplomatic * diplomatic) {
        return Evaluator::Cost(owner, other, diplomatic, allianceType);
    };
    m_desirabilities[index] = [allianceType](const Player::Instance & owner,
                                             const Player::Instance & other,
                                             const Diplomatic * diplomatic) {
        return Evaluator::Desirability(owner, other, diplomatic, allianceType);
    };
    m_isReadies[index] = [allianceType](const Player::Instance & owner,
                                        const Player::Instance & other, bool isPrep) {
        return Evaluator::IsReady(owner, other, isPrep, allianceType);
    };
    m_prepareActions[index] = &Evaluator::PrepareAction;
    m_takeActions[index] = [allianceType](Player::Instance & owner,
                                          const Player::Instance & other) {
        Evaluator::TakeAction(owner, other, allianceType);
    };
    m_dealEvaluatorActions[index] = &Evaluator::EvaluateDeal;
    m_reevaluateForDeals[index] = reevaluateForDeals;
}

// Linux XP2 RVA 0x2084ea0
void DiplomaticActionEvaluators::Initialize() {
    m_isInitialized = true;
    const unsigned int actionCount =
        Definitions::GetDiplomaticActionDefinitions().GetCount();
    m_costs.resize(Definitions::GetDiplomaticActionDefinitions().GetCount());
    m_desirabilities.resize(Definitions::GetDiplomaticActionDefinitions().GetCount());
    m_isReadies.resize(Definitions::GetDiplomaticActionDefinitions().GetCount());
    m_prepareActions.resize(Definitions::GetDiplomaticActionDefinitions().GetCount());
    m_takeActions.resize(Definitions::GetDiplomaticActionDefinitions().GetCount());
    m_dealEvaluatorActions.resize(Definitions::GetDiplomaticActionDefinitions().GetCount());
    m_reevaluateForDeals.assign(
        Definitions::GetDiplomaticActionDefinitions().GetCount(), false);
    if (m_costs.size() != actionCount || m_reevaluateForDeals.size() != actionCount)
        return;

    const auto getAllianceType = [](DiplomaticActions action) {
        if (action != static_cast<DiplomaticActions>(-1)) {
            const auto * row = Definitions::GetDiplomaticActionDefinitions().At(
                static_cast<unsigned int>(action));
            if (row) {
                const auto * extension =
                    Definitions::GetDiplomaticAction_XP1Definitions().Find(
                        row->GetTypeHash());
                if (extension) {
                    const auto * alliance = extension->GetAllianceReference();
                    if (alliance)
                        return static_cast<AllianceTypes>(alliance->GetCollectionIndex());
                }
            }
        }
        return static_cast<AllianceTypes>(-1);
    };

    Associate<DiplomaticEmbassyEvaluator>(INDEX_DIPLOACTION_RESIDENT_EMBASSY, false);
    Associate<DemandTributeEvaluator>(INDEX_DIPLOACTION_DEMAND_TRIBUTE, false);
    Associate<OpenBordersEvaluator>(INDEX_DIPLOACTION_OPEN_BORDERS, false);
    Associate<DefensivePactEvaluator>(INDEX_DIPLOACTION_DEFENSIVE_PACT, false);
    Associate<JointWarEvaluator>(INDEX_DIPLOACTION_JOINT_WAR, true);
    Associate<ThirdPartyWarEvaluator>(INDEX_DIPLOACTION_THIRD_PARTY_WAR, true);
    Associate<ResearchAgreementEvaluator>(INDEX_DIPLOACTION_RESEARCH_AGREEMENT, true);
    Associate<RequestAssistanceEvaluator>(INDEX_DIPLOACTION_REQUEST_ASSISTANCE, false);
    Associate<DefaultDiplomaticActionEvaluator>(INDEX_DIPLOACTION_DENOUNCE, false);
    AssociateWithWarType<SurpriseWarEvaluator>(INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR,
                                               WarTypes::SURPRISE_WAR, false);
    AssociateWithWarType<DeclareWarEvaluator>(INDEX_DIPLOACTION_DECLARE_FORMAL_WAR,
                                              WarTypes::FORMAL_WAR, false);
    AssociateWithWarType<DeclareWarEvaluator>(INDEX_DIPLOACTION_DECLARE_HOLY_WAR,
                                              WarTypes::HOLY_WAR, false);
    AssociateWithWarType<DeclareWarEvaluator>(INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR,
                                              WarTypes::LIBERATION_WAR, false);
    AssociateWithWarType<DeclareWarEvaluator>(INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR,
                                              WarTypes::RECONQUEST_WAR, false);
    AssociateWithWarType<DeclareWarEvaluator>(INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR,
                                              WarTypes::PROTECTORATE_WAR, false);
    AssociateWithWarType<DeclareWarEvaluator>(INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR,
                                              WarTypes::COLONIAL_WAR, false);
    AssociateWithWarType<DeclareWarEvaluator>(INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR,
                                              WarTypes::TERRITORIAL_WAR, false);
    AssociateWithWarType<DeclareWarEvaluator>(INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR,
                                              WarTypes::GOLDEN_AGE_WAR, false);
    AssociateWithWarType<DeclareWarEvaluator>(
        INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION, WarTypes::WAR_OF_RETRIBUTION, false);
    AssociateWithWarType<DeclareWarEvaluator>(
        INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR, WarTypes::IDEOLOGICAL_WAR, false);
    Associate<ProposePeaceEvaluator>(INDEX_DIPLOACTION_MAKE_PEACE, false);
    Associate<DiplomaticDelegationEvaluator>(INDEX_DIPLOACTION_DIPLOMATIC_DELEGATION,
                                             false);
    Associate<MakeAllianceEvaluator>(INDEX_DIPLOACTION_ALLIANCE, false);
    Associate<DeclareFriendEvaluator>(INDEX_DIPLOACTION_DECLARE_FRIENDSHIP, false);
    Associate<ProposeDealEvaluator>(INDEX_DIPLOACTION_PROPOSE_TRADE, false);
    AssociateWithAllianceType<ProposeAllianceEvaluator>(
        INDEX_DIPLOACTION_ALLIANCE_RESEARCH,
        getAllianceType(INDEX_DIPLOACTION_ALLIANCE_RESEARCH), false);
    AssociateWithAllianceType<ProposeAllianceEvaluator>(
        INDEX_DIPLOACTION_ALLIANCE_MILITARY,
        getAllianceType(INDEX_DIPLOACTION_ALLIANCE_MILITARY), false);
    AssociateWithAllianceType<ProposeAllianceEvaluator>(
        INDEX_DIPLOACTION_ALLIANCE_ECONOMIC,
        getAllianceType(INDEX_DIPLOACTION_ALLIANCE_ECONOMIC), false);
    AssociateWithAllianceType<ProposeAllianceEvaluator>(
        INDEX_DIPLOACTION_ALLIANCE_CULTURAL,
        getAllianceType(INDEX_DIPLOACTION_ALLIANCE_CULTURAL), false);
    AssociateWithAllianceType<ProposeAllianceEvaluator>(
        INDEX_DIPLOACTION_ALLIANCE_RELIGIOUS,
        getAllianceType(INDEX_DIPLOACTION_ALLIANCE_RELIGIOUS), false);
    AssociateWithAllianceType<ProposeAllianceEvaluator>(
        INDEX_DIPLOACTION_ALLIANCE_TEAMUP,
        getAllianceType(INDEX_DIPLOACTION_ALLIANCE_TEAMUP), false);
    Associate<DefaultDiplomaticActionEvaluator>(INDEX_DIPLOACTION_VIEW_TRADE, false);
    Associate<DefaultDiplomaticActionEvaluator>(INDEX_DIPLOACTION_VIEW_DEMAND, false);
    Associate<DefaultDiplomaticActionEvaluator>(INDEX_DIPLOACTION_USE_NUCLEAR_WEAPON, false);
    Associate<DefaultDiplomaticActionEvaluator>(INDEX_DIPLOACTION_LIBERATE_CITY, false);
    Associate<KeepPromiseDontSpyEvaluator>(INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SPY, false);
    Associate<KeepPromiseDontConvertEvaluator>(INDEX_DIPLOACTION_KEEP_PROMISE_DONT_CONVERT,
                                               false);
    Associate<KeepPromiseDontDigArtifactsEvaluator>(
        INDEX_DIPLOACTION_KEEP_PROMISE_DONT_DIG_ARTIFACTS, false);
    Associate<KeepPromiseDontSettleTooNearEvaluator>(
        INDEX_DIPLOACTION_KEEP_PROMISE_DONT_SETTLE_TOO_NEAR, false);
    Associate<GrantInfluenceEvaluator>(INDEX_DIPLOACTION_GRANT_INFLUENCE_TOKEN, false);
    Associate<DefaultDiplomaticActionEvaluator>(INDEX_DIPLOACTION_GIFT_UNIT, false);
    Associate<DefaultDiplomaticActionEvaluator>(INDEX_DIPLOACTION_MILITARY_REQUEST, false);
    Associate<MinorCivWarEvaluator>(INDEX_DIPLOACTION_DECLARE_WAR_MINOR_CIV, false);
}

// Linux XP2 RVA 0x20853e0
void DiplomaticActionEvaluators::Uninitialize() {
    m_isInitialized = false;
    // XP2 retains the cost callbacks until destruction.
    m_desirabilities.clear();
    m_isReadies.clear();
    m_prepareActions.clear();
    m_takeActions.clear();
    m_dealEvaluatorActions.clear();
    m_reevaluateForDeals.clear();
}

// Linux XP2 RVA 0x2085430
GameCore::FixedPoint DiplomaticActionEvaluators::Cost(GameCore::AI::DiplomaticActions action, const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, const GameCore::AI::Diplomatic * c) const {
    const int i = static_cast<int>(action);
    if (i < 0 || i >= static_cast<int>(m_costs.size())) return FixedPoint{0};
    auto pFunc = m_costs[i];
    if (pFunc) {
        FixedPoint baseCost = pFunc(a, b, c);
        switch (c->GetActionDesirability(action)) {
        case DiplomaticPreference::FAVORED:
            baseCost = baseCost < 0 ? baseCost * 2 : 0;
            break;
        case DiplomaticPreference::DISFAVORED:
            baseCost = baseCost > 0 ? baseCost * 2 : 0;
            break;
        default:
            break;
        }
        return baseCost;
    }
    return FixedPoint{0};
}

// Linux XP2 RVA 0x20855c0
GameCore::FixedPoint DiplomaticActionEvaluators::Desirability(GameCore::AI::DiplomaticActions action, const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, const GameCore::AI::Diplomatic * c) const {
    const int i = static_cast<int>(action);
    if (i < 0 || i >= static_cast<int>(m_costs.size())) return FixedPoint{0};
    auto pFunc = m_desirabilities[i];
    if (pFunc) {
        FixedPoint baseDesire = pFunc(a, b, c);
        switch (c->GetActionDesirability(action)) {
        case DiplomaticPreference::FAVORED:
            baseDesire = baseDesire > 0 ? baseDesire * 2 : 0;
            break;
        case DiplomaticPreference::DISFAVORED:
            baseDesire = baseDesire < 0 ? baseDesire * 2 : 0;
            break;
        default:
            break;
        }
        return baseDesire;
    }
    return FixedPoint{0};
}

// Linux XP2 RVA 0x2085750
GameCore::FixedPoint DiplomaticActionEvaluators::EvaluateDeal(
    GameCore::AI::DiplomaticActions action, const GameCore::Player::Instance & a,
    const GameCore::Player::Instance & b, int & extra, uint & secondExtra,
    GameCore::AI::DealDirection direction) const {
    const int index = static_cast<int>(action);
    if (index < 0 || index >= static_cast<int>(m_costs.size()))
        return FixedPoint{0};
    const auto evaluate = m_dealEvaluatorActions[index];
    if (!evaluate) return FixedPoint{0};
    return m_dealEvaluatorActions[index](a, b, extra, secondExtra, direction);
}

DiplomaticActionEvaluators::~DiplomaticActionEvaluators() = default;
}

namespace GameCore::AI {

extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_HOLY_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_FORMAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR;

bool ms_bForceDeclarWarWithHuman = false;

// Linux XP2 RVA 0x2086900
GameCore::FixedPoint DeclareWarEvaluator::Desirability(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo,
    GameCore::WarTypes warType) {
    if (ms_bForceDeclarWarWithHuman && !owner.IsHuman() && other.IsHuman())
        return GameCore::FixedPoint{20};

    GameCore::AI::DiplomaticActions warAction =
        GameCore::AI::DiplomaticActions::NO_DIPLOMATIC_ACTION;
    switch (warType) {
    case GameCore::WarTypes::FORMAL_WAR:
        warAction = INDEX_DIPLOACTION_DECLARE_FORMAL_WAR;
        break;
    case GameCore::WarTypes::HOLY_WAR:
        warAction = INDEX_DIPLOACTION_DECLARE_HOLY_WAR;
        break;
    case GameCore::WarTypes::RECONQUEST_WAR:
        warAction = INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR;
        break;
    case GameCore::WarTypes::LIBERATION_WAR:
        warAction = INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR;
        break;
    case GameCore::WarTypes::PROTECTORATE_WAR:
        warAction = INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR;
        break;
    case GameCore::WarTypes::COLONIAL_WAR:
        warAction = INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR;
        break;
    case GameCore::WarTypes::TERRITORIAL_WAR:
        warAction = INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR;
        break;
    case GameCore::WarTypes::GOLDEN_AGE_WAR:
        warAction = INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR;
        break;
    case GameCore::WarTypes::WAR_OF_RETRIBUTION:
        warAction = INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION;
        break;
    case GameCore::WarTypes::IDEOLOGICAL_WAR:
        warAction = INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR;
        break;
    default:
        break;
    }

    auto actionFavorability = diplo->GetActionDesirability(warAction);
    if (actionFavorability == GameCore::AI::DiplomaticPreference::NEUTRAL)
        actionFavorability = diplo->GetPartnerActionPreference(other.GetID(), warAction);
    if (actionFavorability == GameCore::AI::DiplomaticPreference::DISFAVORED)
        return GameCore::AI::ValueManager::INVALID_PV;

    GameCore::FixedPoint warValue =
        diplo->GetDiploActionEvaluators()[static_cast<int>(other.GetID())].GetWarValue();
    GameCore::FixedPoint warCost =
        diplo->GetDiploActionEvaluators()[static_cast<int>(other.GetID())].GetWarCost();
    if (actionFavorability == GameCore::AI::DiplomaticPreference::FAVORED) {
        const GameCore::FixedPoint zero{0};
        warCost = warCost < zero ? zero : warCost;
        warValue += warCost;
    } else {
        warValue += warCost;
        if (!diplo->IsMajorThreat(other.GetID()))
            warValue += GameCore::AI::ValueManager::WarmongerCost(
                warType, owner.GetGrandStrategicAI().GetPlayerDiscount(), 0, owner,
                other.GetID());
    }

    return warValue;
}

// Linux XP2 RVA 0x2086ba0
bool DeclareWarEvaluator::IsReady(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    bool isPrepped,
    GameCore::WarTypes warType) {
    if (owner.GetDiplomacy().CanDeclareWarOn(
            other.GetID(), warType, false, false, -1, nullptr)) {
        if (isPrepped)
            return owner.GetMilitaryAI().HasOperationAgainst(
                other.GetID(), true, 0, GameCore::AI::Operation::OP_NO_POSITION);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2086c40
void DeclareWarEvaluator::PrepareAction(
    GameCore::Player::Instance & owner, const GameCore::Player::Instance & other) {
    const int majorCount = Player::Manager::GetInstance().GetAliveMajorsCount();
    int warCount = 0;
    for (const PlayerTypes majorId : Player::Manager::GetInstance().GetAliveMajorIDs()) {
        if (majorId != owner.GetID() &&
            (owner.GetDiplomacy().IsAtWarWith(majorId) || owner.GetMilitaryAI().IsPreparingForWarWith(majorId)))
            ++warCount;
    }
    if (warCount > majorCount >> 1) return;
    if (owner.GetDiplomacy().HasDeclaredFriendship(other.GetID())) return;
    if (owner.GetDiplomacy().HasAllied(other.GetID())) return;
    owner.GetMilitaryAI().PrepareForWarWith(other.GetID(), true);
}

extern DiplomaticActions INDEX_DIPLOACTION_MAKE_PEACE;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20877b0
GameCore::FixedPoint ProposePeaceEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    return PeaceDealValue(owner, other, diplo) * FixedPoint(-1);
}

// Linux XP2 RVA 0x2087800
GameCore::FixedPoint ProposePeaceEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    return PeaceDealValue(owner, other, diplo);
}

// Linux XP2 RVA 0x2087810
bool ProposePeaceEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    using GameCore::Diplomacy::Deal::Item::ActionTypes;
    using GameCore::Diplomacy::Deal::Item::Types;

    if (other.IsMajor()) {
        const int delay = Context::Globals::GetParameters()->AI_TURNS_BETWEEN_PEACE_OFFERS();
        const int currentTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
        if ((owner.GetDiplomacy().GetLastTurnOfferedDeal(other.GetID()) + delay) > currentTurn) return false;
        if (owner.GetDiplomaticAI().IsItemExcluded(other.GetID(),
                                                   static_cast<uint>(Types::AGREEMENTS),
                                                   static_cast<uint>(ActionTypes::MAKE_PEACE)))
            return false;

        for (const auto majorCiv : Player::Manager::GetInstance().GetAliveMajorIDs()) {
            if (majorCiv == owner.GetID()) continue;
            if (majorCiv == other.GetID()) continue;
            if (!Diplomacy::Deal::Manager::HasPendingDeal(owner.GetID(), majorCiv)) continue;
            if (other.GetTeam() != Player::Manager::GetInstance().GetPlayer(majorCiv).GetTeam()) continue;
            return false;
        }
    } else if (other.IsMajor()) return owner.GetDiplomacy().CanMakePeaceWith(other.GetID(), false, nullptr);
    if (other.IsBarbarian() ||
               Game::DiplomaticRelations::Get().GetWarType(owner.GetID(), other.GetID()) !=
                   WarTypes::SUZERAIN_WAR) return owner.GetDiplomacy().CanMakePeaceWith(other.GetID(), false, nullptr);
    return false;

    return owner.GetDiplomacy().CanMakePeaceWith(other.GetID(), false, nullptr);
}

// Linux XP2 RVA 0x20879d0
void ProposePeaceEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    using GameCore::Diplomacy::Deal::Direction;
    using GameCore::Diplomacy::Deal::Item::ActionTypes;
    using GameCore::Diplomacy::Deal::Item::Agreements;
    using GameCore::Diplomacy::Deal::Item::Types;
    using GameCore::Diplomacy::Deal::ProposalAction;

    const auto opponentCivLevel = Context::Globals::GetConfiguration()
        ->GetPlayerConfiguration(static_cast<uint>(opponent.GetID())).GetCivilizationLevelTypeID();
    if (opponentCivLevel == CivilizationLevelTypes::CIVILIZATION_LEVEL_CITY_STATE) {
        Diplomacy::Manager::SendAction(Diplomacy::Action::SetWarState::Create(
            owner.GetID(), opponent.GetID(), WarTypes::NO_WAR, false));
        return;
    } else {
        auto *deal = Diplomacy::Deal::Manager::GetWorkingDeal(
            Direction::OUTGOING, owner.GetID(), opponent.GetID());
        if (deal) {
            deal->ClearItems();
            Diplomacy::Deal::ItemArray agreements;
            Diplomacy::Deal::Manager::GetPossibleDealItems(
                deal, owner.GetID(), opponent.GetID(), Types::AGREEMENTS, agreements);
            for (auto &agreement : agreements) {
                auto *item = static_cast<Agreements *>(agreement.get());
                if (item->GetAgreementType() != ActionTypes::MAKE_PEACE) continue;
                deal->AddItem(agreement)->SetLocked(true);
                deal->Validate();
                break;
            }
            if (deal->GetItemCount() != 0) {
                FixedPoint warTrack = owner.GetTargets().GetKnowledgeBase()
                    .GetWarKnowledge(opponent.GetID()).CurrentWarScore();
                bool isEmergency = warTrack < FixedPoint{0} &&
                    warTrack.Abs() > Desirability(owner, opponent, nullptr) / FixedPoint{2};
                FixedPoint worth = DiploActions::GetActionWorth(
                    owner, opponent, &owner.GetDiplomaticAI(), INDEX_DIPLOACTION_MAKE_PEACE);
                if (owner.GetDiplomaticAI().TryBuildDeal(
                        *deal, Desirability(owner, opponent, nullptr) / FixedPoint{2}, worth,
                        isEmergency, static_cast<PlayerTypes>(-1), false)) {
                    deal->Validate();
                    Context::Globals::GetGame()->GetSignals().OnDealOffered.Dispatch(
                        &owner, &opponent, ProposalAction::PROPOSED, *deal);
                    Diplomacy::Deal::Manager::SendWorkingDeal(
                        ProposalAction::PROPOSED, owner.GetID(), opponent.GetID(), ProposalAction::NONE, nullptr);
                    owner.EditDiplomacy().SetLastTurnOfferedDeal(
                        opponent.GetID(), Context::Globals::GetGame()->GetCurrentGameTurn());
                    if (opponent.IsHuman()) owner.GetDiplomaticAI().SetTradeWithHuman(false);
                }
            }
        }
    }
}

} // namespace GameCore::AI

namespace GameCore {
extern YieldTypes YIELD_GOLD;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x2089960
GameCore::FixedPoint ProposeAllianceEvaluator::Cost(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo,
    GameCore::AllianceTypes allianceType) {
    GameCore::FixedPoint cost{0};
    const auto actionFavorability = diplo->GetAllianceDesirability(allianceType);
    if (actionFavorability == DiplomaticPreference::FAVORED)
        return GameCore::FixedPoint{0};

    if (allianceType != static_cast<GameCore::AllianceTypes>(-1)) {
        const auto * const & allianceDef = GameCore::Definitions::GetAllianceDefinitions().At(
            static_cast<unsigned int>(allianceType));
        if (allianceDef) {
            for (const auto * const & actionDef : allianceDef->GetActionCollection()) {
                const auto allianceAction = static_cast<GameCore::AI::DiplomaticActions>(
                    actionDef->GetCollectionIndex());
                if (allianceAction == static_cast<GameCore::AI::DiplomaticActions>(-1)) return cost;

                cost = GameCore::AI::DiploActions::GetActionCost(
                    owner, other, diplo, allianceAction);
                cost -= diplo->GetDiploActionEvaluators()[static_cast<int>(other.GetID())]
                    .GetAllianceValue();

                const int currentAllianceLevel = owner.GetDiplomacy().GetAllianceLevelWithPlayer(
                    static_cast<GameCore::PlayerTypes>(static_cast<int>(other.GetID()) - 1));
                if (currentAllianceLevel < 0) return -GameCore::AI::ValueManager::INVALID_PV;

                const auto & modifierLists = GameCore::Context::Globals::GetGame()
                    ->GetGlobalAi().GetAllianceModifierAnalyzers(currentAllianceLevel - 1);
                const auto discount = owner.GetGrandStrategicAI().GetPlayerDiscount();
                cost -= GameCore::AI::ValueManager::AllianceBenefits(
                    allianceType, discount, 0, owner, other.GetID(),
                    &modifierLists.at(static_cast<std::size_t>(static_cast<int>(allianceType))));

                if (GameCore::Game::SecretSocietyManager::Get().AreMembersOfSameSociety(
                        owner.GetID(), other.GetID()) != static_cast<GameCore::SecretSocietyTypes>(-1))
                    cost *= GameCore::FixedPoint{0.5f};
                break;
            }
        }
    }
    return cost;
}

// Linux XP2 RVA 0x2089ba0
GameCore::FixedPoint ProposeAllianceEvaluator::Desirability(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo,
    GameCore::AllianceTypes allianceType) {
    GameCore::FixedPoint worth{0};
    const auto actionFavorability = diplo->GetAllianceDesirability(allianceType);
    if (actionFavorability == DiplomaticPreference::DISFAVORED)
        return GameCore::AI::ValueManager::INVALID_PV;

    if (allianceType != static_cast<GameCore::AllianceTypes>(-1)) {
        const auto * const & allianceDef = GameCore::Definitions::GetAllianceDefinitions().At(
            static_cast<unsigned int>(allianceType));
        if (allianceDef) {
            for (const auto * const & actionDef : allianceDef->GetActionCollection()) {
                const auto allianceAction = static_cast<GameCore::AI::DiplomaticActions>(
                    actionDef->GetCollectionIndex());
                if (allianceAction == static_cast<GameCore::AI::DiplomaticActions>(-1)) return worth;

                worth = GameCore::AI::DiploActions::GetActionWorth(
                    owner, other, diplo, allianceAction);
                worth += diplo->GetDiploActionEvaluators()[static_cast<int>(other.GetID())]
                    .GetAllianceValue();

                const int currentAllianceLevel = owner.GetDiplomacy().GetAllianceLevelWithPlayer(
                    static_cast<GameCore::PlayerTypes>(static_cast<int>(other.GetID()) - 1));
                if (currentAllianceLevel < 0) return GameCore::FixedPoint{0};

                const auto & modifierLists = GameCore::Context::Globals::GetGame()
                    ->GetGlobalAi().GetAllianceModifierAnalyzers(currentAllianceLevel - 1);
                const auto discount = owner.GetGrandStrategicAI().GetPlayerDiscount();
                worth += GameCore::AI::ValueManager::AllianceBenefits(
                    allianceType, discount, 0, owner, other.GetID(),
                    &modifierLists.at(static_cast<std::size_t>(static_cast<int>(allianceType))));

                if (GameCore::Game::SecretSocietyManager::Get().AreMembersOfSameSociety(
                        owner.GetID(), other.GetID()) != static_cast<GameCore::SecretSocietyTypes>(-1))
                    worth *= GameCore::FixedPoint{2};
                break;
            }
        }
    }
    return worth;
}

// Linux XP2 RVA 0x2089df0
void ProposeAllianceEvaluator::TakeAction(
    GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & opponent,
    GameCore::AllianceTypes allianceType) {
    namespace Deal = GameCore::Diplomacy::Deal;
    namespace Item = GameCore::Diplomacy::Deal::Item;

    auto * deal = Deal::Manager::GetWorkingDeal(
        Deal::Direction::OUTGOING, owner.GetID(), opponent.GetID());
    if (!deal) return;

    deal->ClearItems();
    Deal::ItemArray agreements;
    Deal::Manager::GetPossibleDealItems(
        deal, owner.GetID(), opponent.GetID(), Item::Types::AGREEMENTS,
        static_cast<unsigned int>(Item::ActionTypes::ALLIANCE), agreements);

    bool hasAlliance = false;
    unsigned int allianceHash = GameCore::Definitions::GetAllianceDefinitions().At(
        static_cast<unsigned int>(allianceType))
        ? GameCore::Definitions::GetAllianceDefinitions().At(
            static_cast<unsigned int>(allianceType))->GetAllianceTypeHash()
        : static_cast<unsigned int>(-1);

    for (auto & agreement : agreements) {
        if (static_cast<unsigned int>(agreement->GetValueType()) != allianceHash) continue;
        auto * pkItem = deal->AddItem(agreement);
        pkItem->SetValueType(Data::TypedVariant(static_cast<int>(allianceType)));
        pkItem->SetLocked(true);
        deal->Validate();
        hasAlliance = true;
        break;
    }

    if (!hasAlliance) return;
    if (opponent.IsAI()) {
        const auto * const & allianceDef = GameCore::Definitions::GetAllianceDefinitions().At(
            static_cast<unsigned int>(allianceType));
        auto allianceAction = static_cast<DiplomaticActions>(-1);
        for (const auto * const & actionDef : allianceDef->GetActionCollection()) {
            allianceAction = static_cast<DiplomaticActions>(actionDef->GetCollectionIndex());
            break;
        }

        if (allianceAction != static_cast<DiplomaticActions>(-1)) {
            const auto costNeeded = opponent.GetDiplomaticAI().GetDiploActionEvaluators()
                [static_cast<int>(owner.GetID())].Cost(
                    allianceAction, nullptr, nullptr, GameCore::AI::DealDirection::FROM_B_TO_A);
            const auto goldValue = GameCore::AI::ValueManager::NormalizeYields(
                GameCore::FixedPoint{1}, GameCore::YIELD_GOLD, nullptr);
            const auto goldNeeded = costNeeded / goldValue;
            if (goldNeeded > GameCore::FixedPoint{0}) {
                Deal::ItemArray gold;
                Deal::Manager::GetPossibleDealItems(
                    deal, owner.GetID(), opponent.GetID(), Item::Types::GOLD, gold);
                for (auto & goldItem : gold) {
                    if (goldItem->GetDuration() != 0 ||
                        goldItem->GetAmount() < goldNeeded.AsInt())
                        continue;
                    auto * pkItem = deal->AddItem(goldItem);
                    pkItem->SetAmount(goldNeeded.AsInt());
                    deal->Validate();
                    break;
                }
            }
        }
    }

    GameCore::Context::Globals::GetGame()->GetSignals().OnDealOffered.Dispatch(
        &owner, &opponent, Deal::ProposalAction::PROPOSED, *deal);
    Deal::Manager::SendWorkingDeal(
        Deal::ProposalAction::PROPOSED, owner.GetID(), opponent.GetID(),
        Deal::ProposalAction::NONE, nullptr);
    owner.EditDiplomacy().SetLastTurnOfferedDeal(
        opponent.GetID(), GameCore::Context::Globals::GetGame()->GetCurrentGameTurn());
    if (opponent.IsHuman()) owner.GetDiplomaticAI().SetTradeWithHuman(false);
}

} // namespace GameCore::AI

// Both by-value copies in IsReady have unwind edges in XP2.

namespace GameCore::AI {
extern DiplomaticActions INDEX_DIPLOACTION_PROPOSE_TRADE;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x208a8b0
GameCore::FixedPoint ProposeDealEvaluator::Desirability(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    namespace Deal = GameCore::Diplomacy::Deal;
    namespace Item = GameCore::Diplomacy::Deal::Item;

    Deal::ItemArray items;
    auto * deal = Deal::Manager::GetWorkingDeal(
        Deal::Direction::OUTGOING, owner.GetID(), other.GetID());
    Deal::Manager::GetPossibleDealItems(
        deal, other.GetID(), owner.GetID(), Item::Types::ALL, items);

    if (other.IsHuman() && owner.GetDiplomaticAI().GetTradeWithHuman())
        return -ValueManager::INVALID_PV;

    FixedPoint bestValue(0);
    for (const auto & item : items) {
        FixedPoint itemValue(0);
        if (!item)
            continue;

        switch (static_cast<Item::Types>(item->GetType())) {
        case Item::Types::GOLD:
        case Item::Types::CITIES:
            break;
        case Item::Types::RESOURCES:
            if (GameCore::Player::Manager::GetInstance().GetPlayer(other.GetID())
                    .GetResources().GetResourceAmount(
                        static_cast<GameCore::ResourceTypes>(static_cast<uint>(item->GetValueType())),
                        GameCore::ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true) > 1) {
                const int MAX_RESOURCE_PURCHASE_VALUE = 1;
                item->SetAmount(MAX_RESOURCE_PURCHASE_VALUE);
                itemValue = diplo->EvaluateDealItem(*item, false);
            }
            break;
        default:
            itemValue = diplo->EvaluateDealItem(*item, false);
            break;
        }
        bestValue = std::max(bestValue, itemValue);
    }

    bestValue -= DiploActions::GetThreatValue(
        owner, other, diplo, INDEX_DIPLOACTION_PROPOSE_TRADE,
        DiploActions::ActionScaling::MODERATE, true);
    return bestValue + DiploActions::GetActionWorth(
        owner, other, &owner.GetDiplomaticAI(), INDEX_DIPLOACTION_PROPOSE_TRADE);
}

// Linux XP2 RVA 0x208ab70
bool ProposeDealEvaluator::IsReady(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    bool) {
    if (other.IsHuman() && owner.GetDiplomaticAI().GetTradeWithHuman()) return true;

    FixedPoint worth = DiploActions::GetActionWorth(
        owner, other, &owner.GetDiplomaticAI(), INDEX_DIPLOACTION_PROPOSE_TRADE);
    const int AI_MIN_TURNS_BETWEEN_ANY_OFFERS =
        Context::Globals::GetParameters()->AI_TURNS_BETWEEN_TRADES();
    (void)(worth > FixedPoint(0));
    const int gameTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    const int minTurnsSinceLastDeal = owner.GetDiplomacy().GetLastTurnOfferedDeal(other.GetID());
    if (minTurnsSinceLastDeal + AI_MIN_TURNS_BETWEEN_ANY_OFFERS >= gameTurn) return false;

    if (other.IsHuman() &&
        GameCore::Game::DiplomaticRelations::Get().GetLastTurnPlayerWasOfferedDeal(other.GetID()) + 2 >= gameTurn)
        return false;

    auto * deal = GameCore::Diplomacy::Deal::Manager::GetWorkingDeal(
        GameCore::Diplomacy::Deal::Direction::OUTGOING, owner.GetID(), other.GetID());
    if (!deal) return false;
    deal->ClearItems();

    FixedPoint allowedDelta(20);
    if (other.IsHuman() && owner.GetDiplomaticAI().GetTradeWithHuman())
        allowedDelta = 5000;

    ::Types::Vector<TradeItem, ::Types::LinearAlloc::Default<1, 0>> requestedItems;
    const bool canMakeDeal = owner.GetDiplomaticAI().CanBuildDeal(
        *deal, allowedDelta, requestedItems, worth, false, static_cast<GameCore::PlayerTypes>(-1), false);
    deal->ClearItems();
    return canMakeDeal;
}

// Linux XP2 RVA 0x208ad70
void ProposeDealEvaluator::TakeAction(
    GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & opponent) {
    namespace Deal = GameCore::Diplomacy::Deal;
    auto * deal = Deal::Manager::GetWorkingDeal(
        Deal::Direction::OUTGOING, owner.GetID(), opponent.GetID());
    if (!deal) return;

    deal->ClearItems();
    FixedPoint worth = DiploActions::GetActionWorth(
        owner, opponent, &owner.GetDiplomaticAI(), INDEX_DIPLOACTION_PROPOSE_TRADE);
    FixedPoint allowedDelta(20);
    if (opponent.IsHuman() && owner.GetDiplomaticAI().GetTradeWithHuman()) {
        allowedDelta = 5000;
        owner.GetDiplomaticAI().ClearRequestedItems();
    }

    if (!owner.GetDiplomaticAI().TryBuildDeal(
            *deal, allowedDelta, worth, false, static_cast<GameCore::PlayerTypes>(-1), worth > FixedPoint(0)))
        return;

    deal->Validate();
    Deal::ProposalAction dealType = Deal::ProposalAction::PROPOSED;
    if (worth < FixedPoint(0)) {
        dealType = Deal::ProposalAction::DEMANDED;
        for (const auto & dealItem : deal->GetItems()) {
            if (dealItem->GetFromPlayer() == owner.GetID())
                dealType = Deal::ProposalAction::PROPOSED;
        }

        if (dealType == Deal::ProposalAction::DEMANDED) {
            bool recheckDeal = true;
            if (owner.GetTargets().GetKnowledgeBase()
                    .GetWarKnowledge(static_cast<GameCore::PlayerTypes>(opponent.GetID())).CurrentWarScore() <=
                FixedPoint(-50)) {
                recheckDeal = false;
                deal->ClearItems();
            } else if (static_cast<int>(
                           static_cast<unsigned>(owner.GetStats().GetMilitaryStrength(
                               static_cast<GameCore::DomainTypes>(-1), false)) -
                           static_cast<unsigned>(opponent.GetStats().GetMilitaryStrength(
                               static_cast<GameCore::DomainTypes>(-1), false))) <= -20) {
                recheckDeal = false;
                deal->ClearItems();
            }

            while (recheckDeal) {
                recheckDeal = false;
                for (auto dealIt = deal->GetItems().begin(); dealIt != deal->GetItems().end(); ++dealIt) {
                    if ((*dealIt)->GetDuration() == 0) {
                        deal->RemoveItem(dealIt->get());
                        recheckDeal = true;
                        break;
                    }
                }
            }
        }
    } else if (worth > FixedPoint(0)) {
        dealType = Deal::ProposalAction::GIFTED;
        for (const auto & dealItem : deal->GetItems()) {
            if (dealItem->GetFromPlayer() != owner.GetID())
                dealType = Deal::ProposalAction::PROPOSED;
        }
    }

    if (deal->GetItemCount()) {
        Context::Globals::GetGame()->GetSignals().OnDealOffered.Dispatch(
            &owner, &opponent, dealType, *deal);
        Deal::Manager::SendWorkingDeal(
            dealType, owner.GetID(), opponent.GetID(), Deal::ProposalAction::NONE, nullptr);
        owner.EditDiplomacy().SetLastTurnOfferedDeal(
            opponent.GetID(), Context::Globals::GetGame()->GetCurrentGameTurn());
        if (opponent.IsHuman()) owner.GetDiplomaticAI().SetTradeWithHuman(false);
    }
}

extern DiplomaticActions INDEX_DIPLOACTION_REQUEST_ASSISTANCE;

// Linux XP2 RVA 0x208b2e0
GameCore::FixedPoint RequestAssistanceEvaluator::Desirability(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    GameCore::FixedPoint worth = DiploActions::GetActionWorth(
        owner, other, diplo, INDEX_DIPLOACTION_REQUEST_ASSISTANCE);

    const int numWars = owner.GetDiplomacy().NumMajorCivWars();
    worth *= GameCore::FixedPoint{numWars} /
        GameCore::FixedPoint{std::max(GameCore::Player::Manager::GetInstance().GetAliveMajorsCount(), 1)};

    const int otherThreat = diplo->GetThreatRanking(static_cast<GameCore::PlayerTypes>(other.GetID()));
    const int bestThreat = std::min(diplo->GetThreatRanking(static_cast<GameCore::PlayerTypes>(owner.GetID())), otherThreat);
    worth += GameCore::FixedPoint{bestThreat * 10 - 10};
    return worth;
}

// Linux XP2 RVA 0x208b1d0
GameCore::FixedPoint RequestAssistanceEvaluator::Cost(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    GameCore::FixedPoint cost = DiploActions::GetActionCost(
        owner, other, diplo, INDEX_DIPLOACTION_REQUEST_ASSISTANCE);

    const auto & aliveMajorIDs = GameCore::Player::Manager::GetInstance().GetAliveMajorIDs();
    auto begin = aliveMajorIDs.begin();
    const auto end = aliveMajorIDs.end();
    int numWars;
    if (begin != end) {
        numWars = 0;
        do {
            const GameCore::PlayerTypes & civId = *begin;
            if (owner.GetDiplomacy().IsAtWarWith(civId)) ++numWars;
            ++begin;
        } while (begin != end);
        ++numWars;
    } else {
        numWars = 1;
    }

    GameCore::FixedPoint warCount{numWars};
    cost *= warCount;

    const int otherThreat = diplo->GetThreatRanking(static_cast<GameCore::PlayerTypes>(other.GetID()));
    const int bestThreat = (diplo->GetThreatRanking(static_cast<GameCore::PlayerTypes>(owner.GetID())) > otherThreat ? otherThreat : diplo->GetThreatRanking(static_cast<GameCore::PlayerTypes>(owner.GetID())));
    cost -= GameCore::FixedPoint{bestThreat * 10 - 10};
    return cost;
}

// Linux XP2 RVA 0x208b3d0
bool RequestAssistanceEvaluator::IsReady(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other, bool) {
    return owner.GetDiplomacy().IsDiplomaticActionValid(
        INDEX_DIPLOACTION_REQUEST_ASSISTANCE, other.GetID(), false, false, false, nullptr, true);
}

extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_WAR_MINOR_CIV;

// Linux XP2 RVA 0x208b430
GameCore::FixedPoint MinorCivWarEvaluator::Desirability(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    GameCore::AI::DiplomaticPreference actionFavorability =
        diplo->GetActionDesirability(INDEX_DIPLOACTION_DECLARE_WAR_MINOR_CIV);
    if (actionFavorability == GameCore::AI::DiplomaticPreference::NEUTRAL) {
        actionFavorability = diplo->GetPartnerActionPreference(
            other.GetID(), INDEX_DIPLOACTION_DECLARE_WAR_MINOR_CIV);
    }
    if (actionFavorability == GameCore::AI::DiplomaticPreference::DISFAVORED) {
        return GameCore::AI::ValueManager::INVALID_PV;
    }
    if (other.IsMajor() || other.IsBarbarian()) return 0;

    const GameCore::Player::Influence & minorCivInfluence = other.GetInfluence();
    const int tokensIveGiven = minorCivInfluence.GetTokensReceived(owner.GetID());
    GameCore::FixedPoint baseWarValue = GameCore::AI::ValueManager::Value(
        GameCore::WarTypes::SURPRISE_WAR, owner.GetGrandStrategicAI().GetPlayerDiscount(),
        5, owner, other.GetID(),
        actionFavorability == GameCore::AI::DiplomaticPreference::FAVORED);
    GameCore::FixedPoint minorCivWarCost{0};

    if (actionFavorability != GameCore::AI::DiplomaticPreference::FAVORED) {
        minorCivWarCost = GameCore::AI::ValueManager::InfluenceValue(
            tokensIveGiven, owner.GetGrandStrategicAI().GetPlayerDiscount(), 5,
            GameCore::Context::Globals::GetGame()->GetGlobalAi().GetHorizon(
                GameCore::AI::ValueHorizon::STANDARD),
            owner, other, &other.GetDiplomaticAI().GetInfluenceModifiers());

        const int DECLARED_FRIEND_SUZERAIN = 200;
        const int ALLY_SUZERAIN = 800;
        const GameCore::PlayerTypes suzerain = other.GetInfluence().GetSuzerain();
        if (suzerain != GameCore::PlayerTypes::NO_PLAYER) {
            if (owner.GetDiplomacy().HasAllied(suzerain)) {
                baseWarValue = 0;
                minorCivWarCost += ALLY_SUZERAIN;
            } else if (owner.GetDiplomacy().HasDeclaredFriendship(suzerain)) {
                minorCivWarCost += DECLARED_FRIEND_SUZERAIN;
            }
        }
    }

    if (tokensIveGiven > 1) {
        const int excessTokensNeeded =
            actionFavorability == GameCore::AI::DiplomaticPreference::FAVORED ? 0 : 2;
        if (minorCivInfluence.GetMostTokensReceived() > tokensIveGiven + excessTokensNeeded) {
            if (actionFavorability == GameCore::AI::DiplomaticPreference::FAVORED) {
                return baseWarValue;
            }

            for (GameCore::Player::Instance * const & majorCiv :
                 GameCore::Player::Manager::GetInstance().GetAliveMajors()) {
                if (minorCivInfluence.GetSuzerain() == majorCiv->GetID() &&
                    (owner.GetDiplomaticAI().GetDiplomaticScore(majorCiv->GetID()) < -5 ||
                     owner.GetDiplomacy().IsAtWarWith(majorCiv->GetID()))) {
                    return baseWarValue;
                }
            }
        }
        return 0;
    }
    return baseWarValue - minorCivWarCost;
}

// Linux XP2 RVA 0x208b740
bool MinorCivWarEvaluator::IsReady(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other, bool) {
    return owner.GetDiplomacy().CanDeclareWarOn(other.GetID(), WarTypes::SURPRISE_WAR, false, false, -1, nullptr) && owner.GetMilitaryAI().HasOperationAgainst(
        other.GetID(), true, 2, static_cast<Operation::OPERATION_POINTS>(5));
}

// Linux XP2 RVA 0x208b7d0
void MinorCivWarEvaluator::PrepareAction(
    GameCore::Player::Instance & owner, const GameCore::Player::Instance & other) {
    owner.GetMilitaryAI().PrepareForWarWith(other.GetID(), true);
}

// Linux XP2 RVA 0x208b800
void MinorCivWarEvaluator::TakeAction(
    GameCore::Player::Instance & owner, const GameCore::Player::Instance & other) {
    Diplomacy::Manager::SendAction(Diplomacy::Action::SetWarState::Create(
        owner.GetID(), other.GetID(), WarTypes::SURPRISE_WAR, false));
}

// Linux XP2 RVA 0x208bbc0
GameCore::FixedPoint GrantInfluenceEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic *) {
    if (!other.IsMinor() || !other.IsAlive()) return 0;

    const GameCore::Player::Influence & ownerInfluence = owner.GetInfluence();
    int numTokens = ownerInfluence.GetTokensToGive();
    numTokens += ownerInfluence.GetTokensPerThreshold();

    GameCore::FixedPoint currentValue = GameCore::AI::ValueManager::InfluenceValue(
        0, owner.GetGrandStrategicAI().GetPlayerDiscount(),
        0, GameCore::Context::Globals::GetGame()->GetGlobalAi().GetHorizon(GameCore::AI::ValueHorizon::STANDARD),
        owner, other, &other.GetDiplomaticAI().GetInfluenceModifiers());

    if (!other.GetInfluence().HasSuzerain()) {
        currentValue -= GameCore::FixedPoint{50};
    } else if (other.GetInfluence().GetSuzerain() != owner.GetID() &&
               other.GetInfluence().GetMostTokensReceived() -
                       other.GetInfluence().GetTokensReceived(owner.GetID()) < numTokens) {
        currentValue -= GameCore::FixedPoint{75};
    }

    if (owner.GetInfluence().GetDuplicateTokensWhenSameReligion() > 0 &&
        owner.GetReligion().GetReligionTypeCreated() != GameCore::ReligionTypes(-1)) {
        const GameCore::City::Instance *const minorCivCity = other.GetCities().GetOriginalCapitalCity();
        if (minorCivCity != nullptr &&
            minorCivCity->GetReligion().GetMajorityReligion() == owner.GetReligion().GetReligionTypeCreated()) {
            numTokens *= owner.GetInfluence().GetDuplicateTokensWhenSameReligion() + 1;
        }
    }

    return GameCore::AI::ValueManager::InfluenceValue(
               numTokens, owner.GetGrandStrategicAI().GetPlayerDiscount(),
               0, GameCore::Context::Globals::GetGame()->GetGlobalAi().GetHorizon(GameCore::AI::ValueHorizon::STANDARD),
               owner, other, &other.GetDiplomaticAI().GetInfluenceModifiers()) -
           currentValue;
}

// Linux XP2 RVA 0x208be20
bool GrantInfluenceEvaluator::IsReady(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other, bool) {
    const Player::Influence & influence = owner.GetInfluence();
    return influence.CanGiveInfluence() && influence.GetTokensToGive() > 0 &&
        influence.CanGiveTokensToPlayer(other.GetID());
}

// Linux XP2 RVA 0x208be80
void GrantInfluenceEvaluator::TakeAction(
    GameCore::Player::Instance & owner, const GameCore::Player::Instance & other) {
    Player::Influence & influence = owner.EditInfluence();
    const int tokens = std::min(other.GetInfluence().GetMostTokensReceived() + 1, influence.GetTokensToGive());
    for (int i = 0; i < tokens; ++i) influence.GiveTokenToPlayer(other.GetID());
}

// Linux XP2 RVA 0x2092370
bool DefaultDiplomaticActionEvaluator::IsReady(
    const GameCore::Player::Instance &,
    const GameCore::Player::Instance &, bool) {
    return false;
}

extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_FORMAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_HOLY_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION;
extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR;

// Linux XP2 RVA 0x20889a0
GameCore::FixedPoint JointWarEvaluator::Desirability(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo) {
    const GameCore::Player::Diplomacy & ownerDiplomacy = owner.GetDiplomacy();
    const int hasDenouncedByTurn =
        GameCore::Context::Globals::GetGame()->GetCurrentGameTurn() - 5;

    GameCore::PlayerTypes highestThreatPlayer = static_cast<GameCore::PlayerTypes>(-1);
    for (int threat = 1;
         highestThreatPlayer == static_cast<GameCore::PlayerTypes>(-1) &&
         threat <= GameCore::Player::Manager::GetInstance().GetAliveMajorsCount();
         ++threat) {
        for (const GameCore::PlayerTypes & playerId :
             GameCore::Player::Manager::GetInstance().GetAliveMajorIDs()) {
            if (diplo->GetThreatRanking(playerId) != threat) continue;
            if (ownerDiplomacy.HasBeenDenouncedBy(playerId) ||
                ownerDiplomacy.GetDenouncedTurn(playerId) < hasDenouncedByTurn) {
                highestThreatPlayer = playerId;
                break;
            }
        }
    }

    const GameCore::Game::DiplomaticRelations & gameDiplomacy =
        GameCore::Game::DiplomaticRelations::Get();
    if (highestThreatPlayer != static_cast<GameCore::PlayerTypes>(-1) &&
        highestThreatPlayer != other.GetID()) {
        GameCore::FixedPoint warValue =
            diplo->GetDiploActionEvaluators()[static_cast<int>(highestThreatPlayer)].GetWarValue();
        warValue +=
            diplo->GetDiploActionEvaluators()[static_cast<int>(highestThreatPlayer)].GetWarCost();
        warValue += GameCore::AI::ValueManager::WarmongerCost(
            GameCore::WarTypes::JOINT_WAR, owner.GetGrandStrategicAI().GetPlayerDiscount(), 0,
            owner, highestThreatPlayer);
        if (warValue < GameCore::FixedPoint{0})
            warValue *= 0.5f;
        else
            warValue *= 1.5f;
        return warValue;
    }
    return 0;
}

// Linux XP2 RVA 0x2088bb0
bool JointWarEvaluator::IsReady(
    const GameCore::Player::Instance &,
    const GameCore::Player::Instance &, bool) {
    return false;
}

// Linux XP2 RVA 0x2088bd0
GameCore::FixedPoint JointWarEvaluator::EvaluateDeal(
    const GameCore::Player::Instance & a, const GameCore::Player::Instance & b,
    int & dealData, uint & secondData, GameCore::AI::DealDirection direction) {
    GameCore::PlayerTypes target = static_cast<GameCore::PlayerTypes>(dealData);
    if (target == static_cast<GameCore::PlayerTypes>(-1)) {
        if (direction == GameCore::AI::DealDirection::FROM_B_TO_A) return GameCore::AI::ValueManager::INVALID_PV;

        // Pick the most threatening player that the evaluating player is already hostile to.
        const auto & diplomacy = a.GetDiplomacy();
        const auto & diplomaticAI = a.GetDiplomaticAI();
        const int oldestDenouncement = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn() - 5;
        for (int rank = 1; target == static_cast<GameCore::PlayerTypes>(-1) &&
                           rank <= GameCore::Player::Manager::GetInstance().GetAliveMajorsCount(); ++rank) {
            for (const auto & player : GameCore::Player::Manager::GetInstance().GetAliveMajorIDs()) {
                if (diplomaticAI.GetThreatRanking(player) == rank &&
                    (diplomacy.HasBeenDenouncedBy(player) ||
                     (diplomacy.HasDenounced(player) && diplomacy.GetDenouncedTurn(player) < oldestDenouncement))) {
                    target = player;
                    break;
                }
            }
        }

        if (target == static_cast<GameCore::PlayerTypes>(-1) ||
            GameCore::Game::DiplomaticRelations::Get().IsAtWar(target, a.GetID()) ||
            GameCore::Game::DiplomaticRelations::Get().IsAtWar(target, b.GetID()))
            return GameCore::AI::ValueManager::INVALID_PV;
        const bool canDeclare =
            (a.GetDiplomacy().CanDeclareWarOn(target, GameCore::WarTypes::JOINT_WAR, true, false, -1, nullptr) &&
             b.GetDiplomacy().CanDeclareWarOn(target, GameCore::WarTypes::JOINT_WAR, true, false, -1, nullptr)) ||
            a.GetDiplomacy().CanDeclareWarOn(target, GameCore::WarTypes::JOINT_WAR, false, false, -1, nullptr) ||
            b.GetDiplomacy().CanDeclareWarOn(target, GameCore::WarTypes::JOINT_WAR, false, false, -1, nullptr);
        if (!canDeclare || GameCore::Game::DiplomaticRelations::Get().IsAllied(target, b.GetID()) || target == a.GetID() ||
            target == b.GetID()) return GameCore::AI::ValueManager::INVALID_PV;
        dealData = static_cast<int>(target);
    }

    if (!a.GetDiplomacy().HasMet(target)) return GameCore::AI::ValueManager::INVALID_PV;

    bool knowsCity = false;
    for (const auto & city : a.GetTargets().GetKnowledgeBase().GetKnownCities()) {
        if (city.GetOwner() == target) {
            knowsCity = true;
            break;
        }
    }
    if (!knowsCity) {
        if (direction == GameCore::AI::DealDirection::FROM_B_TO_A)
            return GameCore::AI::ValueManager::INVALID_PV * GameCore::FixedPoint(-1);
        return GameCore::AI::ValueManager::INVALID_PV;
    }

    if (direction == GameCore::AI::DealDirection::FROM_A_TO_B) {
        const GameCore::FixedPoint value =
            std::min(GameCore::AI::ValueManager::Value(GameCore::WarTypes::JOINT_WAR,
                                                       a.GetGrandStrategicAI().GetPlayerDiscount(), 5, a, target, false),
                     GameCore::FixedPoint(100));
        return value * GameCore::FixedPoint(-1);
    }
    if (secondData == static_cast<uint>(GameCore::WarTypes::NO_WAR)) {
        ::Types::Vector<GameCore::AI::DiplomaticActions, ::Types::LinearAlloc::Default<1, 0>> actions;
        actions.reserve(20);
        actions.push_back(INDEX_DIPLOACTION_DECLARE_FORMAL_WAR);
        actions.push_back(INDEX_DIPLOACTION_DECLARE_HOLY_WAR);
        actions.push_back(INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR);
        actions.push_back(INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR);
        actions.push_back(INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR);
        actions.push_back(INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR);
        actions.push_back(INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR);
        actions.push_back(INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR);
        actions.push_back(INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION);
        actions.push_back(INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR);
        GameCore::FixedPoint bestScore(0);
        const auto best = a.GetDiplomaticAI().GetBestAction(actions, target, true, false, &bestScore);
        if (best == INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR)
            secondData = static_cast<uint>(GameCore::WarTypes::SURPRISE_WAR);
        else if (best == INDEX_DIPLOACTION_DECLARE_FORMAL_WAR)
            secondData = static_cast<uint>(GameCore::WarTypes::FORMAL_WAR);
        else if (best == INDEX_DIPLOACTION_DECLARE_HOLY_WAR)
            secondData = static_cast<uint>(GameCore::WarTypes::HOLY_WAR);
        else if (best == INDEX_DIPLOACTION_DECLARE_LIBERATION_WAR)
            secondData = static_cast<uint>(GameCore::WarTypes::LIBERATION_WAR);
        else if (best == INDEX_DIPLOACTION_DECLARE_RECONQUEST_WAR)
            secondData = static_cast<uint>(GameCore::WarTypes::RECONQUEST_WAR);
        else if (best == INDEX_DIPLOACTION_DECLARE_PROTECTORATE_WAR)
            secondData = static_cast<uint>(GameCore::WarTypes::PROTECTORATE_WAR);
        else if (best == INDEX_DIPLOACTION_DECLARE_COLONIAL_WAR)
            secondData = static_cast<uint>(GameCore::WarTypes::COLONIAL_WAR);
        else if (best == INDEX_DIPLOACTION_DECLARE_TERRITORIAL_WAR)
            secondData = static_cast<uint>(GameCore::WarTypes::TERRITORIAL_WAR);
        else if (best == INDEX_DIPLOACTION_DECLARE_GOLDEN_AGE_WAR)
            secondData = static_cast<uint>(GameCore::WarTypes::GOLDEN_AGE_WAR);
        else if (best == INDEX_DIPLOACTION_DECLARE_WAR_OF_RETRIBUTION)
            secondData = static_cast<uint>(GameCore::WarTypes::WAR_OF_RETRIBUTION);
        else if (best == INDEX_DIPLOACTION_DECLARE_IDEOLOGICAL_WAR)
            secondData = static_cast<uint>(GameCore::WarTypes::IDEOLOGICAL_WAR);
        return bestScore;
    }
    return std::min(GameCore::AI::ValueManager::Value(GameCore::WarTypes::JOINT_WAR,
                                                      a.GetGrandStrategicAI().GetPlayerDiscount(), 5, a, target,
                                                      false),
                    GameCore::FixedPoint(100));
}

// Linux XP2 RVA 0x208c090
bool KeepPromiseDontConvertEvaluator::IsReady(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other, bool) {
    int turnPromiseMade = -1;
    return !other.GetDiplomacy().IsPromiseMade(
        owner.GetID(), PromiseTypes::PROMISE_DONT_CONVERT_MY_CITIES, &turnPromiseMade, nullptr, nullptr);
}

// Linux XP2 RVA 0x208c190
bool KeepPromiseDontDigArtifactsEvaluator::IsReady(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other, bool) {
    int turnPromiseMade = -1;
    return !other.GetDiplomacy().IsPromiseMade(
        owner.GetID(), PromiseTypes::PROMISE_DONT_DIG_UP_MY_ARTIFACTS, &turnPromiseMade, nullptr, nullptr);
}

// Linux XP2 RVA 0x208c290
bool KeepPromiseDontSettleTooNearEvaluator::IsReady(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other, bool) {
    int turnPromiseMade = -1;
    return !other.GetDiplomacy().IsPromiseMade(
        owner.GetID(), PromiseTypes::PROMISE_DONT_SETTLE_NEAR_ME, &turnPromiseMade, nullptr, nullptr);
}

// Linux XP2 RVA 0x208bf90
bool KeepPromiseDontSpyEvaluator::IsReady(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other, bool) {
    int turnPromiseMade = -1;
    return other.GetDiplomacy().IsPromiseMade(
        owner.GetID(), PromiseTypes::PROMISE_DONT_SPY_ON_ME, &turnPromiseMade, nullptr, nullptr);
}

extern DiplomaticActions INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR;

// Linux XP2 RVA 0x208b840
GameCore::FixedPoint SurpriseWarEvaluator::Desirability(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    const GameCore::AI::Diplomatic * diplo,
    GameCore::WarTypes warType) {
    if (other.IsMajor()) {
        const int numCurrentWars = owner.GetDiplomacy().NumMajorCivWars();
        if (numCurrentWars > 1) return GameCore::FixedPoint(-1);
    }

    GameCore::AI::DiplomaticPreference actionFavorability =
        diplo->GetActionDesirability(INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR);
    if (actionFavorability == GameCore::AI::DiplomaticPreference::NEUTRAL) {
        actionFavorability = diplo->GetPartnerActionPreference(
            other.GetID(), INDEX_DIPLOACTION_DECLARE_SURPRISE_WAR);
    }
    if (actionFavorability == GameCore::AI::DiplomaticPreference::DISFAVORED) {
        return GameCore::AI::ValueManager::INVALID_PV;
    }

    GameCore::FixedPoint warValue = GameCore::AI::ValueManager::Value(
        GameCore::WarTypes::SURPRISE_WAR,
        owner.GetGrandStrategicAI().GetPlayerDiscount(), 5, owner, other.GetID(),
        actionFavorability == GameCore::AI::DiplomaticPreference::FAVORED);
    const int opponentThreat = diplo->GetThreatRanking(other.GetID());
    if (opponentThreat == 1 || opponentThreat <= diplo->GetNumMajorsMet() * 0.25f) {
        warValue = std::max(warValue, GameCore::FixedPoint{5});
    }
    return warValue;
}

// Linux XP2 RVA 0x208b9c0
bool SurpriseWarEvaluator::IsReady(
    const GameCore::Player::Instance & owner,
    const GameCore::Player::Instance & other,
    bool isPrepped,
    GameCore::WarTypes) {
    if (owner.GetDiplomacy().CanDeclareWarOn(
            other.GetID(), GameCore::WarTypes::SURPRISE_WAR,
            false, false, -1, nullptr)) {
        if (!isPrepped || owner.GetMilitaryAI().HasOperationAgainst(
                other.GetID(), true, 2,
                GameCore::AI::Operation::OP_NONWAR_TARGET_POSITION))
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x208ba50
void SurpriseWarEvaluator::PrepareAction(
    GameCore::Player::Instance & owner, const GameCore::Player::Instance & other) {
    const int majorCount = Player::Manager::GetInstance().GetAliveMajorsCount();
    int warCount = 0;
    for (const PlayerTypes majorId : Player::Manager::GetInstance().GetAliveMajorIDs()) {
        if (majorId != owner.GetID() &&
            (owner.GetDiplomacy().IsAtWarWith(majorId) || owner.GetMilitaryAI().IsPreparingForWarWith(majorId)))
            ++warCount;
    }
    if (warCount > majorCount >> 1) return;
    if (owner.GetDiplomacy().HasDeclaredFriendship(other.GetID())) return;
    if (owner.GetDiplomacy().HasAllied(other.GetID())) return;
    owner.GetMilitaryAI().PrepareForWarWith(other.GetID(), true);
}

// Linux XP2 RVA 0x20893e0
bool ThirdPartyWarEvaluator::IsReady(
    const GameCore::Player::Instance &,
    const GameCore::Player::Instance &, bool) {
    return false;
}

// Linux XP2 RVA 0x2089400
GameCore::FixedPoint ThirdPartyWarEvaluator::EvaluateDeal(
    const GameCore::Player::Instance & a, const GameCore::Player::Instance &,
    int & dealData, uint & secondData, GameCore::AI::DealDirection direction) {
    const GameCore::PlayerTypes target = static_cast<GameCore::PlayerTypes>(dealData);
    const GameCore::WarTypes warType = static_cast<GameCore::WarTypes>(secondData);
    if (target == static_cast<GameCore::PlayerTypes>(-1) || warType == GameCore::WarTypes::NO_WAR) {
        if (direction == GameCore::AI::DealDirection::FROM_B_TO_A) return GameCore::AI::ValueManager::INVALID_PV;
        return GameCore::AI::ValueManager::INVALID_PV * GameCore::FixedPoint(-1);
    }
    bool knowsCity = false;
    for (const auto & city : a.GetTargets().GetKnowledgeBase().GetKnownCities()) {
        if (city.GetOwner() == target) {
            knowsCity = true;
            break;
        }
    }
    if (knowsCity || a.GetDiplomacy().IsAtWarWith(target)) {
        const GameCore::FixedPoint formalValue = GameCore::AI::ValueManager::Value(
            GameCore::WarTypes::FORMAL_WAR, a.GetGrandStrategicAI().GetPlayerDiscount(), 5, a, target, false);
        if (direction == GameCore::AI::DealDirection::FROM_A_TO_B) {
            const GameCore::FixedPoint value = GameCore::AI::ValueManager::Value(
                warType, a.GetGrandStrategicAI().GetPlayerDiscount(), 5, a, target, false);
            if (formalValue < GameCore::FixedPoint(0)) return -value;
            return std::max(formalValue * GameCore::FixedPoint(0.5f) - value,
                            GameCore::FixedPoint(100) * GameCore::FixedPoint(-1));
        }
        const GameCore::FixedPoint value = GameCore::AI::ValueManager::Value(
            warType, a.GetGrandStrategicAI().GetPlayerDiscount(), 5, a, target, false);
        if (formalValue < GameCore::FixedPoint(0))
            return std::max(value, GameCore::FixedPoint(100) * GameCore::FixedPoint(-1));
        return value - formalValue;
    }
    if (direction == GameCore::AI::DealDirection::FROM_B_TO_A) return GameCore::AI::ValueManager::INVALID_PV;
    return GameCore::AI::ValueManager::INVALID_PV * GameCore::FixedPoint(-1);
}

} // namespace GameCore::AI

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "Reconstruction/inc/GameEffects/Serialization/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/InstanceData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/InstanceState.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Manager.auto.inl"

namespace Serialization {

// Linux XP2 RVA 0x2083d80
::Serialization::OStream & operator<<(::Serialization::OStream & out, const GameCore::AI::DiplomaticPreference & preference) {
    const int value = static_cast<int>(preference);
    out << value;
    return out;
}

// Linux XP2 RVA 0x2083db0
IStream& operator>>(IStream& stream, GameCore::AI::DiplomaticPreference& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::AI::DiplomaticPreference>(raw);
    return stream;
}

} // namespace Serialization

namespace GameCore::AI {

extern AiTargetType TARGET_ENEMY_COMBAT_DISTRICT;

// Linux XP2 RVA 0x2086db0
GameCore::FixedPoint PeaceDealValue(const GameCore::Player::Instance & owner,
                                    const GameCore::Player::Instance & other,
                                    const GameCore::AI::Diplomatic * diplo) {
    GameCore::FixedPoint peaceValue(0);
    const GameCore::Emergency::Instance *const currentEmergency =
        GameCore::Emergency::Manager::Get().GetEmergency(
            other.GetID(), static_cast<GameCore::EmergencyTypes>(-1));

    if (currentEmergency != nullptr && !currentEmergency->IsComplete()) {
        const GameCore::FixedPoint discount = owner.GetGrandStrategicAI().GetPlayerDiscount();
        bool ignoreFavoredEmergency = false;
        peaceValue -= GameCore::AI::ValueManager::Value(
            currentEmergency->GetType(), discount, 0,
            currentEmergency->GetTurnsRemaining(), owner, other.GetID(), ignoreFavoredEmergency);
    } else if (owner.GetMilitaryAI().HasActiveOperationAgainst(
                   other.GetID(), true, GameCore::PlotCoord(), 5)) {
        for (const auto & operation : owner.GetMilitaryAI().GetAllOperations()) {
            if (operation.GetEnemyPlayer() != other.GetID()) continue;
            if (operation.GetTargetType() != TARGET_ENEMY_COMBAT_DISTRICT) continue;

            const GameCore::Map::Plot::Instance *targetPoint =
                GameCore::Context::Globals::GetMap()->GetPlot(operation.GetTargetPoint());
            const GameCore::Player::CityID enemyCityId =
                targetPoint->GetCityAttributes().GetOwningCity();
            if (!enemyCityId.IsValid()) continue;

            const GameCore::AI::CityKnowledge *const cityKnowledge =
                owner.GetTargets().GetKnowledgeBase().GetKnownCity(enemyCityId);
            if (!cityKnowledge) continue;

            peaceValue -=
                GameCore::AI::ValueManager::CityValue(*cityKnowledge, &owner);
        }
    }

    const int MAJOR_WAR_BIAS = 10;
    const int MINOR_WAR_BIAS = 5;
    for (const auto & player : GameCore::Player::Manager::GetInstance().GetAliveMajorIDs()) {
        if (player != owner.GetID() && player != other.GetID() && owner.IsAtWarWith(player)) {
            peaceValue += GameCore::FixedPoint(MAJOR_WAR_BIAS);
        }
    }
    for (const auto & player : GameCore::Player::Manager::GetInstance().GetAliveMinorIDs()) {
        if (player != owner.GetID() && player != other.GetID() && owner.IsAtWarWith(player)) {
            peaceValue += GameCore::FixedPoint(MINOR_WAR_BIAS);
        }
    }

    const int MINIMUM_SCORE = 50;
    GameCore::FixedPoint warTrack = owner.GetTargets().GetKnowledgeBase()
        .GetWarKnowledge(other.GetID()).CurrentWarScore();
    if (currentEmergency != nullptr && !currentEmergency->IsComplete()) {
        warTrack = std::max(warTrack, GameCore::FixedPoint(0));
    }
    if (warTrack.Abs() > GameCore::FixedPoint(MINIMUM_SCORE)) {
        peaceValue -= warTrack;
    }

    const int currentWeariness = owner.GetDiplomacy().GetWarWearinessFrom(other.GetID());
    if (GameCore::Context::Globals::GetParameters()->WAR_WEARINESS_POINTS_FOR_AMENITY_LOSS() > 0) {
        const int currentLostAmenities = currentWeariness /
            GameCore::Context::Globals::GetParameters()->WAR_WEARINESS_POINTS_FOR_AMENITY_LOSS();
        if (currentLostAmenities > 0) {
            const int postPeaceWeariness =
                std::max(0, currentWeariness -
                    GameCore::Context::Globals::GetParameters()->WAR_WEARINESS_DECAY_PEACE_DECLARED()) /
                GameCore::Context::Globals::GetParameters()->WAR_WEARINESS_POINTS_FOR_AMENITY_LOSS();
            if (postPeaceWeariness > 0) {
                GameCore::FixedPoint amenityValue(0);
                for (const auto & city : owner.GetCities()) {
                    amenityValue = std::max(amenityValue,
                        GameCore::AI::ValueManager::AmenityValue(
                            owner, city, postPeaceWeariness,
                            owner.GetGrandStrategicAI().GetPlayerDiscount(), 0, 75));
                }
                peaceValue += amenityValue;
            }
            const int instantGainAmenities = currentLostAmenities - postPeaceWeariness;
            if (instantGainAmenities > 0) {
                GameCore::FixedPoint amenityValue(0);
                for (const auto & city : owner.GetCities()) {
                    amenityValue = std::max(amenityValue,
                        GameCore::AI::ValueManager::AmenityValue(
                            owner, city, instantGainAmenities,
                            owner.GetGrandStrategicAI().GetPlayerDiscount(), 37, 75));
                }
                peaceValue += amenityValue;
            }
        }
    }

    for (const auto & city : owner.GetCities()) {
        if (city.GetOriginalOwner() == other.GetID() && city.IsOccupied(true)) {
            const GameCore::AI::CityKnowledge *const cityKnowledge =
                owner.GetTargets().GetKnowledgeBase().GetKnownCity(city.GetComponentID());
            if (cityKnowledge) {
                peaceValue += GameCore::AI::ValueManager::CityValue(*cityKnowledge, &owner);
            }
        }
    }

    bool occupiesMyCity = false;
    for (const auto & city : other.GetCities()) {
        if (city.GetOriginalOwner() == owner.GetID() && city.IsOccupied(true)) {
            occupiesMyCity = true;
            break;
        }
    }
    if (!occupiesMyCity) {
        if (warTrack < GameCore::FixedPoint(0))
            peaceValue = std::min(peaceValue, warTrack.Abs());
        else
            peaceValue = std::min(peaceValue, GameCore::FixedPoint(0));
    }

    const int NO_NUKE_PENALTY = 1000;
    if (owner.GetStats().GetOtherPlayerKnownWMDCount(other.GetID()) > 0 ||
        owner.GetDiplomacy().NukesUsedAgainstMe(other.GetID()) > 0) {
        if (owner.GetWMDs().GetAllWMDCounts() == 0) {
            peaceValue += GameCore::FixedPoint(NO_NUKE_PENALTY);
        }
        peaceValue = std::max(GameCore::FixedPoint(0), peaceValue);
    } else if (owner.GetWMDs().GetAllWMDCounts() > 0 &&
               owner.GetStats().GetOtherPlayerKnownWMDCount(other.GetID()) == 0) {
        peaceValue = std::min(GameCore::FixedPoint(0), peaceValue);
    }
    return peaceValue;
}

// Linux XP2 RVA 0x2084460
AutoVariableString ActionEvalVector::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text.sprintf("Updated=%i, Actions=", m_isUpdated);
    text << m_actions;
    return text;
}

} // namespace GameCore::AI

namespace GameCore::AI::DiploActions {

// Linux XP2 RVA 0x20849e0
GameCore::FixedPoint GetThreatValue(const GameCore::Player::Instance &,
                                   const GameCore::Player::Instance & b,
                                   const GameCore::AI::Diplomatic * diplo,
                                   GameCore::AI::DiplomaticActions action,
                                   GameCore::AI::DiploActions::ActionScaling scaling,
                                   bool isPositive) {
    auto actionFavorability = diplo->GetActionDesirability(action);
    if (actionFavorability == DiplomaticPreference::NEUTRAL)
        actionFavorability = diplo->GetPartnerActionPreference(static_cast<PlayerTypes>(b.GetID()), action);
    if ((actionFavorability == DiplomaticPreference::FAVORED && !isPositive) ||
        (actionFavorability == DiplomaticPreference::DISFAVORED && isPositive))
        return FixedPoint{0};

    FixedPoint threat = diplo->GetThreatValue(static_cast<PlayerTypes>(b.GetID()));
    if (threat == FixedPoint{0}) return FixedPoint{0};

    const int ranking = diplo->GetThreatRanking(static_cast<PlayerTypes>(b.GetID()));
    const int numMajorsTotal = diplo->GetNumMajorsMet();
    int cutoff = 1;
    FixedPoint maxThreatValue{0};
    FixedPoint threatValue{0};
    switch (scaling) {
    case ActionScaling::MINOR:
        cutoff = static_cast<int>(std::ceil(numMajorsTotal * 0.25f));
        maxThreatValue = 10;
        break;
    case ActionScaling::MODERATE:
        cutoff = static_cast<int>(std::ceil(numMajorsTotal * 0.5f));
        maxThreatValue = 20;
        break;
    case ActionScaling::MAJOR:
        cutoff = numMajorsTotal;
        maxThreatValue = 40;
        break;
    }
    if (cutoff >= ranking)
        threatValue = maxThreatValue * FixedPoint{cutoff + 1 - ranking} / FixedPoint{cutoff};
    if (!isPositive) threatValue *= FixedPoint{-1};
    return threatValue;
}

// Linux XP2 RVA 0x2084be0
GameCore::FixedPoint GetTrustValue(const GameCore::Player::Instance &,
                                  const GameCore::Player::Instance & b,
                                  const GameCore::AI::Diplomatic * diplo,
                                  GameCore::AI::DiplomaticActions action,
                                  GameCore::AI::DiploActions::ActionScaling scaling,
                                  bool isPositive) {
    FixedPoint baseTrust = diplo->GetTrustValue(static_cast<PlayerTypes>(b.GetID()));
    auto actionFavorability = diplo->GetActionDesirability(action);
    if (actionFavorability == DiplomaticPreference::NEUTRAL)
        actionFavorability = diplo->GetPartnerActionPreference(static_cast<PlayerTypes>(b.GetID()), action);
    if ((baseTrust > FixedPoint{0}) == isPositive) {
        if (actionFavorability == DiplomaticPreference::DISFAVORED) return FixedPoint{0};
    } else if (actionFavorability == DiplomaticPreference::FAVORED) {
        return FixedPoint{0};
    }

    FixedPoint scaleValue{
        scaling == ActionScaling::MINOR ? 10 : scaling == ActionScaling::MODERATE ? 20 : 40};
    auto trustValue = baseTrust * FixedPoint{0.02f} * scaleValue;
    trustValue = std::max(trustValue, -scaleValue);
    trustValue = std::min(trustValue, scaleValue);
    if (!isPositive) trustValue *= FixedPoint{-1};
    return trustValue;
}

} // namespace GameCore::AI::DiploActions
