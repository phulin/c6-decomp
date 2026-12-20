#include "GameCore/AI/BehaviorTree/Factory.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/Definition/BehaviorTree.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/AI/BehaviorTree/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/Types/Functions.hpp"
#include "String/Basic.hpp"
#include <cstdlib>
#include <stdexcept>
#include <utility>

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26e0220
const Factory& Factory::Get() {
    const auto* game = Game::GetInstance().components;
    auto* factory = game ? dynamic_cast<const Factory*>(game->GetComponentByIndex(game->behavior_tree_factory_index)) : nullptr;
    if (!factory) throw std::logic_error("missing behavior tree factory");
    return *factory;
}

// Linux XP2 RVA 0x26e0240
Factory& Factory::Edit() {
    auto* game = Game::GetInstance().components;
    auto* factory = game ? dynamic_cast<Factory*>(game->EditComponentByIndex(game->behavior_tree_factory_index)) : nullptr;
    if (!factory) throw std::logic_error("missing behavior tree factory");
    return *factory;
}

// Linux XP2 RVA 0x26e0260
void Factory::RegisterComponent(const char* pszComponentID, Game::CreateComponentFunc kFunc) {
    auto* game = Game::GetInstance().components;
    if (!game) throw std::logic_error("missing game component registry");
    game->behavior_tree_factory_index = game->RegisterComponent(pszComponentID, std::move(kFunc));
}

// Linux XP2 RVA 0x26e02e0
Factory* Factory::CreateComponent() {
    return new Factory;
}

// Linux XP2 RVA 0x26e0350
Factory::Factory() = default;

// Linux XP2 RVA 0x26e03b0
// Linux XP2 RVA 0x26e0430
Factory::~Factory() = default;

// Linux XP2 RVA 0x26e0450
void Factory::Initialize(GameCore::Game::IInstance * pkParent) {
    Reset();
    if (!pkParent || !GlobalAi::IsInstanced(pkParent) || !GlobalAi::Get(pkParent).IsInitialized()) return;
    loadPrototypes();
}

void Factory::Initialize() {
    const auto* game = Context::Globals::GetGame();
    if (!game || &Factory::Get() != this)
        throw std::logic_error("behavior tree factory belongs to another game");
    Initialize(game->components);
}

namespace {
struct UnsupportedTreeNode {};
void validateField(const Factory::FactoryNodeData& data, const NodeDefinition& definition);
}

const std::vector<NODE_TYPE>& Factory::indices() const {
    if (GlobalAi::IsInstanced()) return GlobalAi::Get().indices.behavior_tree_nodes;
    return detachedIndices;
}

NODE_TYPE Factory::nodeType(int collectionIndex) const {
    const auto& nodeIndices = indices();
    const auto slot = std::ranges::find(nodeIndices, NODE_TYPE(collectionIndex));
    if (collectionIndex < 0 || slot == nodeIndices.end()) return NODE_TYPE::NT_INVALID_NODE;
    return NODE_TYPE(slot - nodeIndices.begin());
}

int Factory::definitionIndex(NODE_TYPE type) const {
    const auto& nodeIndices = indices();
    if (unsigned(type) >= nodeIndices.size()) throw std::invalid_argument("unresolved XP2 node type");
    const int index = int(nodeIndices.at(unsigned(type)));
    if (index < 0) throw std::invalid_argument("unresolved XP2 node type");
    return index;
}

