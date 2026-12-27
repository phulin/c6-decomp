#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustUnitProduction.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/ICityInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitProduction.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitProduction>> autoregAdjustUnitProduction;
}
