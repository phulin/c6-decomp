#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/UnitAiType.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/UnitAiType.cpp.h"









namespace GameCore::Definition {





// Linux XP2 RVA 0x231ef50
const char * UnitAiType::GetTypeName() const {
    return m_AiType.c_str();
}









} // namespace GameCore::Definition
