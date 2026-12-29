#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_GrantUnitByClassAndApplyAbility.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.parts/UnitPromotionClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitByClassAndApplyAbility>> autoregGrantUnitByClassAndApplyAbility;
}
