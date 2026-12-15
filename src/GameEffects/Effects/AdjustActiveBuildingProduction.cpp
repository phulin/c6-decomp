#include "GameCore/Definition/Building_XP2.hpp"
#include "GameEffects/Effects/AdjustActiveBuildingProduction.hpp"

#include "GameCore/City/Founding.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23446f0
const char* AdjustActiveBuildingProduction::GetTypeName() { return "EFFECT_ADJUST_ACTIVE_BUILDING_PRODUCTION"; }

// Linux XP2 RVA 0x2344700
void AdjustActiveBuildingProduction::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x246c050
AdjustActiveBuildingProduction::AdjustActiveBuildingProduction(Simulation::Modifiers::WorldBindings& bindings)
    : data_(bindings) {}

// Linux XP2 RVA 0x2430f70
AdjustActiveBuildingProduction::~AdjustActiveBuildingProduction() = default;

// Linux XP2 RVA 0x2344710
bool AdjustActiveBuildingProduction::Initialize(const Simulation::Modifiers::Definition& definition) {
    GameEffects::ArgumentProcessor args(definition, context);
    args.functions = data_.functions;
    m_ProductionModifier = args.GetNumericValue("Amount", 0) >> 8;
    m_Building = GameCore::BuildingTypes(-1);
    std::string type;
    if (args.TryGetValue("BuildingType", type)) {
        for (const auto& row : data_.buildings) {
            if (type != row.GetTypeName()) continue;
            m_Building = GameCore::BuildingTypes(row.collection_index);
            break;
        }
    }
    return true;
}

// Linux XP2 RVA 0x23447d0
bool AdjustActiveBuildingProduction::Apply(GameCore::City::Instance& city) {
    auto& queue = city.EditBuildQueue();
    if (queue.GetCurrentProductionBuilding() == int(m_Building))
        queue.ChangeProductionModifier(m_Building, m_ProductionModifier);
    return true;
}

// Linux XP2 RVA 0x2344810
bool AdjustActiveBuildingProduction::Remove(GameCore::City::Instance& city) {
    const auto delta = static_cast<int>(0u - std::uint32_t(m_ProductionModifier));
    city.EditBuildQueue().ChangeProductionModifier(m_Building, delta);
    return true;
}

} // namespace GameEffects::Effects
