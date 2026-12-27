#include "FixedPointT.inl"
#include "GameCore/City/Culture.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/AddExpendedGreatPersonTiles.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AddExpendedGreatPersonTiles.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2343d70
const char * AddExpendedGreatPersonTiles::GetTypeName() { return "EFFECT_ADD_EXPENDED_GREAT_PERSON_TILES"; }

// Linux XP2 RVA 0x2343d80
void AddExpendedGreatPersonTiles::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2343d90
bool AddExpendedGreatPersonTiles::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2343e10
bool AddExpendedGreatPersonTiles::Apply(GameEffects::CityReference object) {
    object->EditCulture().ChangeExpendedGreatPersonTiles(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x2343e30
bool AddExpendedGreatPersonTiles::Remove(GameEffects::CityReference object) {
    object->EditCulture().ChangeExpendedGreatPersonTiles(static_cast<int>(0u - m_iAmount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AddExpendedGreatPersonTiles.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AddExpendedGreatPersonTiles>> autoregAddExpendedGreatPersonTiles;
}