void Factory::loadPrototypes() {
    if (!Context::Globals::GetContext() || !Context::Globals::GetDefinitions()) return;
    auto* db = Context::Globals::GetGameplayDatabase();
    if (!db) return;
    // The simulator permits reloading a catalog on the same factory. Discard
    // tag indices along with the prototype slots they refer to.
    m_prototypeManager.EditBlackboard().Clear();
    InitializeBehaviorTreeNodeIndices();
    m_treeCountQuery.reset(db->Query(
        "SELECT COUNT(*) AS NumberOfNodes FROM BehaviorTreeNodes BTN INNER JOIN BehaviorTrees BT "
        "ON BT.TreeName = BTN.TreeName WHERE BT.TreeName = ?", -1));
    m_treeNodesQuery.reset(db->Query(
        "SELECT BTN.NodeId, BTN.JumpTo, ND.NodeType, ND.ShapeId, BTN.TreeName FROM BehaviorTreeNodes BTN "
        "INNER JOIN NodeDefinitions ND ON BTN.NodeType = ND.NodeType WHERE BTN.TreeName = ? ORDER BY BTN.NodeId", -1));
    m_treeNodeDataQuery.reset(db->Query(
        "SELECT TD.DefnId, DT.DataId, TD.Tag, TD.DefaultData FROM TreeData TD "
        "INNER JOIN BehaviorTreeNodes BTN ON BTN.NodeId = TD.NodeId AND BTN.TreeName = TD.TreeName "
        "INNER JOIN NodeDataDefinitions NDD ON NDD.DefnId = TD.DefnId AND NDD.NodeType = BTN.NodeType "
        "INNER JOIN DataTypes DT ON DT.TypeName = NDD.DataType WHERE TD.NodeId = ? AND TD.TreeName = ? "
        "AND TD.ParentTag IS NULL ORDER BY TD.DefnId", -1));
    if (!m_treeCountQuery || !m_treeNodesQuery || !m_treeNodeDataQuery) return;
    definitions = &Definitions::GetBehaviorTreeDefinitions();
    m_protoypeBehaviorTrees = std::make_unique<BehaviorTree[]>(definitions->GetCount());
    for (const auto& row : *definitions) {
        const auto index = row->GetCollectionIndex();
        if (index >= definitions->GetCount()) throw std::out_of_range("behavior tree prototype");
        auto& tree = m_protoypeBehaviorTrees[index];
        try {
            CreateBehaviorTree(tree, row->GetTreeName(), "PROTOTYPE TREE", "", m_prototypeManager, nullptr, nullptr);
        } catch (const UnsupportedTreeNode&) {
            // Never publish a truncated sequence or a wrongly typed union arm.
            m_treeNodeDataQuery->Reset();
            m_treeNodesQuery->Reset();
            tree.Uninitialize();
        }
    }
}

