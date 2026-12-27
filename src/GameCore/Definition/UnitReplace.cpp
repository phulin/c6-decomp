#include "String/BasicT.inl"
#include "GameCore/Definition/UnitReplace.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/UnitReplace.cpp.h"









namespace GameCore::Definition {

// Linux XP2 RVA 0x221de70
void UnitReplace::SetCivUniqueUnitType(const char * civUniqueUnitType) {
    if (civUniqueUnitType) {
        m_CivUniqueUnitType = civUniqueUnitType;
        m_CivUniqueUnitTypeHash = GameCore::Utilities::MakeHash(civUniqueUnitType);
    } else {
        m_CivUniqueUnitType.Empty();
        m_CivUniqueUnitTypeHash = 0;
    }
}





// Linux XP2 RVA 0x231f1d0
const char * UnitReplace::GetTypeName() const {
    return m_CivUniqueUnitType.c_str();
}











} // namespace GameCore::Definition
