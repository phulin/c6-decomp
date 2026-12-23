#include "FAutoVariableAccess.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/BehaviorTree/NodeDefinition.inl"
#include "GameCore/AI/BehaviorTree/DecisionState.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/Blackboard.hpp"
#include "GameCore/AI/BehaviorTree/BuildingPriorityList.hpp"
#include "GameCore/AI/BehaviorTree/CivicPriorityList.hpp"
#include "GameCore/AI/BehaviorTree/DistrictPriorityList.hpp"
#include "GameCore/AI/BehaviorTree/Factory.hpp"
#include "GameCore/AI/BehaviorTree/Functions.hpp"
#include "GameCore/AI/BehaviorTree/IdPriorityList.hpp"
#include "GameCore/AI/BehaviorTree/ImprovementPriorityList.hpp"
#include "GameCore/AI/BehaviorTree/TechPriorityList.hpp"
#include "GameCore/AI/BehaviorTree/UnitPriorityList.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/BehaviorTree.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "Platform/Memory.hpp"
#include "String/Basic.hpp"
#include <algorithm>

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

// Linux XP2 RVA 0x26e0de0
void Factory::CopyBehaviorTree(BehaviorTree & newTree, const ::String::Basic & treeName,
                               const ::String::Basic & ownerName,
                               Manager & newTreeManager) const {
    const GameCore::Definition::BehaviorTreeCollection & treeDefs =
        GameCore::Definitions::GetBehaviorTreeDefinitions();
    const uint nameHash = GameCore::Utilities::MakeHash(treeName.c_str());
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
    using DataIndexLookupVector =
        ::Types::Vector<DataIndexLookup, ::Types::LinearAlloc::Default<1, 0> >;
    DataIndexLookupVector dataChanges[12];

    CopyAssignment(newTree.m_definitions, prototype.m_definitions.get());
    for (uint i = 0; i < prototype.m_definitions.get().size(); ++i) {
        const NodeDefinition & curDef = prototype.m_definitions.get()[i];
        NodeDefinition & newDef = newTree.m_definitions.edit()[i];
        for (uint data = 0; data < 9; ++data) {
            const SharedData<void *> & curData = curDef.Data.GetData.Get[data];
            if (!curData.m_storage) continue;

            const int curDataType = curData.m_dataType;
            DataIndexLookupVector & dataChangeForType = dataChanges[curDataType];
            const uint oldIndex = curData.m_index;
            DataIndexLookup * const existingChange = std::find_if(
                dataChangeForType.begin(), dataChangeForType.end(),
                [oldIndex](const DataIndexLookup & change) {
                    return change.oldIndex == oldIndex;
                });
            const bool needsNewIndex = existingChange == dataChangeForType.end();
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
    if (data.Tag == "Unused") return;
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

} // namespace GameCore::AI::BehaviorTree
