#include "GameEffects/Effects/AdjustExtraUnitCopy.hpp"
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

} // namespace GameEffects::Effects
