#include "Database/IDatabaseQuery1.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/BehaviorTree/NodeDefinition.inl"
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
#include "String/Basic.hpp"

namespace Platform {
double strtod(const char*, char**);
long strtol(const char*, char**, int);
}

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26e02e0
GameCore::AI::BehaviorTree::Factory * Factory::CreateComponent() {
    return new Factory;
}

// Linux XP2 RVA 0x26e0d00
void Factory::Uninitialize() {
    Reset();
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
