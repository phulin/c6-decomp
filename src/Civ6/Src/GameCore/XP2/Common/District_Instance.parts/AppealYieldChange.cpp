#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "au/GameCore/District/AppealYieldChange.cpp.h"

namespace GameCore::District {

} // namespace GameCore::District

// Linux XP2 RVA 0x2920b50
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::District::AppealYieldChange & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
