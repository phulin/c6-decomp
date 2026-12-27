#include "String/BasicT.inl"
#include "GameCore/Definition/Map_XP2.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Map_XP2.cpp.h"































namespace GameCore::Definition {





// Linux XP2 RVA 0x231ce70
const char * Map_XP2::GetTypeName() const {
    return m_MapSizeType.c_str();
}



} // namespace GameCore::Definition
