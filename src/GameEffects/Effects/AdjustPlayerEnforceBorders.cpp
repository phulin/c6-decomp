#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Effects/AdjustPlayerEnforceBorders.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerEnforceBorders.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234e5b0
const char * AdjustPlayerEnforceBorders::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ENFORCE_BORDERS"; }

// Linux XP2 RVA 0x234e5c0
void AdjustPlayerEnforceBorders::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234e5d0
bool AdjustPlayerEnforceBorders::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_bEnable = args.GetBooleanValue("Enable", true);
    return true;
}

// Linux XP2 RVA 0x234e640
bool AdjustPlayerEnforceBorders::Apply(GameEffects::PlayerReference object) {
    object->EditDiplomacy().SetCanEnforceBorders(m_bEnable);
    return true;
}

// Linux XP2 RVA 0x234e660
bool AdjustPlayerEnforceBorders::Remove(GameEffects::PlayerReference object) {
    object->EditDiplomacy().SetCanEnforceBorders(!m_bEnable);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerEnforceBorders.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEnforceBorders>> autoregAdjustPlayerEnforceBorders;
}
