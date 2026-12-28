#include "AutoVariableString.hpp"
#include "GameCore/District/AppealYieldChange.hpp"
#include "au/GameCore/District/AppealYieldChange.cpp.h"

namespace GameCore::District {



} // namespace GameCore::District

// Linux XP2 RVA 0x2920b50
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::District::AppealYieldChange & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
