#include "Types/Vector.inl"
#include "GameEffects/Effects/AdjustUnitPurchaseCost.hpp"
#include "FixedPointT.inl"
#include "GameCore/City/Gold.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitPurchaseCost.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235aae0
const char * AdjustUnitPurchaseCost::GetTypeName() { return "EFFECT_ADJUST_UNIT_PURCHASE_COST"; }

// Linux XP2 RVA 0x235aaf0
void AdjustUnitPurchaseCost::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x235ab00
bool AdjustUnitPurchaseCost::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    std::array<unsigned int, 32> units;
    const auto end = args.GetDefinitionIndices("UnitType", GameCore::Definitions::GetUnitDefinitions(), units);
    m_Units.clear();
    m_Units.reserve(units.size());
    for (auto it = units.begin(); it != end; ++it)
        m_Units.push_back(GameCore::UnitTypes(*it));

    std::array<FixedPointT<8u>, 32> amounts;
    const auto last = args.GetNumericValues("Amount", amounts);
    m_Amounts.clear();
    m_Amounts.reserve(amounts.size());
    for (auto it = amounts.begin(); it != last; ++it)
        m_Amounts.push_back(it->AsInt());
    return true;
}

// Linux XP2 RVA 0x235ac60
bool AdjustUnitPurchaseCost::Apply(GameEffects::CityReference object) {
    if (m_Amounts.size() == 0) return false;
    auto & player = GameCore::Context::Globals::GetPlayer(object->GetOwner());
    for (std::size_t i = 0; i < m_Units.size(); ++i) {
        const auto unit = player.GetUnits().GetBuildUnit(m_Units[i]);
        if (unit != GameCore::UnitTypes::NO_UNIT) {
            const std::size_t amountIndex = i < m_Amounts.size() ? i : 0;
            const int amount = m_Amounts[amountIndex];
            object->EditGold().ChangeUnitCostModifier(unit, amount);
        }
    }
    return true;
}

// Linux XP2 RVA 0x235ad50
bool AdjustUnitPurchaseCost::Remove(GameEffects::CityReference object) {
    if (m_Amounts.size() == 0) return false;
    auto & player = GameCore::Context::Globals::GetPlayer(object->GetOwner());
    for (std::size_t i = 0; i < m_Units.size(); ++i) {
        const auto unit = player.GetUnits().GetBuildUnit(m_Units[i]);
        if (unit != GameCore::UnitTypes::NO_UNIT) {
            const std::size_t amountIndex = i < m_Amounts.size() ? i : 0;
            const int amount = static_cast<int>(0u - static_cast<unsigned int>(m_Amounts[amountIndex]));
            object->EditGold().ChangeUnitCostModifier(unit, amount);
        }
    }
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitPurchaseCost.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPurchaseCost>> autoregAdjustUnitPurchaseCost;
}
