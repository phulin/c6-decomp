#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include <utility>
#include "GameCore/Definition/CommemorationType.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/CommemorationType.cpp.h"









namespace GameCore::Definition {



// Linux XP2 RVA 0x21f0590
void CommemorationType::SetCategoryDescription(const char * categoryDescription) {
    if (categoryDescription) m_CategoryDescription = categoryDescription;
    else m_CategoryDescription.Clear();
}



// Linux XP2 RVA 0x21f0630
void CommemorationType::SetDarkAgeBonusDescription(const char * darkAgeBonusDescription) {
    if (darkAgeBonusDescription) m_DarkAgeBonusDescription = darkAgeBonusDescription;
    else m_DarkAgeBonusDescription.Clear();
}

// Linux XP2 RVA 0x21f0690
void CommemorationType::SetGoldenAgeBonusDescription(const char * goldenAgeBonusDescription) {
    if (goldenAgeBonusDescription) m_GoldenAgeBonusDescription = goldenAgeBonusDescription;
    else m_GoldenAgeBonusDescription.Clear();
}

// Linux XP2 RVA 0x21f06f0
void CommemorationType::SetMaximumGameEra(const char * maximumGameEra) {
    if (maximumGameEra) m_MaximumGameEra = maximumGameEra;
    else m_MaximumGameEra.Clear();
}

// Linux XP2 RVA 0x21f0750
void CommemorationType::SetMinimumGameEra(const char * minimumGameEra) {
    if (minimumGameEra) m_MinimumGameEra = minimumGameEra;
    else m_MinimumGameEra.Clear();
}

// Linux XP2 RVA 0x21f07b0
void CommemorationType::SetNormalAgeBonusDescription(const char * normalAgeBonusDescription) {
    if (normalAgeBonusDescription) m_NormalAgeBonusDescription = normalAgeBonusDescription;
    else m_NormalAgeBonusDescription.Clear();
}















} // namespace GameCore::Definition
