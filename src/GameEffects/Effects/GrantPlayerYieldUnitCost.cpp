#include "GameEffects/Effects/GrantPlayerYieldUnitCost.hpp"

#include "GameCore/Unit/Promotions.hpp"
#include "GameCore/City/Gold.hpp"

#include <algorithm>

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236c2f0
const char* GrantPlayerYieldUnitCost::GetTypeName() { return "EFFECT_GRANT_PLAYER_YIELD_PERCENT_UNIT_COST"; }

// Linux XP2 RVA 0x236c300
void GrantPlayerYieldUnitCost::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x24ebcd0
GrantPlayerYieldUnitCost::GrantPlayerYieldUnitCost(c6::modifiers::AttachmentBindings& bindings)
    : UnitEffect(bindings) {}

// Linux XP2 RVA 0x2434730
GrantPlayerYieldUnitCost::~GrantPlayerYieldUnitCost() = default;

// Linux XP2 RVA 0x236c310
bool GrantPlayerYieldUnitCost::Initialize(const c6::modifiers::Definition& definition) {
    c6::modifiers::ArgumentProcessor args(definition, context);
    args.functions = data_.functions;
    if (!data_.yields) throw std::logic_error("missing yield definitions");
    std::string name;
    m_Yield = 0;
    if (args.TryGetValue("YieldType", name)) {
        const auto hash = c6::initialization::MakeHash(name.c_str());
        const auto& rows = data_.yields->yields;
        const auto row = std::ranges::find(rows, hash, &c6::plot_yield::Yield::hash);
        if (row != rows.end()) m_Yield = int(row - rows.begin());
    }
    m_UnitCostPercent = args.GetNumericValue("UnitCostPercent", 0) >> 8;
    return true;
}

// Linux XP2 RVA 0x236c3d0
bool GrantPlayerYieldUnitCost::Apply(const Unit& object) {
    const auto owner = object.GetOwner();
    const auto& manager = c6::initialization::UnitManager::ForPlayer(data_.grants, owner);
    const auto rows = manager.training.definitions;
    const auto type = object.GetType();
    if (std::size_t(type) >= rows.size()) return false;
    auto* grants = manager.owner.grants;
    const auto gold = c6::CityPurchase::CalculatePurchaseCostFromProductionCost(
        rows[type].cost, c6::PurchaseYield::gold);
    const auto cost = std::int32_t(std::uint32_t(grants->AdjustForGameSpeed(gold)) << 8);
    if (cost <= 0) return false;
    // XP2 tests the Q8 amount before converting the award to whole units.
    const auto product = std::int32_t(std::uint32_t(cost) * std::uint32_t(m_UnitCostPercent));
    const auto amount = product / 100;
    if (amount <= 0) return false;
    grants->GrantYield(owner, m_Yield, amount & ~255, data_.yields->types);
    return true;
}

// Linux XP2 RVA 0x236c530
bool GrantPlayerYieldUnitCost::Remove(const Unit&) { return true; }

} // namespace GameEffects::Effects
