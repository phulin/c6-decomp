#include "FixedPointT.inl"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameEffects/Effects/AdjustExtraUnitCopy.hpp"
#include "GameCore/City/Instance.inl"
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
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/ICityInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustExtraUnitCopy.cpp.h"

// Linux XP2 RVA 0x234b970
void GameEffects::Effects::AdjustExtraUnitCopy::AttachModifier(int modifierId) {
}

// Linux XP2 RVA 0x234b980
void GameEffects::Effects::AdjustExtraUnitCopy::DetachModifier(int modifierId) {
}

// Linux XP2 RVA 0x2431b20
void GameEffects::Effects::AdjustExtraUnitCopy::BeforeUpdate(int modifierId) {
}

// Linux XP2 RVA 0x2431b30
void GameEffects::Effects::AdjustExtraUnitCopy::AfterUpdate(int modifierId) {
}

// Linux XP2 RVA 0x2431b40
bool GameEffects::Effects::AdjustExtraUnitCopy::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2488490
AdjustExtraUnitCopy::AdjustExtraUnitCopy() = default;

// Linux XP2 RVA 0x234b890
const char * AdjustExtraUnitCopy::GetTypeName() { return "EFFECT_ADJUST_EXTRA_UNIT_COPY"; }

// Linux XP2 RVA 0x234b8a0
void AdjustExtraUnitCopy::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234b8b0
bool AdjustExtraUnitCopy::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_Unit = GameCore::UnitTypes(
        args.GetDefinitionIndex("UnitType", GameCore::Definitions::GetUnitDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x234b990
bool AdjustExtraUnitCopy::Apply(const GameEffects::ModifierObjectReference & object, int) {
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

// Linux XP2 RVA 0x234ba00
bool AdjustExtraUnitCopy::Apply(GameEffects::CityReference object) {
    object->EditBuildQueue().ChangeExtraUnitCopy(m_Unit, m_Amount);
    return true;
}

// Linux XP2 RVA 0x234bab0
bool AdjustExtraUnitCopy::Remove(GameEffects::CityReference object) {
    object->EditBuildQueue().ChangeExtraUnitCopy(m_Unit, static_cast<int>(0u - m_Amount));
    return true;
}

// Linux XP2 RVA 0x234ba20
bool AdjustExtraUnitCopy::Apply(GameEffects::PlayerReference object) {
    object->EditUnits().ChangeExtraUnitCopy(m_Unit, m_Amount);
    return true;
}

// Linux XP2 RVA 0x234bad0
bool AdjustExtraUnitCopy::Remove(GameEffects::PlayerReference object) {
    object->EditUnits().ChangeExtraUnitCopy(m_Unit, static_cast<int>(0u - m_Amount));
    return true;
}

// Linux XP2 RVA 0x234ba40
bool AdjustExtraUnitCopy::Remove(const GameEffects::ModifierObjectReference & object, int) {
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

// Linux XP2 RVA 0x234bb00
bool AdjustExtraUnitCopy::GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const { return false; }

// Linux XP2 RVA 0x234bb10
bool AdjustExtraUnitCopy::GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::string & value) const { return false; }


// Linux XP2 RVA 0x234baf0
void AdjustExtraUnitCopy::PushTextArguments(LocalizedString&, int, ModifierObjectReference) const {}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustExtraUnitCopy.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraUnitCopy>> autoregAdjustExtraUnitCopy;
}
