#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Resource_Harvest.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Resource_Harvest.cpp.h"













namespace GameCore::Definition {



// Linux XP2 RVA 0x2215dc0
void Resource_Harvest::SetPrereqTech(const char * prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.Clear();
}













} // namespace GameCore::Definition
