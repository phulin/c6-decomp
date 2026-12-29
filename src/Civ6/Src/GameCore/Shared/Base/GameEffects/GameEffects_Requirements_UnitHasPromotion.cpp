#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_UnitHasPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.parts/UnitPromotion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitHasPromotion>> autoregUnitHasPromotion;
}
