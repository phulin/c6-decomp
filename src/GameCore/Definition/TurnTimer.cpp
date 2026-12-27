#include "String/BasicT.inl"
#include "GameCore/Definition/TurnTimer.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/TurnTimer.cpp.h"







namespace GameCore::Definition {





// Linux XP2 RVA 0x221ace0
void TurnTimer::SetTurnTimerType(const char * turnTimerType) {
    if (turnTimerType) {
        m_TurnTimerType = turnTimerType;
        m_TurnTimerTypeHash = GameCore::Utilities::MakeHash(turnTimerType);
    } else {
        m_TurnTimerType.Empty();
        m_TurnTimerTypeHash = 0;
    }
}









} // namespace GameCore::Definition
