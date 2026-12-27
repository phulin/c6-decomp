#include "FixedPointT.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Effects/AdjustPlayerAlliedWarWarmongerDiscount.hpp"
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
#include "au/GameEffects/Effects/AdjustPlayerAlliedWarWarmongerDiscount.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234dfc0
const char * AdjustPlayerAlliedWarWarmongerDiscount::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ALLIED_WAR_DISCOUNT"; }

// Linux XP2 RVA 0x234dfd0
void AdjustPlayerAlliedWarWarmongerDiscount::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234dfe0
bool AdjustPlayerAlliedWarWarmongerDiscount::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Discount = args.GetNumericValue("Discount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x234e060
bool AdjustPlayerAlliedWarWarmongerDiscount::Apply(GameEffects::PlayerReference object) {
    object->EditDiplomacy().ChangeAlliedWarWarmongerDiscount(m_Discount);
    return true;
}

// Linux XP2 RVA 0x234e080
bool AdjustPlayerAlliedWarWarmongerDiscount::Remove(GameEffects::PlayerReference object) {
    object->EditDiplomacy().ChangeAlliedWarWarmongerDiscount(static_cast<int>(0u - m_Discount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerAlliedWarWarmongerDiscount.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliedWarWarmongerDiscount>> autoregAdjustPlayerAlliedWarWarmongerDiscount;
}
