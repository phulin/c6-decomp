#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustExtraUnitCopy.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustExtraUnitCopy>> autoregAdjustExtraUnitCopy;
}
