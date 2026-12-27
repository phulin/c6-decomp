#include "String/BasicT.inl"
#include "GameCore/Definition/TargetType.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/TargetType.cpp.h"









namespace GameCore::Definition {



// Linux XP2 RVA 0x22193e0
void TargetType::SetTargetType(const char * targetType) {
    if (targetType) {
        m_TargetType = targetType;
        m_TargetTypeHash = GameCore::Utilities::MakeHash(targetType);
    } else {
        m_TargetType.Empty();
        m_TargetTypeHash = 0;
    }
}







} // namespace GameCore::Definition
