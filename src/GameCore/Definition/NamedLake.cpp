#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include <utility>
#include "GameCore/Definition/NamedLake.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/NamedLake.cpp.h"









namespace GameCore::Definition {



// Linux XP2 RVA 0x22039b0
void NamedLake::SetNamedLakeType(const char * namedLakeType) {
    if (namedLakeType) {
        m_NamedLakeType = namedLakeType;
        m_NamedLakeTypeHash = GameCore::Utilities::MakeHash(namedLakeType);
    } else {
        m_NamedLakeType.Empty();
        m_NamedLakeTypeHash = 0;
    }
}



// Linux XP2 RVA 0x231d170
const char * NamedLake::GetTypeName() const {
    return m_NamedLakeType.c_str();
}







} // namespace GameCore::Definition
