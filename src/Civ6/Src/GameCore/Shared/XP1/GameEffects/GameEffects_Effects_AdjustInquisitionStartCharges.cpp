#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustInquisitionStartCharges.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustInquisitionStartCharges.cpp.h"

// Linux XP2 RVA 0x23a55f0
bool GameEffects::Effects::AdjustInquisitionStartCharges::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a5500
const char * AdjustInquisitionStartCharges::GetTypeName() { return "EFFECT_ADJUST_INQUISITION_START_CHARGES"; }

// Linux XP2 RVA 0x23a5510
void AdjustInquisitionStartCharges::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a5520
bool AdjustInquisitionStartCharges::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", -1).AsInt();
    return true;
}

// Linux XP2 RVA 0x23a55b0
bool AdjustInquisitionStartCharges::Apply(GameEffects::PlayerReference object) {
    object->EditReligion().SetStartInquisitionCharges(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23a55d0
bool AdjustInquisitionStartCharges::Remove(GameEffects::PlayerReference object) {
    object->EditReligion().SetStartInquisitionCharges(-1);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustInquisitionStartCharges>> autoregAdjustInquisitionStartCharges;
}
