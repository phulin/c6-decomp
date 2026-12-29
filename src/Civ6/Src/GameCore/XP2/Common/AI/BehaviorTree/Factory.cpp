#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Factory.h"
#include "Reconstruction/inc/GameCore/AI/BehaviorTree/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BehaviorTree.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Gossip_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.parts/BehaviorTree.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.parts/BoostSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/CollectionIndexData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiCongressSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiUnitEfficiency.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiProjectModifiers.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.parts/TriggeredTreeInfo.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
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
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.inl"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/String/Common/String_Palette.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_List.inl"
#include "CivTech/Libs/Types/Types_BitField.parts/DynamicBitField.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.parts/BehaviorTree.auto.inl"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/CitySiteEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/MayhemTracker.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BehaviorTree.parts/BehaviorTree.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Factory.inl"
#include <algorithm>

// The local lookup vectors retain cleanup on partial array construction
// (0x26e18a4) and on allocator failure in their destructor (0x26e1900).

namespace Platform {
double strtod(const char*, char**);
long strtol(const char*, char**, int);
}

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26e0220
const Factory & Factory::Get() {
    const Factory * pkComponent = static_cast<const Factory *>(
        GameCore::Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
    return *pkComponent;
}

// Linux XP2 RVA 0x26e02e0
GameCore::AI::BehaviorTree::Factory * Factory::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Factory.cpp",
        27, 51, 0) Factory;
}

// Linux XP2 RVA 0x26e0d00
void Factory::Uninitialize() {
    Reset();
}

// Linux XP2 RVA 0x26e0260
void Factory::RegisterComponent(const char * pszComponentID,
                                GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = GameCore::Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = GameCore::Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x26e0d10
void Factory::Reset() {
    m_treeCountQuery.reset();
    m_treeNodesQuery.reset();
    m_treeNodeDataQuery.reset();
    delete [] m_protoypeBehaviorTrees;
    m_protoypeBehaviorTrees = nullptr;
}

// Linux XP2 RVA 0x26e0450
void Factory::Initialize(GameCore::Game::IInstance * pkParent) {
    Reset();
    if (!GameCore::AI::GlobalAi::IsInstanced(pkParent)) return;
    if (!GameCore::AI::GlobalAi::Get(pkParent).IsInitialized()) return;

    ::Database::IDatabaseConnection1 * connection =
        GameCore::Context::Globals::GetContext()->GetGameplayDatabase();
    m_treeCountQuery.reset(connection->Query(
        "SELECT COUNT(*) AS NumberOfNodes FROM BehaviorTreeNodes BTN INNER JOIN BehaviorTrees BT "
        "ON BT.TreeName = BTN.TreeName WHERE BT.TreeName = ?", -1));
    m_treeNodesQuery.reset(connection->Query(
        "SELECT BTN.NodeId, BTN.JumpTo, ND.NodeType, ND.ShapeId, BTN.TreeName FROM BehaviorTreeNodes BTN "
        "INNER JOIN NodeDefinitions ND ON BTN.NodeType = ND.NodeType WHERE BTN.TreeName = ? ORDER BY BTN.NodeId", -1));
    m_treeNodeDataQuery.reset(connection->Query(
        "SELECT TD.DefnId, DT.DataId, TD.Tag, TD.DefaultData FROM TreeData TD "
        "INNER JOIN BehaviorTreeNodes BTN ON BTN.NodeId = TD.NodeId AND BTN.TreeName = TD.TreeName "
        "INNER JOIN NodeDataDefinitions NDD ON NDD.DefnId = TD.DefnId AND NDD.NodeType = BTN.NodeType "
        "INNER JOIN DataTypes DT ON DT.TypeName = NDD.DataType WHERE TD.NodeId = ? AND TD.TreeName = ? "
        "AND TD.ParentTag IS NULL ORDER BY TD.DefnId", -1));

    const GameCore::Definition::DefinitionCollection<GameCore::Definition::BehaviorTree> & treeDefs =
        GameCore::Definitions::GetBehaviorTreeDefinitions();
    m_protoypeBehaviorTrees = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Factory.cpp",
        60, 51, 0) BehaviorTree[treeDefs.GetCount()];
    for (const auto & treeDef : treeDefs) {
        CreateBehaviorTree(m_protoypeBehaviorTrees[treeDef->GetCollectionIndex()],
                           treeDef->GetTreeName(), "PROTOTYPE TREE", "",
                           m_prototypeManager, nullptr, nullptr);
    }
}

