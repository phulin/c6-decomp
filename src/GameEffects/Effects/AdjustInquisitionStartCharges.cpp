#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustInquisitionStartCharges.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Religion.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustInquisitionStartCharges.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustInquisitionStartCharges>> autoregAdjustInquisitionStartCharges;
}
