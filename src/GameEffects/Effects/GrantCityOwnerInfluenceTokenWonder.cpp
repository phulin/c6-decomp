#include "GameEffects/Effects/GrantCityOwnerInfluenceTokenWonder.hpp"

#include "c6/found_city/found_city.hpp"
#include "c6/fixed_point.hpp"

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
bool GrantCityOwnerInfluenceTokenWonder::Initialize(const c6::modifiers::Definition& definition) {
    c6::modifiers::ArgumentProcessor arguments(definition, context);
    m_Amount = c6::FixedPointT<8>::AsInt(arguments.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2369c70
bool GrantCityOwnerInfluenceTokenWonder::Apply(c6::found_city::Record& city) {
    city.ChangeWonderGrantEnvoys(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2369c90
bool GrantCityOwnerInfluenceTokenWonder::Remove(c6::found_city::Record& city) {
    city.ChangeWonderGrantEnvoys(-m_Amount);
    return true;
}

} // namespace GameEffects::Effects
