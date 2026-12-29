#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"

// Linux XP2 RVA 0x2d342c0
AutoVariableString & operator<<(AutoVariableString & saveTo, const String::Basic & readFrom) {
    saveTo.append(readFrom.c_str());
    return saveTo;
}
