#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustUnitProduction.cpp.h"

// Linux XP2 RVA 0x235a390
void GameEffects::Effects::AdjustUnitProduction::AttachModifier(int modifierId) {
}

// Linux XP2 RVA 0x235a3a0
void GameEffects::Effects::AdjustUnitProduction::DetachModifier(int modifierId) {
}

// Linux XP2 RVA 0x24334f0
void GameEffects::Effects::AdjustUnitProduction::BeforeUpdate(int modifierId) {
}

// Linux XP2 RVA 0x2433500
void GameEffects::Effects::AdjustUnitProduction::AfterUpdate(int modifierId) {
}

// Linux XP2 RVA 0x2433510
bool GameEffects::Effects::AdjustUnitProduction::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235a230
bool AdjustUnitProduction::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);

    std::array<unsigned int, 32> units;
    const auto end = args.GetDefinitionIndices("UnitType", GameCore::Definitions::GetUnitDefinitions(), units);
    m_Units.clear();
    m_Units.reserve(units.size());
    for (auto it = units.begin(); it != end; ++it)
        m_Units.push_back(GameCore::UnitTypes(*it));

    std::array<GameCore::FixedPoint, 32> amounts;
    const auto last = args.GetNumericValues("Amount", amounts);
    m_ProductionModifiers.clear();
    m_ProductionModifiers.reserve(amounts.size());
    for (auto it = amounts.begin(); it != last; ++it)
        m_ProductionModifiers.push_back(it->AsInt());
    return true;
}

// Linux XP2 RVA 0x235a3b0
bool AdjustUnitProduction::Apply(const GameEffects::ModifierObjectReference & object, int) {
    auto * cityInterface = object->TryQueryInterface<GameEffects::ICityInterface>();
    auto * playerInterface = object->TryQueryInterface<GameEffects::IPlayerInterface>();
    if (cityInterface) {
        auto * city = cityInterface->EditCity();
        if (city) return Apply(city);
    } else if (playerInterface) {
        auto * player = playerInterface->EditPlayer();
        if (player) return Apply(player);
    }
    return false;
}

// Linux XP2 RVA 0x235a420
bool AdjustUnitProduction::Apply(GameEffects::CityReference city) {
    if (!m_ProductionModifiers.size()) return false;

    auto & buildQueue = city->EditBuildQueue();
    auto & player = GameCore::Context::Globals::GetPlayer(city->GetOwner());
    for (std::size_t i = 0; i < m_Units.size(); ++i) {
        const auto unit = player.GetUnits().GetBuildUnit(m_Units[i]);
        if (unit == GameCore::UnitTypes(-1)) {
            continue;
        }

        const auto modifierIndex = i < m_ProductionModifiers.size() ? i : 0;
        buildQueue.ChangeProductionModifier(unit, m_ProductionModifiers[modifierIndex]);
    }
    return true;
}

// Linux XP2 RVA 0x235a500
bool AdjustUnitProduction::Apply(GameEffects::PlayerReference player) {
    if (!m_ProductionModifiers.size()) return false;

    auto & units = player->EditUnits();
    for (std::size_t i = 0; i < m_Units.size(); ++i) {
        const auto unit = player->GetUnits().GetBuildUnit(m_Units[i]);
        if (unit == GameCore::UnitTypes(-1)) {
            continue;
        }

        const auto modifierIndex = i < m_ProductionModifiers.size() ? i : 0;
        units.ChangeProductionModifier(unit, m_ProductionModifiers[modifierIndex]);
    }
    return true;
}

// Linux XP2 RVA 0x235a5d0
bool AdjustUnitProduction::Remove(const GameEffects::ModifierObjectReference & object, int) {
    auto * cityInterface = object->TryQueryInterface<GameEffects::ICityInterface>();
    auto * playerInterface = object->TryQueryInterface<GameEffects::IPlayerInterface>();
    if (cityInterface) {
        auto * city = cityInterface->EditCity();
        if (city) return Remove(city);
    } else if (playerInterface) {
        auto * player = playerInterface->EditPlayer();
        if (player) return Remove(player);
    }
    return false;
}

// Linux XP2 RVA 0x235a640
bool AdjustUnitProduction::Remove(GameEffects::CityReference city) {
    if (!m_ProductionModifiers.size()) return false;

    auto & buildQueue = city->EditBuildQueue();
    auto & player = GameCore::Context::Globals::GetPlayer(city->GetOwner());
    for (std::size_t i = 0; i < m_Units.size(); ++i) {
        const auto unit = player.GetUnits().GetBuildUnit(m_Units[i]);
        if (unit == GameCore::UnitTypes(-1)) {
            continue;
        }

        const auto modifierIndex = i < m_ProductionModifiers.size() ? i : 0;
        const auto modifier = static_cast<int>(0u - static_cast<unsigned int>(m_ProductionModifiers[modifierIndex]));
        buildQueue.ChangeProductionModifier(unit, modifier);
    }
    return true;
}

// Linux XP2 RVA 0x235a730
bool AdjustUnitProduction::Remove(GameEffects::PlayerReference player) {
    if (!m_ProductionModifiers.size()) return false;

    auto & units = player->EditUnits();
    for (std::size_t i = 0; i < m_Units.size(); ++i) {
        const auto unit = player->GetUnits().GetBuildUnit(m_Units[i]);
        if (unit == GameCore::UnitTypes(-1)) {
            continue;
        }

        const auto modifierIndex = i < m_ProductionModifiers.size() ? i : 0;
        const auto modifier = static_cast<int>(0u - static_cast<unsigned int>(m_ProductionModifiers[modifierIndex]));
        units.ChangeProductionModifier(unit, modifier);
    }
    return true;
}

// Linux XP2 RVA 0x235a210
const char * AdjustUnitProduction::GetTypeName() { return "EFFECT_ADJUST_UNIT_PRODUCTION"; }

// Linux XP2 RVA 0x235a220
void AdjustUnitProduction::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x235a810
void AdjustUnitProduction::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {}

// Linux XP2 RVA 0x235a820
bool AdjustUnitProduction::GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const { return false; }

// Linux XP2 RVA 0x235a830
bool AdjustUnitProduction::GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::string & value) const { return false; }

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitProduction>> autoregAdjustUnitProduction;
}
