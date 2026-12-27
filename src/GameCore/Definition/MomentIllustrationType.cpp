#include "String/BasicT.inl"
#include "GameCore/Definition/MomentIllustrationType.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/MomentIllustrationType.cpp.h"







namespace GameCore::Definition {





// Linux XP2 RVA 0x231d060
const char * MomentIllustrationType::GetTypeName() const {
    return m_MomentIllustrationType.c_str();
}



} // namespace GameCore::Definition
