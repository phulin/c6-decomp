#include "GameEffects/Effects/GrantCityOwnerInfluenceTokenWonder.hpp"

#include "GameCore/City/Founding.hpp"
#include "FixedPointT.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2369bd0
const char* GrantCityOwnerInfluenceTokenWonder::GetTypeName() { return "EFFECT_GRANT_CITY_OWNER_INFLUENCE_TOKEN_WONDER"; }

// Linux XP2 RVA 0x2369be0
void GrantCityOwnerInfluenceTokenWonder::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x24e29c0
GrantCityOwnerInfluenceTokenWonder::GrantCityOwnerInfluenceTokenWonder() = default;

// Linux XP2 RVA 0x2434390
GrantCityOwnerInfluenceTokenWonder::~GrantCityOwnerInfluenceTokenWonder() = default;

// Linux XP2 RVA 0x2369bf0
bool GrantCityOwnerInfluenceTokenWonder::Initialize(const Simulation::Modifiers::Definition& definition) {
    GameEffects::ArgumentProcessor arguments(definition, context);
    m_Amount = FixedPointT<8>::AsInt(arguments.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2369c70
bool GrantCityOwnerInfluenceTokenWonder::Apply(GameCore::City::Instance& city) {
    city.ChangeWonderGrantEnvoys(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2369c90
bool GrantCityOwnerInfluenceTokenWonder::Remove(GameCore::City::Instance& city) {
    city.ChangeWonderGrantEnvoys(-m_Amount);
    return true;
}

} // namespace GameEffects::Effects
