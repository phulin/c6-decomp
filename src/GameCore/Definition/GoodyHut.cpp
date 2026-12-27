#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include <utility>
#include "GameCore/Definition/GoodyHut.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/GoodyHut.cpp.h"

















namespace GameCore::Definition {

// Linux XP2 RVA 0x21fa0e0
void GoodyHut::SetGoodyHutType(const char * goodyHutType) {
    if (goodyHutType) {
        m_GoodyHutType = goodyHutType;
        m_GoodyHutTypeHash = GameCore::Utilities::MakeHash(goodyHutType);
    } else {
        m_GoodyHutType.Empty();
        m_GoodyHutTypeHash = 0;
    }
}













} // namespace GameCore::Definition
