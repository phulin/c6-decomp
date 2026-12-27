#include "GameEffects/Requirements/UnitHasPromotion.hpp"
#include "GameCore/Definition/UnitPromotion.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IUnitInterface.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Requirements/UnitHasPromotion.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2396fb0
const char * UnitHasPromotion::GetTypeName() { return "REQUIREMENT_UNIT_HAS_PROMOTION"; }

// Linux XP2 RVA 0x2396fc0
void UnitHasPromotion::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2396fd0
bool UnitHasPromotion::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    GameEffects::ArgumentProcessor argumentProcessor(parameters);
    const auto promotion = argumentProcessor.GetDefinitionIndex(
        "UnitPromotionType", GameCore::Definitions::GetUnitPromotionDefinitions(), UINT32_MAX);
    bool hasPromotion = false;
    const auto * view = GetSubject()->QueryInterface<GameEffects::IUnitInterface>();
    if (view) {
        const auto* unit = view->GetUnit();
        hasPromotion = unit &&
            unit->GetExperience().HasPromotion(GameCore::UnitPromotionTypes(promotion));
    }
    SetState(hasPromotion ? GameEffects::RequirementState::AlwaysMet
                          : GameEffects::RequirementState::NeverMet);
    return true;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/UnitHasPromotion.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitHasPromotion>> autoregUnitHasPromotion;
}
