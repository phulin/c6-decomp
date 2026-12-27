#include "String/BasicT.inl"
#include "GameCore/Definition/Religion.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Religion.cpp.h"















namespace GameCore::Definition {







// Linux XP2 RVA 0x220a0d0
void Religion::SetReligionType(const char * religionType) {
    if (religionType) {
        m_ReligionType = religionType;
        m_ReligionTypeHash = GameCore::Utilities::MakeHash(religionType);
    } else {
        m_ReligionType.Empty();
        m_ReligionTypeHash = 0;
    }
}











} // namespace GameCore::Definition
