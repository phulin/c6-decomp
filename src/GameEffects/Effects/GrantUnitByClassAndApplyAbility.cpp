#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/GrantUnitByClassAndApplyAbility.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Unit.inl"
#include "GameCore/Definition/UnitPromotionClass.inl"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/AttachModifierResult.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/ICityInterface.hpp"
#include "GameEffects/IUnitInterface.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/ModifierSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/GrantUnitByClassAndApplyAbility.cpp.h"

// Linux XP2 RVA 0x236dd70
bool GameEffects::Effects::GrantUnitByClassAndApplyAbility::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236d8e0
const char * GrantUnitByClassAndApplyAbility::GetTypeName() { return "EFFECT_GRANT_UNIT_OF_CLASS_AND_APPLY_ABILITY"; }

// Linux XP2 RVA 0x236d8f0
void GrantUnitByClassAndApplyAbility::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236d900
bool GrantUnitByClassAndApplyAbility::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_eClass = GameCore::UnitPromotionClassTypes(
        args.GetDefinitionIndex("UnitPromotionClassType", GameCore::Definitions::GetUnitPromotionClassDefinitions(), -1));
    m_pGameEffects = &parameters.GameEffects;
    m_Owner = parameters.Owner;
    m_ModifierId = args.GetStringValue("ModifierId", "");
    return true;
}

// Linux XP2 RVA 0x236da80
bool GrantUnitByClassAndApplyAbility::Apply(const GameEffects::ModifierObjectReference & object, int) {
    auto * cityInterface = object->QueryInterface<GameEffects::ICityInterface>();
    auto * unitInterface = object->QueryInterface<GameEffects::IUnitInterface>();
    GameCore::PlayerTypes owner = GameCore::PlayerTypes(-1);
    GameCore::PlotCoord location;
    // XP2 expects a city interface or a live unit to supply the city pointer.
    GameCore::City::Instance * city;
    if (cityInterface) {
        auto * current = cityInterface->EditCity();
        city = current;
        if (current) {
            location = current->GetLocation();
            owner = current->GetOwner();
        }
    }
    if (unitInterface) {
        if (const auto * unit = unitInterface->GetUnit()) {
            location = unit->GetLocation();
            city = GameCore::Context::Globals::GetPlayer(unit->GetOwner()).GetCities().GetCapitalCity();
            owner = unit->GetOwner();
        }
    }
    if (!city || !location.IsValid() || owner == GameCore::PlayerTypes(-1)) return false;

    const GameCore::Player::Instance & player = GameCore::Context::Globals::GetPlayer(owner);
    GameCore::UnitTypes unitType = player.GetStats().GetBestUnitOfPromotionClass(m_eClass);
    if (!GameCore::Definitions::GetUnitDefinitions().Find(static_cast<uint32_t>(unitType))) {
        const auto & definitions = GameCore::Definitions::GetUnitDefinitions();
        int lowestStrength = 0x7fffffff;
        for (auto definition = definitions.begin(), definitionEnd = definitions.end();
             definition != definitionEnd; ++definition) {
            if (!player.GetUnits().CanEverTrain(GameCore::UnitTypes((*definition)->GetCollectionIndex()))) continue;
            const auto * promotionClass = (*definition)->GetPromotionClassReference();
            if (!promotionClass || promotionClass->GetCollectionIndex() != static_cast<uint32_t>(m_eClass)) continue;
            const int strength = std::max((*definition)->GetCombat(), (*definition)->GetRangedCombat());
            if (strength >= lowestStrength) continue;
            lowestStrength = strength;
            unitType = GameCore::UnitTypes((*definition)->GetCollectionIndex());
        }
    }
    if (unitType == GameCore::UnitTypes(-1)) return true;
    GameCore::Unit::Instance * unit = GameCore::City::Manager::CreateUnit(
        city, unitType, location, GameCore::MilitaryFormationTypes(0), false);
    if (!unit) return false;
    GameEffects::ModifierObjectReference createdObject;
    createdObject = GameEffects::MakeObject(unit);
    if (!createdObject) return false;
    const GameEffects::AttachModifierResult attachResult =
        m_pGameEffects->GetModifierSystem().AttachModifier(createdObject, m_ModifierId, true);
    static_cast<void>(attachResult);
    return true;
}

// Linux XP2 RVA 0x236dd60
bool GrantUnitByClassAndApplyAbility::Remove(const GameEffects::ModifierObjectReference & object, int modifierId) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/GrantUnitByClassAndApplyAbility.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitByClassAndApplyAbility>> autoregGrantUnitByClassAndApplyAbility;
}
