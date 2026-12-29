#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustExtraUnitCopyTag.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraUnitCopyTag>> autoregAdjustExtraUnitCopyTag;
}