// Linux XP2 RVA 0x26e0750
void Factory::CreateBehaviorTree(GameCore::AI::BehaviorTree::BehaviorTree & tree, const String::Basic & treeName, const String::Basic & ownerName, const String::Basic & parentTreeName, GameCore::AI::BehaviorTree::Manager & treeManager, const char * parentTag, const char * dataTag) {
    if (!m_treeCountQuery) return;
    m_treeCountQuery->Reset();
    m_treeCountQuery->Bind(1, treeName.c_str(), false);
    const int count = m_treeCountQuery->Step() ? m_treeCountQuery->GetInt(0) : 0;
    m_treeCountQuery->Reset();
    if (count <= 0 || !m_treeNodesQuery) return;
    m_treeNodesQuery->Reset();
    m_treeNodesQuery->Bind(1, treeName.c_str(), true);
    tree.Initialize(count, treeManager, true);
    tree.ChangeOwnerName(ownerName);
    if (parentTreeName.IsEmpty()) tree.editName() = treeName;
    else {
        const auto name = std::string(parentTreeName.c_str()) + ':' + treeName.c_str();
        tree.editName() = name.c_str();
    }
    auto& decisions = tree.editDecisions();
    auto& definitions = tree.editDefinitions();
    auto& actions = tree.editActions();

    // All prototypes share one tag table. Validate the complete tree before
    // publishing any tag, so a rejected row cannot free another tree's slot.
    std::vector<std::pair<unsigned, FactoryNodeData>> fields;
    // JumpTo is a database NodeId. Jump and LastChild are dense vector indices.
    std::vector<int> ends(count);
    std::vector<unsigned> last(count);
    unsigned parentIndex = 0, index = 0;
    auto closeParent = [&] {
        auto& state = decisions[parentIndex];
        state.Jump = index;
        state.LastChild = last[parentIndex];
        parentIndex = state.Parent;
    };
    while (m_treeNodesQuery->Step()) {
        FactoryNodeDefinition row(m_treeNodesQuery.get());
        if (index >= unsigned(count) || row.NodeType < 0) throw UnsupportedTreeNode{};
        while (ends[parentIndex] > 0 && row.NodeId >= ends[parentIndex]) {
            if (!parentIndex) throw UnsupportedTreeNode{};
            closeParent();
        }
        auto& state = decisions[index];
        state.Parent = parentIndex;
        last[parentIndex] = index;
        if (row.NodeJump > row.NodeId) {
            state.FirstChild = state.StartAt = index + 1;
            ends[index] = row.NodeJump;
            parentIndex = index;
        }
        actions[index] = ACTION_STATE::BT_READY;
        auto& def = definitions[index];
        def.NodeType = nodeType(row.NodeType);
        if (def.NodeType == NODE_TYPE::NT_INVALID_NODE) throw UnsupportedTreeNode{};
        def.NodeShape = static_cast<NODE_SHAPE>(row.NodeShape);
        def.NumSharedData = 0;
        using enum NODE_TYPE;
        switch (def.NodeType) {
        case NT_INTERVAL_DECORATOR: def.Data.value.emplace<IntervalData>(); break;
        case NT_SEQUENCE: def.Data.value.emplace<SequenceNodeData>(); break;
        case NT_CONCURRENT: def.Data.value.emplace<ConcurrentNodeData>(); break;
        case NT_NOTIFY_OWNER: def.Data.value.emplace<NotifyOwnerData>(); break;
        case NT_BARBARIAN_SPAWN: def.Data.value.emplace<BarbarianSpawnRateData>(); break;
        case NT_DECODE_TRIGGER: def.Data.value.emplace<DecodeTriggerData>(); break;
        case NT_BARBARIAN_RAID: def.Data.value.emplace<BarbarianRaidingScoreData>(); break;
        case NT_DIFFICULTY_DECORATOR: def.Data.value.emplace<InDifficultyData>(); break;
        case NT_BARBARIAN_RECRUIT: def.Data.value.emplace<BarbarianRecruitData>(); break;
        case NT_OPERATION_PROTECT: def.Data.value.emplace<OperationProtectUnitsData>(); break;
        case NT_CONTRACT_DECORATOR: def.Data.value.emplace<ContractData>(); break;
        case NT_OPERATION_CHANGE_TARGET: def.Data.value.emplace<OperationChangeTargetData>(); break;
        case NT_OPERATION_IS_READY: break;
        case NT_FINDUNIT: def.Data.value.emplace<FindUnitsData>(); break;
        case NT_MOVEUNIT: def.Data.value.emplace<MoveUnitData>(); break;
        case NT_FIND_TARGETS: def.Data.value.emplace<FindTargetsData>(); break;
        case NT_UPGRADE_UNITS: def.Data.value.emplace<UpgradeUnitsData>(); break;
        case NT_LOCK_UNITS: def.Data.value.emplace<LockUnitsData>(); break;
        case NT_PURCHASE_PLOT: def.Data.value.emplace<PurchasePlotData>(); break;
        case NT_CANCEL_CONTRACT: def.Data.value.emplace<CancelContractData>(); break;
        case NT_PLAYER_ABILITY_DECORATOR: def.Data.value.emplace<HasPlayerAbilityData>(); break;
        case NT_BUILD_FROM_CITY: def.Data.value.emplace<BuildFromCityData>(); break;
        case NT_PROTECT_UNIT: def.Data.value.emplace<ProtectUnitData>(); break;
        case NT_ADDGOALTECH: def.Data.value.emplace<AddGoalTechData>(); break;
        case NT_BUILDIMPROVEMENT: def.Data.value.emplace<BuildImprovementData>(); break;
        case NT_BUILDPRODUCTION: def.Data.value.emplace<BuildProductionData>(); break;
        case NT_CHECK_PLOT: def.Data.value.emplace<CheckPlotData>(); break;
        case NT_CITY_ATTACK_UNITS: def.Data.value.emplace<CityAttackUnitsData>(); break;
        case NT_CLEAR_PLOT: def.Data.value.emplace<ClearPlotData>(); break;
        case NT_RESERVE_PLOT: def.Data.value.emplace<ReservePlotData>(); break;
        case NT_IS_AT_WAR: def.Data.value.emplace<IsAtWarData>(); break;
        case NT_MAKE_FORMATION: def.Data.value.emplace<MakeFormationData>(); break;
        case NT_TURNLIMIT_DECORATOR: def.Data.value.emplace<TurnLimitData>(); break;
        case NT_RECRUIT_UNITS: def.Data.value.emplace<RecruitUnitsData>(); break;
        case NT_OPERATION_MOVE: def.Data.value.emplace<OperationMoveData>(); break;
        case NT_OPERATION_ATTACK:
        case NT_OPERATION_MOVE_ATTACK: def.Data.value.emplace<OperationAttackUnitsData>(); break;
        case NT_NAVAL_CHOOSE_TARGET: def.Data.value.emplace<NavalChooseTargetData>(); break;
        // The stock pillage row allocates an unused string in the generic shared slots.
        case NT_NAVAL_PILLAGE: def.Data.value.emplace<SharedData<const String::Basic>>(); break;
        case NT_OPERATION_PILLAGE: def.Data.value.emplace<OperationPillageData>(); break;
        case NT_PRIORITY: case NT_NOT: case NT_CITY_CAN_ALPHA: case NT_OPERATION_GARRISON_CITY: case NT_CITY_THREATENED:
        case NT_OPERATION_CITY_ATTACK: case NT_OPERATION_SIEGE_CITY: case NT_NAVAL_PATROL: break;
        case NT_RUNTREE: def.Data.value.emplace<RunBehaviorTreeData>(); break;
        case NT_CHOOSE_IMPROVEMENT: def.Data.value.emplace<ChooseImprovementData>(); break;
        case NT_HAS_INQUISITION: def.Data.value.emplace<HasInquisitionData>(); break;
        case NT_LAUNCH_INQUISITION: def.Data.value.emplace<LaunchInquisitionData>(); break;
        case NT_IS_NEAR_FALLOUT: def.Data.value.emplace<IsNearFalloutData>(); break;
        case NT_LUA_SCRIPT: def.Data.value.emplace<LuaScriptData>(); break;
        case NT_SETTLE_ACTION: def.Data.value.emplace<SettleActionData>(); break;
        case NT_OPERATION_LAUNCH_NUKES: def.Data.value.emplace<LaunchNukesData>(); break;
        case NT_USE_GREAT_PERSON: def.Data.value.emplace<UseGreatPersonData>(); break;
        case NT_HAS_GREAT_PERSON: def.Data.value.emplace<HasGreatPersonData>(); break;
        case NT_BUILDMILITARYIMPROVEMENT: def.Data.value.emplace<BuildMilitaryImprovementData>(); break;
        case NT_CHOOSE_CITY: def.Data.value.emplace<ChooseCityData>(); break;
        case NT_DIPLOMACY: def.Data.value.emplace<DiplomacyData>(); break;
        case NT_OPERATION_NAVAL_ESCORT: def.Data.value.emplace<OperationNavalEscortData>(); break;
        case NT_OPERATION_AIR_ATTACK: def.Data.value.emplace<OperationAirAssaultData>(); break;
        case NT_CITY_BUILD_RAILROAD: def.Data.value.emplace<CityBuildRailroadData>(); break;
        case NT_ARCHAEOLOGIST_DONATE: def.Data.value.emplace<ArcheologistDonateData>(); break;
        case NT_ARCHAEOLOGIST_DIG: def.Data.value.emplace<ArcheologistDigData>(); break;
        case NT_SPY_CHOOSE_MISSION: def.Data.value.emplace<SpyChooseMissionData>(); break;
        case NT_SPY_DO_OPERATION: def.Data.value.emplace<SpyDoOperationData>(); break;
        case NT_SPY_MOVE_TO_CITY: def.Data.value.emplace<SpyMoveToCityData>(); break;
        case NT_OPERATION_MILITARY_FORMATION: case NT_USE_SCRIPTED_COMMAND:
        case NT_WILL_USE_NUKES: case NT_HAS_VALID_TARGET: break;
        default: throw UnsupportedTreeNode{};
        }

        m_treeNodeDataQuery->Reset();
        m_treeNodeDataQuery->Bind(1, row.NodeId);
        m_treeNodeDataQuery->Bind(2, row.TreeName, false);
        if (parentTag) m_treeNodeDataQuery->Bind(3, parentTag, false);
        while (m_treeNodeDataQuery->Step()) {
            auto& data = fields.emplace_back(index, m_treeNodeDataQuery.get()).second;
            validateField(data, def);
        }
        m_treeNodeDataQuery->Reset();
        ++index;
    }
    m_treeNodesQuery->Reset();
    if (index != unsigned(count)) throw UnsupportedTreeNode{};
    while (parentIndex) closeParent();
    closeParent();
    for (auto& [node, data] : fields)
        InitializeData(data, definitions[node], treeManager.EditBlackboard(), dataTag);
}

