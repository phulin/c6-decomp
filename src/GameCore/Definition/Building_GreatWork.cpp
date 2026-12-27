#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include <utility>
#include "GameCore/Definition/Building_GreatWork.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Building_GreatWork.cpp.h"

























namespace GameCore::Definition {



// Linux XP2 RVA 0x21ede50
void Building_GreatWork::SetGreatWorkSlotType(const char * greatWorkSlotType) {
    if (greatWorkSlotType) {
        m_GreatWorkSlotType = greatWorkSlotType;
        m_GreatWorkSlotTypeHash = GameCore::Utilities::MakeHash(greatWorkSlotType);
    } else {
        m_GreatWorkSlotType.Empty();
        m_GreatWorkSlotTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21ede90
void Building_GreatWork::SetThemingBonusDescription(const char * themingBonusDescription) {
    if (themingBonusDescription) m_ThemingBonusDescription = themingBonusDescription;
    else m_ThemingBonusDescription.Clear();
}









} // namespace GameCore::Definition
