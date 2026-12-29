#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

// Linux XP2 RVA 0x2d342c0
AutoVariableString & operator<<(AutoVariableString & saveTo, const String::Basic & readFrom) {
    saveTo.append(readFrom.c_str());
    return saveTo;
}
