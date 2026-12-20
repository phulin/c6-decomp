#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameEffects/Effects/GrantPlayerYieldUnitCost.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameEffects/Instance.hpp"

#include "GameCore/Unit/Promotions.hpp"
#include "GameCore/City/Gold.hpp"

#include <algorithm>

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236c2f0
const char* GrantPlayerYieldUnitCost::GetTypeName() { return "EFFECT_GRANT_PLAYER_YIELD_PERCENT_UNIT_COST"; }

// Linux XP2 RVA 0x236c300
void GrantPlayerYieldUnitCost::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x24ebcd0
GrantPlayerYieldUnitCost::GrantPlayerYieldUnitCost() = default;

// Linux XP2 RVA 0x2434730
GrantPlayerYieldUnitCost::~GrantPlayerYieldUnitCost() = default;

// Linux XP2 RVA 0x236c310
bool GrantPlayerYieldUnitCost::Initialize(const EffectParameters& parameters) {
    auto* services = parameters.GameEffects.units();
    if (!services) return false;
    GameEffects::ArgumentProcessor args(parameters);
    if (!services->yields) throw std::logic_error("missing yield definitions");
    std::string name;
    m_Yield = 0;
    if (args.TryGetValue("YieldType", name)) {
        const auto hash = GameCore::Utilities::MakeHash(name.c_str());
        const auto& rows = services->yields->yields;
        const auto row = std::ranges::find(rows, hash, &Simulation::PlotYield::Yield::hash);
        if (row != rows.end()) m_Yield = int(row - rows.begin());
    }
    m_UnitCostPercent = args.GetNumericValue("UnitCostPercent", 0) >> 8;
    return true;
}

// Linux XP2 RVA 0x236c3d0
bool GrantPlayerYieldUnitCost::Apply(UnitReference object) {
    auto services = object->unit_services.lock();
    if (!services) return false;
    const auto owner = object->GetOwner();
    const auto& manager = Simulation::Initialization::UnitManager::ForPlayer(services->grants, owner);
    const auto rows = manager.training.definitions;
    const auto type = object->GetType();
    if (std::size_t(type) >= rows.size()) return false;
    auto* grants = manager.owner.grants;
    const auto gold = Simulation::CityPurchase::CalculatePurchaseCostFromProductionCost(
        rows[type].cost, Simulation::PurchaseYield::gold);
    const auto cost = std::int32_t(std::uint32_t(grants->AdjustForGameSpeed(gold)) << 8);
    if (cost <= 0) return false;
    // XP2 tests the Q8 amount before converting the award to whole units.
    const auto product = std::int32_t(std::uint32_t(cost) * std::uint32_t(m_UnitCostPercent));
    const auto amount = product / 100;
    if (amount <= 0) return false;
    grants->GrantYield(owner, m_Yield, amount & ~255, services->yields->types);
    return true;
}

// Linux XP2 RVA 0x236c530
bool GrantPlayerYieldUnitCost::Remove(UnitReference) { return true; }

} // namespace GameEffects::Effects
