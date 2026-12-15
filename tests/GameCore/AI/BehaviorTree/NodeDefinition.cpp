#include "GameCore/AI/BehaviorTree/NodeDefinition.hpp"

#include <cstddef>
#include <stdexcept>

namespace {
using namespace GameCore;
using namespace GameCore::AI::BehaviorTree;
using enum DataTypes;

void check(bool ok) {
    if (!ok) throw std::runtime_error("node definition slot check failed");
}

template<class T>
void bindSlot(NodeDefinition& node, unsigned i, SharedData<T>& field, Blackboard& board, DataTypes kind) {
    using Value = StoredValue<T>;
    static_assert(sizeof(field) == 16);
    static_assert(std::is_same_v<decltype(field.Get()), T*>);
    auto& slot = node.Get<Value>(i);
    static_assert(std::is_same_v<decltype(slot), SharedData<Value>&>);
    check(static_cast<void*>(&slot) == static_cast<void*>(&field));
    check(!slot.Get() && slot.DataType() == -1 && slot.Index() == UINT32_MAX);
    auto* list = board.GetList<Value>(kind);
    const unsigned index = list->emplace(BlackboardData<Value>::defaultValue());
    slot.Initialize(list, int(kind), index);
    check(field.DataType() == int(kind) && field.Index() == index &&
          static_cast<const void*>(field.Get()) == &(*list)[index]);
    check(&node.Get<Value>(i) == &slot);
}

} // namespace

void NodeDefinitionSlots() {
    static_assert(offsetof(NodeDefinition, Data) == 8);
    static_assert(offsetof(DecodeTriggerData, OutputPresentValue) == 8 * 16);
    Blackboard board;
    board.Initialize();
    NodeDefinition node;
    auto& out = node.Data.value.emplace<DecodeTriggerData>();
    bindSlot(node, 0, out.OutputUnits, board, UNIT_LIST);
    bindSlot(node, 1, out.OutputBuildings, board, BUILDING_LIST);
    bindSlot(node, 2, out.OutputImprovements, board, IMPROVEMENT_LIST);
    bindSlot(node, 3, out.OutputDistricts, board, DISTRICT_LIST);
    bindSlot(node, 4, out.OutputCity, board, INT_DATA);
    bindSlot(node, 5, out.OutputLocation, board, MAP_POINT_DATA);
    bindSlot(node, 6, out.OutputTech, board, TECH_LIST);
    bindSlot(node, 7, out.OutputCivic, board, CIVICS_LIST);
    bindSlot(node, 8, out.OutputPresentValue, board, INT_DATA);
    *node.Get<int>(4).Get() = -5;
    *out.OutputPresentValue.Get() = 17;
    check(*out.OutputCity.Get() == unsigned(-5) && *node.Get<int>(8).Get() == 17 && !node.NumSharedData);

    auto& protect = node.Data.value.emplace<ProtectUnitData>();
    bindSlot(node, 0, protect.UnitList, board, ID_LIST);
    bindSlot(node, 1, protect.DamagePercentage, board, FIXED_POINT_DATA);
    *node.Get<FixedPointT<8>>(1).Get() = FixedPointT<8>::FromRaw(-273);
    check(protect.DamagePercentage.Get()->raw == -273);
    auto& formation = node.Data.value.emplace<MakeFormationData>();
    bindSlot(node, 0, formation.DestroyFormation, board, BOOL_DATA);
    bindSlot(node, 3, formation.SupportUnitTag, board, STRING_DATA);
    *node.Get<String::Basic>(3).Get() = "Support";
    check(*formation.SupportUnitTag.Get() == "Support" && !node.Get<String::Basic>(1).Get());

    static_assert(sizeof(CityAttackUnitsData) == 24 && offsetof(CityAttackUnitsData, TagHash) == 16 &&
                  offsetof(CityAttackUnitsData, AttackedUnit) == 20);
    auto& city = node.Data.value.emplace<CityAttackUnitsData>();
    bindSlot(node, 0, city.PreferredTag, board, STRING_DATA);
    const auto index = city.PreferredTag.Index();
    auto* tags = board.GetList<String::Basic>(STRING_DATA);
    tags->at(index) = "UNITTYPE_SIEGE";
    node.Get<String::Basic>(0).Initialize(nullptr, int(STRING_DATA), index);
    node.Data.SyncNodeData(NODE_TYPE::NT_CITY_ATTACK_UNITS, board);
    check(*city.PreferredTag.Get() == "UNITTYPE_SIEGE" && node.sharedSlots()[0].index == index);
    node.Data.UninitializeData(NODE_TYPE::NT_CITY_ATTACK_UNITS);
    check(tags->emplace("recycled") == int(index));

    auto& attack = node.Data.value.emplace<OperationAttackUnitsData>();
    for (unsigned i = 0; i < 5; ++i) node.Get<bool>(i).Initialize(nullptr, int(BOOL_DATA), 0);
    node.Data.SyncNodeData(NODE_TYPE::NT_OPERATION_ATTACK, board);
    check(attack.NearbyUnits.Get() && attack.LineOfMarch.Get() && !attack.AllowUnequalAttacks.Get() &&
          !attack.AlwaysRunning.Get() && !attack.NearTarget.Get());
    node.Data.SyncNodeData(NODE_TYPE::NT_OPERATION_MOVE_ATTACK, board);
    check(attack.AllowUnequalAttacks.Get() && attack.AlwaysRunning.Get() && attack.NearTarget.Get());

    // Invalid simulator requests cannot select a counter, a different
    // variant arm, or a handle with a different blackboard value type.
    auto& interval = node.Data.value.emplace<IntervalData>();
    interval.LastGoodUpdate = 42;
    for (unsigned i : {1u, 9u, UINT32_MAX}) {
        try {
            node.Get<int>(i);
            check(false);
        } catch (const std::out_of_range&) {}
    }
    try {
        node.Get<bool>(0);
        check(false);
    } catch (const std::bad_variant_access&) {}
    check(interval.LastGoodUpdate == 42 && !interval.IntervalDuration.Get());
}
