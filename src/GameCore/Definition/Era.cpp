#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include <utility>
#include "GameCore/Definition/Era.inl"
#include "GameCore/Definition/EraReferences.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Era.cpp.h"



























namespace GameCore::Definition {





// Linux XP2 RVA 0x21f7a10
void Era::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}

// Linux XP2 RVA 0x21f7a70
void Era::SetEraCivicBackgroundTexture(const char * eraCivicBackgroundTexture) {
    if (eraCivicBackgroundTexture) m_EraCivicBackgroundTexture = eraCivicBackgroundTexture;
    else m_EraCivicBackgroundTexture.Clear();
}

// Linux XP2 RVA 0x21f7ad0
void Era::SetEraTechBackgroundTexture(const char * eraTechBackgroundTexture) {
    if (eraTechBackgroundTexture) m_EraTechBackgroundTexture = eraTechBackgroundTexture;
    else m_EraTechBackgroundTexture.Clear();
}

// Linux XP2 RVA 0x21f7b30
void Era::SetEraType(const char * eraType) {
    if (eraType) {
        m_EraType = eraType;
        m_EraTypeHash = GameCore::Utilities::MakeHash(eraType);
    } else {
        m_EraType.Empty();
        m_EraTypeHash = 0;
    }
}



// Linux XP2 RVA 0x21f7b90
void Era::SetWarmongerLevelDescription(const char * warmongerLevelDescription) {
    if (warmongerLevelDescription) m_WarmongerLevelDescription = warmongerLevelDescription;
    else m_WarmongerLevelDescription.Clear();
}







// Linux XP2 RVA 0x227b7f0
// Linux XP2 RVA 0x227b8c0
Era::~Era() = default;





































} // namespace GameCore::Definition