// Linux XP2 RVA 0x26e0d00
void Factory::Uninitialize() {
    Reset();
}

// Linux XP2 RVA 0x26e0d10
void Factory::Reset() {
    m_treeCountQuery.reset();
    m_treeNodesQuery.reset();
    m_treeNodeDataQuery.reset();
    m_protoypeBehaviorTrees.reset();
    definitions = nullptr;
}

std::span<BehaviorTree> Factory::configure(const Definition::BehaviorTreeCollection& rows) {
    Reset();
    m_protoypeBehaviorTrees = std::make_unique<BehaviorTree[]>(rows.size());
    definitions = &rows;
    return {m_protoypeBehaviorTrees.get(), rows.size()};
}

namespace {
// Both native jump tables dispatch on DataTypes before binding a handle.
template<class F>
void withDataType(DataTypes type, F bind) {
    using enum DataTypes;
    switch (type) {
    case UNIT_LIST: return bind.template operator()<PriorityList<UnitTypes>, UNIT_LIST>();
    case TECH_LIST: return bind.template operator()<PriorityList<TechTypes>, TECH_LIST>();
    case BUILDING_LIST: return bind.template operator()<PriorityList<BuildingTypes>, BUILDING_LIST>();
    case INT_DATA: return bind.template operator()<int, INT_DATA>();
    case BOOL_DATA: return bind.template operator()<bool, BOOL_DATA>();
    case MAP_POINT_DATA: return bind.template operator()<PlotCoord, MAP_POINT_DATA>();
    case STRING_DATA: return bind.template operator()<String::Basic, STRING_DATA>();
    case IMPROVEMENT_LIST: return bind.template operator()<PriorityList<ImprovementTypes>, IMPROVEMENT_LIST>();
    case ID_LIST: return bind.template operator()<PriorityList<unsigned>, ID_LIST>();
    case FIXED_POINT_DATA: return bind.template operator()<FixedPointT<8>, FIXED_POINT_DATA>();
    case DISTRICT_LIST: return bind.template operator()<PriorityList<DistrictTypes>, DISTRICT_LIST>();
    case CIVICS_LIST: return bind.template operator()<PriorityList<CivicTypes>, CIVICS_LIST>();
    case NUM_TREE_DATA_TYPES: break;
    }
}

bool skipField(const Factory::FactoryNodeData& data) {
    return data.Tag == "Unused" || (!data.Tag.GetLength() && !data.Default.GetLength()) ||
           data.Type < 0 || data.Type >= dataTypeCount;
}

void validateField(const Factory::FactoryNodeData& data, const NodeDefinition& definition) {
    if (skipField(data)) return;
    const auto slots = definition.sharedSlots();
    if (unsigned(data.Index) >= slots.size() || int(slots[data.Index].kind) != data.Type)
        throw UnsupportedTreeNode{};
}
} // namespace

