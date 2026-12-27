#include "FixedPointT.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Effects/AdjustPlayerMaxWarmongerPercent.hpp"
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
#include "au/GameEffects/Effects/AdjustPlayerMaxWarmongerPercent.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234f420
const char * AdjustPlayerMaxWarmongerPercent::GetTypeName() { return "EFFECT_ADJUST_PLAYER_MAX_WARMONGER_PERCENT"; }

// Linux XP2 RVA 0x234f430
void AdjustPlayerMaxWarmongerPercent::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234f440
bool AdjustPlayerMaxWarmongerPercent::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_MaxPercent = args.GetNumericValue("MaxPercent", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x234f4c0
bool AdjustPlayerMaxWarmongerPercent::Apply(GameEffects::PlayerReference object) {
    object->EditDiplomacy().SetMaxWarmongerPercent(m_MaxPercent);
    return true;
}

// Linux XP2 RVA 0x234f4e0
bool AdjustPlayerMaxWarmongerPercent::Remove(GameEffects::PlayerReference object) {
    object->EditDiplomacy().SetMaxWarmongerPercent(0);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerMaxWarmongerPercent.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerMaxWarmongerPercent>> autoregAdjustPlayerMaxWarmongerPercent;
}
