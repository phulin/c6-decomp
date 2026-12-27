#include "String/BasicT.inl"
#include "GameCore/Definition/Improvement_YieldsOutsideTerritory.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Improvement_YieldsOutsideTerritory.cpp.h"









namespace GameCore::Definition {





// Linux XP2 RVA 0x231cc50
const char * Improvement_YieldsOutsideTerritory::GetTypeName() const {
    return m_ImprovementType.c_str();
}



} // namespace GameCore::Definition
