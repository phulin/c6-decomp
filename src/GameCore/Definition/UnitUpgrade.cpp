#include "String/BasicT.inl"
#include "GameCore/Definition/UnitUpgrade.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/UnitUpgrade.cpp.h"







namespace GameCore::Definition {



// Linux XP2 RVA 0x221e250
void UnitUpgrade::SetUnit(const char * unit) {
    if (unit) {
        m_Unit = unit;
        m_UnitHash = GameCore::Utilities::MakeHash(unit);
    } else {
        m_Unit.Empty();
        m_UnitHash = 0;
    }
}













} // namespace GameCore::Definition
