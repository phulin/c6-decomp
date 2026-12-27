#include "String/BasicT.inl"
#include "GameCore/Definition/Unit_RockbandResult_XP2.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Unit_RockbandResult_XP2.cpp.h"































namespace GameCore::Definition {





// Linux XP2 RVA 0x221e770
void Unit_RockbandResult_XP2::SetResultType(const char * resultType) {
    if (resultType) {
        m_ResultType = resultType;
        m_ResultTypeHash = GameCore::Utilities::MakeHash(resultType);
    } else {
        m_ResultType.Empty();
        m_ResultTypeHash = 0;
    }
}









} // namespace GameCore::Definition
