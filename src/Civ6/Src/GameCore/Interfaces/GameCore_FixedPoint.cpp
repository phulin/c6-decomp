#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"

// Linux XP2 RVA 0x2c9b120
AutoVariableString & operator<<(AutoVariableString & saveTo, const FixedPointT<8> & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom.AsInt());
    return saveTo;
}