// Linux XP2 RVA 0x26e0de0
void Factory::CopyBehaviorTree(BehaviorTree& newTree, const String::Basic& treeName, const String::Basic& ownerName, Manager& newTreeManager) const {
    if (!definitions) return;
    const auto hash = GameCore::Utilities::MakeHash(treeName.c_str());
    const auto row = std::ranges::find_if(*definitions, [hash](const auto& def) {
        return def->GetTreeNameHash() == hash;
    });
    if (row == definitions->end()) return;
    const auto index = (*row)->GetCollectionIndex();
    if (index >= definitions->size()) throw std::out_of_range("behavior tree prototype");
    const auto& prototype = m_protoypeBehaviorTrees[index];
    newTree.Initialize(prototype.nodeCount(), newTreeManager, false);
    newTree.ChangeOwnerName(ownerName);
    newTree.editName() = treeName;
    newTree.editDecisions() = prototype.decisions();
    newTree.editActions() = prototype.actions();
    struct Mapping { unsigned original, local; };
    std::array<::Types::Vector<Mapping, ::Types::LinearAlloc::Default<1, 0>>, dataTypeCount> mappings;
    auto& nodes = newTree.editDefinitions();
    const auto& sourceNodes = prototype.definitions();
    nodes = sourceNodes;
    // XP2 scans all nine possible slots (0x26e17d9). NumSharedData is a
    // count, not an upper bound on DefnId for sparse outputs such as Decode Trigger.
    for (unsigned node = 0; node < nodes.size(); ++node) {
        const auto slots = sourceNodes[node].sharedSlots();
        for (unsigned i = 0; i < slots.size(); ++i) {
            const auto [kind, type, original] = slots[i];
            if (type < 0 || type >= dataTypeCount) continue;
            if (int(kind) != type) throw UnsupportedTreeNode{};
            auto& table = mappings[type];
            const auto found = std::ranges::find(table, original, &Mapping::original);
            withDataType(kind, [&]<class T, DataTypes Kind> {
                auto* list = newTreeManager.EditBlackboard().GetList<T>(Kind);
                unsigned local;
                if (found != table.end()) local = found->local;
                else {
                    const auto* source = m_prototypeManager.GetBlackboard().GetList<T>(Kind);
                    if (original >= source->size()) throw std::out_of_range("behavior tree prototype slot");
                    local = list->emplace((*source)[original]);
                }
                nodes[node].Get<T>(i).Initialize(list, type, local);
                if (found == table.end()) table.push_back({original, local});
            });
        }
    }
}

