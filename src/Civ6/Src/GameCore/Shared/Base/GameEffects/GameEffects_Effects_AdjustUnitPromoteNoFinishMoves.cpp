#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitPromoteNoFinishMoves.h"
#include "au/GameEffects/Effects/UnitModifiers.cpp.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustUnitPromoteNoFinishMoves.cpp.h"

// Linux XP2 RVA 0x235a920
bool GameEffects::Effects::AdjustUnitPromoteNoFinishMoves::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235a840
const char * AdjustUnitPromoteNoFinishMoves::GetTypeName() { return "EFFECT_ADJUST_UNIT_PROMOTE_NO_FINISH_MOVES"; }

// Linux XP2 RVA 0x235a850
void AdjustUnitPromoteNoFinishMoves::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x235a860
bool AdjustUnitPromoteNoFinishMoves::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_NoFinishMoves = args.GetBooleanValue("NoFinishMoves", false);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPromoteNoFinishMoves>> autoregAdjustUnitPromoteNoFinishMoves;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235a8c0
bool AdjustUnitPromoteNoFinishMoves::Apply(GameEffects::UnitReference object) {
    const bool noFinishMoves = m_NoFinishMoves;
    auto& experience = object->EditExperience();
    if (noFinishMoves) experience.ChangePromoteNoFinishMoves(1);
    else experience.ChangePromoteNoFinishMoves(-1);
    return true;
}

// Linux XP2 RVA 0x235a8f0
bool AdjustUnitPromoteNoFinishMoves::Remove(GameEffects::UnitReference object) {
    const bool noFinishMoves = m_NoFinishMoves;
    auto& experience = object->EditExperience();
    if (noFinishMoves) experience.ChangePromoteNoFinishMoves(-1);
    else experience.ChangePromoteNoFinishMoves(1);
    return true;
}

} // namespace GameEffects::Effects
