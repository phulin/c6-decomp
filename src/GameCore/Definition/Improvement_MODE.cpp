#include "GameCore/Definition/Improvement_MODE.inl"
#include "String/BasicT.inl"
#include "GameCore/Definition/Improvement_MODE.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Improvement_MODE.cpp.h"











namespace GameCore::Definition {





// Linux XP2 RVA 0x231cae0
const char * Improvement_MODE::GetTypeName() const {
    return m_ImprovementType.c_str();
}



} // namespace GameCore::Definition
