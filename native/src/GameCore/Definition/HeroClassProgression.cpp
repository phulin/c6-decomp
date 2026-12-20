#include "GameCore/Definition/HeroClassProgression.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/HeroClass.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2239cd0
void GameCore::Definition::HeroClassProgression::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2296b00
int32 GameCore::Definition::HeroClassProgression::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22dd280
void GameCore::Definition::HeroClassProgression::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x265ae80
uint32 GameCore::Definition::HeroClassProgression::GetHeroClassTypeHash() const {
    return m_HeroClassTypeHash;
}

// Linux XP2 RVA 0x265ae90
uint32 GameCore::Definition::HeroClassProgression::GetEraTypeHash() const {
    return m_EraTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fec10
void HeroClassProgression::SetEraType(const char * eraType) {
    m_EraType = eraType ? eraType : "";
    m_EraTypeHash = eraType ? GameCore::Utilities::MakeHash(eraType) : 0;
}

// Linux XP2 RVA 0x21fec50
void HeroClassProgression::SetHeroClassType(const char * heroClassType) {
    m_HeroClassType = heroClassType ? heroClassType : "";
    m_HeroClassTypeHash = heroClassType ? GameCore::Utilities::MakeHash(heroClassType) : 0;
}

// Linux XP2 RVA 0x2296b70
void HeroClassProgression::SetHeroClassReference(const GameCore::Definition::HeroClass * heroClassReference) { m_HeroClassReference = heroClassReference; }

// Linux XP2 RVA 0x231ca10
void HeroClassProgression::ResolveProperties(::Database::IDatabaseQuery1 *) {}

} // namespace GameCore::Definition