// Linux XP2 RVA 0x26e0de0
void Factory::CopyBehaviorTree(BehaviorTree & newTree, const ::String::Basic & treeName,
                               const ::String::Basic & ownerName,
                               Manager & newTreeManager) const {
    const GameCore::Definition::DefinitionCollection<GameCore::Definition::BehaviorTree> & treeDefs =
        GameCore::Definitions::GetBehaviorTreeDefinitions();
    uint nameHash = GameCore::Utilities::MakeHash(treeName.c_str());
    const auto treeDef = std::find_if(treeDefs.begin(), treeDefs.end(),
        [nameHash](const GameCore::Definition::BehaviorTree * definition) {
            return definition->GetTreeNameHash() == nameHash;
        });
    if (treeDef == treeDefs.end()) return;

    const BehaviorTree & prototype =
        m_protoypeBehaviorTrees[(*treeDef)->GetCollectionIndex()];
    newTree.Initialize(prototype.m_numNodes.get(), newTreeManager, false);
    CopyAssignment(newTree.m_ownerName, ownerName);
    CopyAssignment(newTree.m_name, treeName);
    CopyAssignment(newTree.m_decisionStates, prototype.m_decisionStates.get());
    CopyAssignment(newTree.m_actionStates, prototype.m_actionStates.get());

    struct DataIndexLookup {
        uint oldIndex;
        int newIndex;
        DataIndexLookup() : oldIndex(static_cast<uint>(-1)), newIndex(-1) {}
    };
    ::Types::Vector<DataIndexLookup, ::Types::LinearAlloc::Default<1, 0> > dataChanges[12];

    CopyAssignment(newTree.m_definitions, prototype.m_definitions.get());
    for (uint i = 0; i < prototype.m_definitions.get().size(); ++i) {
        const NodeDefinition & curDef = prototype.m_definitions.get()[i];
        NodeDefinition & newDef = newTree.m_definitions.edit()[i];
        for (uint data = 0; data < 9; ++data) {
            const SharedData<void *> & curData = curDef.Data.GetData.Get[data];
            if (!curData.m_storage) continue;

            const int curDataType = curData.m_dataType;
            ::Types::Vector<DataIndexLookup, ::Types::LinearAlloc::Default<1, 0> > & dataChangeForType =
                dataChanges[curDataType];
            uint oldIndex = curData.m_index;
            DataIndexLookup * const existingChange = std::find_if(
                dataChangeForType.begin(), dataChangeForType.end(),
                [oldIndex](const DataIndexLookup & change) {
                    return change.oldIndex == oldIndex;
                });
            bool needsNewIndex = existingChange == dataChangeForType.end();
            bool hasNewData = false;
            int newIndex;

            switch (curDataType) {
            case static_cast<int>(DataTypes::UNIT_LIST): {
                BlackboardVector<UnitPriorityList> * curList =
                    newTreeManager.EditBlackboard().GetList<UnitPriorityList>(
                        static_cast<DataTypes>(curDataType));
                if (needsNewIndex) {
                    const BlackboardVector<UnitPriorityList> * oldList =
                        m_prototypeManager.GetBlackboard().GetList<UnitPriorityList>(
                            static_cast<DataTypes>(curDataType));
                    newIndex = newTreeManager.EditBlackboard().GetList<UnitPriorityList>(
                        static_cast<DataTypes>(curDataType))->emplace((*oldList)[oldIndex]);
                    hasNewData = true;
                } else {
                    newIndex = existingChange->newIndex;
                }
                newDef.Get<UnitPriorityList>(data).Initialize(curList, 0, newIndex);
                break;
            }
            case static_cast<int>(DataTypes::TECH_LIST): {
                BlackboardVector<TechPriorityList> * curList =
                    newTreeManager.EditBlackboard().GetList<TechPriorityList>(
                        static_cast<DataTypes>(curDataType));
                if (needsNewIndex) {
                    const BlackboardVector<TechPriorityList> * oldList =
                        m_prototypeManager.GetBlackboard().GetList<TechPriorityList>(
                            static_cast<DataTypes>(curDataType));
                    newIndex = newTreeManager.EditBlackboard().GetList<TechPriorityList>(
                        static_cast<DataTypes>(curDataType))->emplace((*oldList)[oldIndex]);
                    hasNewData = true;
                } else {
                    newIndex = existingChange->newIndex;
                }
                newDef.Get<TechPriorityList>(data).Initialize(curList, 1, newIndex);
                break;
            }
            case static_cast<int>(DataTypes::BUILDING_LIST): {
                BlackboardVector<BuildingPriorityList> * curList =
                    newTreeManager.EditBlackboard().GetList<BuildingPriorityList>(
                        static_cast<DataTypes>(curDataType));
                if (needsNewIndex) {
                    const BlackboardVector<BuildingPriorityList> * oldList =
                        m_prototypeManager.GetBlackboard().GetList<BuildingPriorityList>(
                            static_cast<DataTypes>(curDataType));
                    newIndex = newTreeManager.EditBlackboard().GetList<BuildingPriorityList>(
                        static_cast<DataTypes>(curDataType))->emplace((*oldList)[oldIndex]);
                    hasNewData = true;
                } else {
                    newIndex = existingChange->newIndex;
                }
                newDef.Get<BuildingPriorityList>(data).Initialize(curList, 2, newIndex);
                break;
            }
            case static_cast<int>(DataTypes::INT_DATA): {
                BlackboardVector<int> * curList =
                    newTreeManager.EditBlackboard().GetList<int>(
                        static_cast<DataTypes>(curDataType));
                if (needsNewIndex) {
                    const BlackboardVector<int> * oldList =
                        m_prototypeManager.GetBlackboard().GetList<int>(
                            static_cast<DataTypes>(curDataType));
                    newIndex = newTreeManager.EditBlackboard().GetList<int>(
                        static_cast<DataTypes>(curDataType))->emplace((*oldList)[oldIndex]);
                    hasNewData = true;
                } else {
                    newIndex = existingChange->newIndex;
                }
                newDef.Get<int>(data).Initialize(curList, 3, newIndex);
                break;
            }
            case static_cast<int>(DataTypes::BOOL_DATA): {
                BlackboardVector<bool> * curList =
                    newTreeManager.EditBlackboard().GetList<bool>(
                        static_cast<DataTypes>(curDataType));
                if (needsNewIndex) {
                    const BlackboardVector<bool> * oldList =
                        m_prototypeManager.GetBlackboard().GetList<bool>(
                            static_cast<DataTypes>(curDataType));
                    newIndex = newTreeManager.EditBlackboard().GetList<bool>(
                        static_cast<DataTypes>(curDataType))->emplace((*oldList)[oldIndex]);
                    hasNewData = true;
                } else {
                    newIndex = existingChange->newIndex;
                }
                newDef.Get<bool>(data).Initialize(curList, 4, newIndex);
                break;
            }
            case static_cast<int>(DataTypes::MAP_POINT_DATA): {
                BlackboardVector<PlotCoord> * curList =
                    newTreeManager.EditBlackboard().GetList<PlotCoord>(
                        static_cast<DataTypes>(curDataType));
                if (needsNewIndex) {
                    const BlackboardVector<PlotCoord> * oldList =
                        m_prototypeManager.GetBlackboard().GetList<PlotCoord>(
                            static_cast<DataTypes>(curDataType));
                    newIndex = newTreeManager.EditBlackboard().GetList<PlotCoord>(
                        static_cast<DataTypes>(curDataType))->emplace((*oldList)[oldIndex]);
                    hasNewData = true;
                } else {
                    newIndex = existingChange->newIndex;
                }
                newDef.Get<PlotCoord>(data).Initialize(curList, 5, newIndex);
                break;
            }
            case static_cast<int>(DataTypes::STRING_DATA): {
                BlackboardVector<::String::Basic> * curList =
                    newTreeManager.EditBlackboard().GetList<::String::Basic>(
                        static_cast<DataTypes>(curDataType));
                if (needsNewIndex) {
                    const BlackboardVector<::String::Basic> * oldList =
                        m_prototypeManager.GetBlackboard().GetList<::String::Basic>(
                            static_cast<DataTypes>(curDataType));
                    newIndex = newTreeManager.EditBlackboard().GetList<::String::Basic>(
                        static_cast<DataTypes>(curDataType))->emplace((*oldList)[oldIndex]);
                    hasNewData = true;
                } else {
                    newIndex = existingChange->newIndex;
                }
                newDef.Get<::String::Basic>(data).Initialize(curList, 6, newIndex);
                break;
            }
            case static_cast<int>(DataTypes::IMPROVEMENT_LIST): {
                BlackboardVector<ImprovementPriorityList> * curList =
                    newTreeManager.EditBlackboard().GetList<ImprovementPriorityList>(
                        static_cast<DataTypes>(curDataType));
                if (needsNewIndex) {
                    const BlackboardVector<ImprovementPriorityList> * oldList =
                        m_prototypeManager.GetBlackboard().GetList<ImprovementPriorityList>(
                            static_cast<DataTypes>(curDataType));
                    newIndex = newTreeManager.EditBlackboard().GetList<ImprovementPriorityList>(
                        static_cast<DataTypes>(curDataType))->emplace((*oldList)[oldIndex]);
                    hasNewData = true;
                } else {
                    newIndex = existingChange->newIndex;
                }
                newDef.Get<ImprovementPriorityList>(data).Initialize(curList, 7, newIndex);
                break;
            }
            case static_cast<int>(DataTypes::ID_LIST): {
                BlackboardVector<IdPriorityList> * curList =
                    newTreeManager.EditBlackboard().GetList<IdPriorityList>(
                        static_cast<DataTypes>(curDataType));
                if (needsNewIndex) {
                    const BlackboardVector<IdPriorityList> * oldList =
                        m_prototypeManager.GetBlackboard().GetList<IdPriorityList>(
                            static_cast<DataTypes>(curDataType));
                    newIndex = newTreeManager.EditBlackboard().GetList<IdPriorityList>(
                        static_cast<DataTypes>(curDataType))->emplace((*oldList)[oldIndex]);
                    hasNewData = true;
                } else {
                    newIndex = existingChange->newIndex;
                }
                newDef.Get<IdPriorityList>(data).Initialize(curList, 8, newIndex);
                break;
            }
            case static_cast<int>(DataTypes::FIXED_POINT_DATA): {
                BlackboardVector<FixedPointT<8> > * curList =
                    newTreeManager.EditBlackboard().GetList<FixedPointT<8> >(
                        static_cast<DataTypes>(curDataType));
                if (needsNewIndex) {
                    const BlackboardVector<FixedPointT<8> > * oldList =
                        m_prototypeManager.GetBlackboard().GetList<FixedPointT<8> >(
                            static_cast<DataTypes>(curDataType));
                    newIndex = newTreeManager.EditBlackboard().GetList<FixedPointT<8> >(
                        static_cast<DataTypes>(curDataType))->emplace((*oldList)[oldIndex]);
                    hasNewData = true;
                } else {
                    newIndex = existingChange->newIndex;
                }
                newDef.Get<FixedPointT<8> >(data).Initialize(curList, 9, newIndex);
                break;
            }
            case static_cast<int>(DataTypes::DISTRICT_LIST): {
                BlackboardVector<DistrictPriorityList> * curList =
                    newTreeManager.EditBlackboard().GetList<DistrictPriorityList>(
                        static_cast<DataTypes>(curDataType));
                if (needsNewIndex) {
                    const BlackboardVector<DistrictPriorityList> * oldList =
                        m_prototypeManager.GetBlackboard().GetList<DistrictPriorityList>(
                            static_cast<DataTypes>(curDataType));
                    newIndex = newTreeManager.EditBlackboard().GetList<DistrictPriorityList>(
                        static_cast<DataTypes>(curDataType))->emplace((*oldList)[oldIndex]);
                    hasNewData = true;
                } else {
                    newIndex = existingChange->newIndex;
                }
                newDef.Get<DistrictPriorityList>(data).Initialize(curList, 10, newIndex);
                break;
            }
            case static_cast<int>(DataTypes::CIVICS_LIST): {
                BlackboardVector<CivicPriorityList> * curList =
                    newTreeManager.EditBlackboard().GetList<CivicPriorityList>(
                        static_cast<DataTypes>(curDataType));
                if (needsNewIndex) {
                    const BlackboardVector<CivicPriorityList> * oldList =
                        m_prototypeManager.GetBlackboard().GetList<CivicPriorityList>(
                            static_cast<DataTypes>(curDataType));
                    newIndex = newTreeManager.EditBlackboard().GetList<CivicPriorityList>(
                        static_cast<DataTypes>(curDataType))->emplace((*oldList)[oldIndex]);
                    hasNewData = true;
                } else {
                    newIndex = existingChange->newIndex;
                }
                newDef.Get<CivicPriorityList>(data).Initialize(curList, 11, newIndex);
                break;
            }
            default:
                break;
            }

            if (hasNewData) {
                dataChangeForType.push_back();
                dataChangeForType.back().oldIndex = oldIndex;
                dataChangeForType.back().newIndex = newIndex;
            }
        }
    }
}

