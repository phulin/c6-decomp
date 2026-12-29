#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_GrantCityOwnerInfluenceTokenWonder.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantCityOwnerInfluenceTokenWonder>> autoregGrantCityOwnerInfluenceTokenWonder;
}
