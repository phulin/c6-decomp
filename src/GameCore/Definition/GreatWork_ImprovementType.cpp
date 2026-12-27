#include "GameCore/Definition/GreatWork_ImprovementType.inl"
#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/GreatWork_ImprovementType.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/GreatWork_ImprovementType.cpp.h"







namespace GameCore::Definition {









// Linux XP2 RVA 0x231c7d0
const char * GreatWork_ImprovementType::GetTypeName() const {
    return m_GreatWorkType.c_str();
}



} // namespace GameCore::Definition