// Linux XP2 RVA 0x26e0750
void Factory::CreateBehaviorTree(BehaviorTree & tree, const ::String::Basic & treeName,
                                 const ::String::Basic & ownerName,
                                 const ::String::Basic & parentTreeName,
                                 Manager & treeManager, const char * parentTag,
                                 const char * dataTag) {
    GameCore::Context::Globals::GetContext()->GetGameplayDatabase();

    ::Database::IDatabaseQuery1 * pCountQuery = m_treeCountQuery.get();
    if (!pCountQuery) return;
    pCountQuery->Reset();
    pCountQuery->BindText(1, treeName.c_str(), -1);
    pCountQuery->Step();
    int numNodes = pCountQuery->GetInt(0);
    pCountQuery->Reset();
    ::Database::IDatabaseQuery1 * pQuery = m_treeNodesQuery.get();
    if (numNodes <= 0 || !pQuery) return;
    pQuery->Reset();
    pQuery->BindText(1, treeName.c_str(), -1);
    tree.Initialize(numNodes, treeManager, true);
    CopyAssignment(tree.m_ownerName, ownerName);
    if (parentTreeName.GetLength()) {
        tree.m_name.edit().Assign(parentTreeName);
        tree.m_name.edit().Append(':');
        tree.m_name.edit().Append(treeName);
    } else {
        CopyAssignment(tree.m_name, treeName);
    }

    int * dataJumps = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Factory.cpp",
        381, 51, 0) int[numNodes];
    int * lastSibling = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Factory.cpp",
        382, 51, 0) int[numNodes];

    int jumpIndex = 0;
    unsigned int curNode = 0;
    unsigned int parentIndex = 0;
    while (pQuery->Step()) {
        FactoryNodeDefinition node(pQuery);
        while (jumpIndex > 0 && node.NodeId >= jumpIndex) {
            tree.m_decisionStates.edit()[parentIndex].Jump = curNode;
            tree.m_decisionStates.edit()[parentIndex].LastChild = lastSibling[parentIndex];
            parentIndex = tree.m_decisionStates.edit()[parentIndex].Parent;
            jumpIndex = dataJumps[parentIndex];
        }

        tree.m_decisionStates.edit()[curNode].Parent = parentIndex;
        lastSibling[parentIndex] = curNode;
        if (node.NodeJump > node.NodeId) {
            tree.m_decisionStates.edit()[curNode].FirstChild = curNode + 1;
            tree.m_decisionStates.edit()[curNode].StartAt = curNode + 1;
            dataJumps[curNode] = node.NodeJump;
            parentIndex = curNode;
            jumpIndex = node.NodeJump;
        }

        tree.m_actionStates.edit()[curNode] = ACTION_STATE::BT_READY;
        tree.m_definitions.edit()[curNode].NodeType = static_cast<NODE_TYPE>(node.NodeType);
        tree.m_definitions.edit()[curNode].NodeShape = static_cast<NODE_SHAPE>(node.NodeShape);
        tree.m_definitions.edit()[curNode].NumSharedData = 0;

        ::Database::IDatabaseQuery1 * pDataQuery = m_treeNodeDataQuery.get();
        pDataQuery->Reset();
        pDataQuery->Bind(1, node.NodeId);
        pDataQuery->BindText(2, node.TreeName, -1);
        if (parentTag) pDataQuery->BindText(3, parentTag, -1);
        while (pDataQuery->Step()) {
            FactoryNodeData data(pDataQuery);
            InitializeData(data, tree.m_definitions.edit()[curNode],
                           treeManager.EditBlackboard(), dataTag);
        }
        pDataQuery->Reset();
        ++curNode;
    }
    pQuery->Reset();

    while (parentIndex) {
        tree.m_decisionStates.edit()[parentIndex].Jump = curNode;
        tree.m_decisionStates.edit()[parentIndex].LastChild = lastSibling[parentIndex];
        parentIndex = tree.m_decisionStates.edit()[parentIndex].Parent;
    }
    tree.m_decisionStates.edit()[0].Jump = curNode;
    tree.m_decisionStates.edit()[0].LastChild = lastSibling[0];

    delete [] dataJumps;
    delete [] lastSibling;
}

