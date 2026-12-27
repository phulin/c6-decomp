#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustExtraUnitCopyTag.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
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
#include "au/GameEffects/Effects/AdjustExtraUnitCopyTag.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2488a10
AdjustExtraUnitCopyTag::AdjustExtraUnitCopyTag()
    : m_Tag() {}

} // namespace GameEffects::Effects

// Linux XP2 RVA 0x234bc80
void GameEffects::Effects::AdjustExtraUnitCopyTag::AttachModifier(int modifierId) {
}

// Linux XP2 RVA 0x234bc90
void GameEffects::Effects::AdjustExtraUnitCopyTag::DetachModifier(int modifierId) {
}

// Linux XP2 RVA 0x2431b80
void GameEffects::Effects::AdjustExtraUnitCopyTag::BeforeUpdate(int modifierId) {
}

// Linux XP2 RVA 0x2431b90
void GameEffects::Effects::AdjustExtraUnitCopyTag::AfterUpdate(int modifierId) {
}

// Linux XP2 RVA 0x2431ba0
bool GameEffects::Effects::AdjustExtraUnitCopyTag::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234bb20
const char * AdjustExtraUnitCopyTag::GetTypeName() { return "EFFECT_ADJUST_EXTRA_UNIT_COPY_TAG"; }

// Linux XP2 RVA 0x234bb30
void AdjustExtraUnitCopyTag::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234bb40
bool AdjustExtraUnitCopyTag::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_Tag = args.GetStringValue("Tag", "");
    return true;
}

// Linux XP2 RVA 0x234bca0
bool AdjustExtraUnitCopyTag::Apply(const GameEffects::ModifierObjectReference & object, int) {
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

// Linux XP2 RVA 0x234bd10
bool AdjustExtraUnitCopyTag::Apply(GameEffects::CityReference object) {
    object->EditBuildQueue().ChangeExtraUnitCopyTag(m_Tag, m_Amount);
    return true;
}

// Linux XP2 RVA 0x234bd80
bool AdjustExtraUnitCopyTag::Apply(GameEffects::PlayerReference object) {
    object->EditUnits().ChangeExtraUnitCopyTag(m_Tag, m_Amount);
    return true;
}

// Linux XP2 RVA 0x234bdf0
bool AdjustExtraUnitCopyTag::Remove(const GameEffects::ModifierObjectReference & object, int) {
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

// Linux XP2 RVA 0x234be60
bool AdjustExtraUnitCopyTag::Remove(GameEffects::CityReference object) {
    object->EditBuildQueue().ChangeExtraUnitCopyTag(m_Tag, static_cast<int>(0u - m_Amount));
    return true;
}

// Linux XP2 RVA 0x234bed0
bool AdjustExtraUnitCopyTag::Remove(GameEffects::PlayerReference object) {
    object->EditUnits().ChangeExtraUnitCopyTag(m_Tag, static_cast<int>(0u - m_Amount));
    return true;
}

// Linux XP2 RVA 0x234bf50
bool AdjustExtraUnitCopyTag::GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const { return false; }

// Linux XP2 RVA 0x234bf60
bool AdjustExtraUnitCopyTag::GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::string & value) const { return false; }


// Linux XP2 RVA 0x234bf40
void AdjustExtraUnitCopyTag::PushTextArguments(LocalizedString&, int, ModifierObjectReference) const {}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustExtraUnitCopyTag.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraUnitCopyTag>> autoregAdjustExtraUnitCopyTag;
}
