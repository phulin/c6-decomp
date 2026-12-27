#include "FixedPointT.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/GrantCityOwnerInfluenceTokenWonder.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/GrantCityOwnerInfluenceTokenWonder.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2369bd0
const char * GrantCityOwnerInfluenceTokenWonder::GetTypeName() { return "EFFECT_GRANT_CITY_OWNER_INFLUENCE_TOKEN_WONDER"; }

// Linux XP2 RVA 0x2369be0
void GrantCityOwnerInfluenceTokenWonder::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2369bf0
bool GrantCityOwnerInfluenceTokenWonder::Initialize(const GameEffects::EffectParameters & parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    m_Amount = arguments.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2369c70
bool GrantCityOwnerInfluenceTokenWonder::Apply(GameEffects::CityReference object) {
    object->ChangeWonderGrantEnvoys(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2369c90
bool GrantCityOwnerInfluenceTokenWonder::Remove(GameEffects::CityReference object) {
    object->ChangeWonderGrantEnvoys(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/GrantCityOwnerInfluenceTokenWonder.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityOwnerInfluenceTokenWonder>> autoregGrantCityOwnerInfluenceTokenWonder;
}