// Linux XP2 RVA 0x26e1fe0
Factory::FactoryNodeData::FactoryNodeData(::Database::IDatabaseQuery1 * query) {
    Index = query->GetInt(0);
    Type = query->GetInt(1);
    Tag = query->GetText(2);
    Default = query->GetText(3);
}

// Linux XP2 RVA 0x26e1f50
Factory::FactoryNodeDefinition::FactoryNodeDefinition(::Database::IDatabaseQuery1 * query) {
    NodeId = query->GetInt(0);
    NodeJump = query->GetInt(1);
    NodeType = int(Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash(query->GetText(2)))));
    NodeShape = query->GetInt(3);
    TreeName = query->GetText(4);
}

// Linux XP2 RVA 0x26e19a0
void Factory::InitializeData(FactoryNodeData& data, NodeDefinition& definition,
                             Blackboard& blackboard, const char* dataTag) {
    if ("Unused" == data.Tag) return;
    if (data.Tag.GetLength()) {
        if (dataTag) {
            data.Tag += ": ";
            data.Tag += dataTag;
        }
    } else if (!data.Default.GetLength()) {
        return;
    }

    ++definition.NumSharedData;
    switch (static_cast<DataTypes>(data.Type)) {
    case DataTypes::UNIT_LIST:
        definition.Get<UnitPriorityList>(data.Index).Initialize(
            blackboard.GetList<UnitPriorityList>(DataTypes::UNIT_LIST), static_cast<int>(DataTypes::UNIT_LIST),
            blackboard.Get<UnitPriorityList, DataTypes::UNIT_LIST>(data.Tag, nullptr));
        break;
    case DataTypes::TECH_LIST:
        definition.Get<TechPriorityList>(data.Index).Initialize(
            blackboard.GetList<TechPriorityList>(DataTypes::TECH_LIST), static_cast<int>(DataTypes::TECH_LIST),
            blackboard.Get<TechPriorityList, DataTypes::TECH_LIST>(data.Tag, nullptr));
        break;
    case DataTypes::BUILDING_LIST:
        definition.Get<BuildingPriorityList>(data.Index).Initialize(
            blackboard.GetList<BuildingPriorityList>(DataTypes::BUILDING_LIST), static_cast<int>(DataTypes::BUILDING_LIST),
            blackboard.Get<BuildingPriorityList, DataTypes::BUILDING_LIST>(data.Tag, nullptr));
        break;
    case DataTypes::INT_DATA:
        if (data.Default.GetLength()) {
            int def = static_cast<int>(Platform::strtol(data.Default.c_str(), nullptr, 10));
            definition.Get<int>(data.Index).Initialize(
                blackboard.GetList<int>(DataTypes::INT_DATA), static_cast<int>(DataTypes::INT_DATA),
                blackboard.Get<int, DataTypes::INT_DATA>(data.Tag, &def));
        } else {
            definition.Get<int>(data.Index).Initialize(
                blackboard.GetList<int>(DataTypes::INT_DATA), static_cast<int>(DataTypes::INT_DATA),
                blackboard.Get<int, DataTypes::INT_DATA>(data.Tag, nullptr));
        }
        break;
    case DataTypes::BOOL_DATA:
        if (data.Default.GetLength()) {
            bool def = true;
            if (data.Default == "0") def = false;
            definition.Get<bool>(data.Index).Initialize(
                blackboard.GetList<bool>(DataTypes::BOOL_DATA), static_cast<int>(DataTypes::BOOL_DATA),
                blackboard.Get<bool, DataTypes::BOOL_DATA>(data.Tag, &def));
        } else {
            definition.Get<bool>(data.Index).Initialize(
                blackboard.GetList<bool>(DataTypes::BOOL_DATA), static_cast<int>(DataTypes::BOOL_DATA),
                blackboard.Get<bool, DataTypes::BOOL_DATA>(data.Tag, nullptr));
        }
        break;
    case DataTypes::MAP_POINT_DATA:
        definition.Get<PlotCoord>(data.Index).Initialize(
            blackboard.GetList<PlotCoord>(DataTypes::MAP_POINT_DATA), static_cast<int>(DataTypes::MAP_POINT_DATA),
            blackboard.Get<PlotCoord, DataTypes::MAP_POINT_DATA>(data.Tag, nullptr));
        break;
    case DataTypes::STRING_DATA:
        definition.Get<String::Basic>(data.Index).Initialize(
            blackboard.GetList<String::Basic>(DataTypes::STRING_DATA), static_cast<int>(DataTypes::STRING_DATA),
            blackboard.Get<String::Basic, DataTypes::STRING_DATA>(data.Tag, &data.Default));
        break;
    case DataTypes::IMPROVEMENT_LIST:
        definition.Get<ImprovementPriorityList>(data.Index).Initialize(
            blackboard.GetList<ImprovementPriorityList>(DataTypes::IMPROVEMENT_LIST), static_cast<int>(DataTypes::IMPROVEMENT_LIST),
            blackboard.Get<ImprovementPriorityList, DataTypes::IMPROVEMENT_LIST>(data.Tag, nullptr));
        break;
    case DataTypes::ID_LIST:
        definition.Get<IdPriorityList>(data.Index).Initialize(
            blackboard.GetList<IdPriorityList>(DataTypes::ID_LIST), static_cast<int>(DataTypes::ID_LIST),
            blackboard.Get<IdPriorityList, DataTypes::ID_LIST>(data.Tag, nullptr));
        break;
    case DataTypes::FIXED_POINT_DATA:
        if (data.Default.GetLength()) {
            FixedPointT<8> def(0);
            def = static_cast<float>(Platform::strtod(data.Default.c_str(), nullptr));
            definition.Get<FixedPointT<8>>(data.Index).Initialize(
                blackboard.GetList<FixedPointT<8>>(DataTypes::FIXED_POINT_DATA), static_cast<int>(DataTypes::FIXED_POINT_DATA),
                blackboard.Get<FixedPointT<8>, DataTypes::FIXED_POINT_DATA>(data.Tag, &def));
        } else {
            definition.Get<FixedPointT<8>>(data.Index).Initialize(
                blackboard.GetList<FixedPointT<8>>(DataTypes::FIXED_POINT_DATA), static_cast<int>(DataTypes::FIXED_POINT_DATA),
                blackboard.Get<FixedPointT<8>, DataTypes::FIXED_POINT_DATA>(data.Tag, nullptr));
        }
        break;
    case DataTypes::DISTRICT_LIST:
        definition.Get<DistrictPriorityList>(data.Index).Initialize(
            blackboard.GetList<DistrictPriorityList>(DataTypes::DISTRICT_LIST), static_cast<int>(DataTypes::DISTRICT_LIST),
            blackboard.Get<DistrictPriorityList, DataTypes::DISTRICT_LIST>(data.Tag, nullptr));
        break;
    case DataTypes::CIVICS_LIST:
        definition.Get<CivicPriorityList>(data.Index).Initialize(
            blackboard.GetList<CivicPriorityList>(DataTypes::CIVICS_LIST), static_cast<int>(DataTypes::CIVICS_LIST),
            blackboard.Get<CivicPriorityList, DataTypes::CIVICS_LIST>(data.Tag, nullptr));
        break;
    default:
        --definition.NumSharedData;
        break;
    }
}

uint Factory::ms_uiComponentIndex = ~0u;

// Linux XP2 RVA 0x3c019d0
uint Factory::ms_uiComponentID;

// Linux XP2 RVA 0x26e0240
Factory & Factory::Edit() {
    return *static_cast<Factory *>(
        GameCore::Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x26e0350
Factory::Factory() : m_protoypeBehaviorTrees(nullptr) {
}

} // namespace GameCore::AI::BehaviorTree