// Linux XP2 RVA 0x26e19a0
void Factory::InitializeData(GameCore::AI::BehaviorTree::Factory::FactoryNodeData & data, GameCore::AI::BehaviorTree::NodeDefinition & definition, GameCore::AI::BehaviorTree::Blackboard & blackboard, const char * dataTag) {
    if (skipField(data)) return;
    std::optional<unsigned> tag;
    if (data.Tag.GetLength()) {
        if (dataTag) {
            std::string qualified(data.Tag.c_str());
            qualified += ": ";
            qualified += dataTag;
            data.Tag = qualified.c_str();
        }
        tag = data.Tag.Hash();
    }
    ++definition.NumSharedData;
    withDataType(static_cast<DataTypes>(data.Type), [&]<class Value, DataTypes kind> {
        // Only strings always pass a default. A null default keeps the
        // existing value when another node references the same tag.
        std::optional<Value> value;
        if constexpr (kind == DataTypes::STRING_DATA) value.emplace(data.Default.c_str());
        else if (data.Default.GetLength()) {
            if constexpr (kind == DataTypes::INT_DATA)
                value.emplace(int(std::strtol(data.Default.c_str(), nullptr, 10)));
            else if constexpr (kind == DataTypes::BOOL_DATA)
                value.emplace(!(data.Default == "0"));
            else if constexpr (kind == DataTypes::FIXED_POINT_DATA)
                value.emplace(static_cast<float>(std::strtod(data.Default.c_str(), nullptr)));
        }
        auto& field = definition.Get<Value>(data.Index);
        auto* list = blackboard.GetList<Value>(kind);
        const auto index = blackboard.Get<Value, kind>(tag, value ? &*value : nullptr);
        field.Initialize(list, data.Type, index);
    });
}

// Linux XP2 RVA 0x26e1fe0
Factory::FactoryNodeData::FactoryNodeData(Database::IDatabaseQuery1* query) {
    Index = query->GetInt(0);
    Type = query->GetInt(1);
    Tag = query->GetText(2);
    Default = query->GetText(3);
}

// Linux XP2 RVA 0x26e2d80
Factory::FactoryNodeData::~FactoryNodeData() = default;

// Linux XP2 RVA 0x26e1f50
Factory::FactoryNodeDefinition::FactoryNodeDefinition(Database::IDatabaseQuery1* query) {
    NodeId = query->GetInt(0);
    NodeJump = query->GetInt(1);
    NodeType = int(Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash(query->GetText(2)))));
    NodeShape = query->GetInt(3);
    TreeName = query->GetText(4);
}

Manager& Factory::prototypeManager() { return m_prototypeManager; }

} // namespace GameCore::AI::BehaviorTree
