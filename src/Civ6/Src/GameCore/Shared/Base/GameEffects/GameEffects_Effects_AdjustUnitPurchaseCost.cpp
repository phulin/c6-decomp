#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitPurchaseCost.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPurchaseCost>> autoregAdjustUnitPurchaseCost;
}
