#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustExtraUnitCopyTag.hpp"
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
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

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

// Linux XP2 RVA 0x234bf50
bool AdjustExtraUnitCopyTag::GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const { return false; }

// Linux XP2 RVA 0x234bf60
bool AdjustExtraUnitCopyTag::GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::string & value) const { return false; }

} // namespace GameEffects::Effects
