#include "FixedPointT.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameEffects/Effects/AdjustPlayerFaithFromDispersal.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerFaithFromDispersal.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234e690
const char * AdjustPlayerFaithFromDispersal::GetTypeName() { return "EFFECT_ADJUST_PLAYER_FAITH_FROM_DISPERSAL"; }

// Linux XP2 RVA 0x234e6a0
void AdjustPlayerFaithFromDispersal::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234e6b0
bool AdjustPlayerFaithFromDispersal::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x234e750
bool AdjustPlayerFaithFromDispersal::Remove(GameEffects::PlayerReference object) {
    object->EditReligion().ChangeFaithFromDispersal(static_cast<int>(0u - m_Amount));
    return true;
}

// Linux XP2 RVA 0x234e730
bool AdjustPlayerFaithFromDispersal::Apply(GameEffects::PlayerReference object) {
    object->EditReligion().ChangeFaithFromDispersal(m_Amount);
    return false;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerFaithFromDispersal.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerFaithFromDispersal>> autoregAdjustPlayerFaithFromDispersal;
}
