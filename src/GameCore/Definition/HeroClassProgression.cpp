#include "GameCore/Definition/HeroClassProgression.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fec10
void HeroClassProgression::SetEraType(const char* eraType) {
    m_EraType = eraType ? eraType : "";
    m_EraTypeHash = eraType ? GameCore::Utilities::MakeHash(eraType) : 0;
}

// Linux XP2 RVA 0x21fec50
void HeroClassProgression::SetHeroClassType(const char* heroClassType) {
    m_HeroClassType = heroClassType ? heroClassType : "";
    m_HeroClassTypeHash = heroClassType ? GameCore::Utilities::MakeHash(heroClassType) : 0;
}

// Linux XP2 RVA 0x2239c50
HeroClassProgression::HeroClassProgression() = default;

// Linux XP2 RVA 0x227d230
// Linux XP2 RVA 0x227d260
HeroClassProgression::~HeroClassProgression() = default;

// Linux XP2 RVA 0x231ca10
void HeroClassProgression::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
