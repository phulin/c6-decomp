#include "String/BasicT.inl"
#include "GameCore/Definition/Type.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Type.cpp.h"









namespace GameCore::Definition {



// Linux XP2 RVA 0x221ae20
void Type::SetType(const char * type) {
    if (type) {
        m_Type = type;
        m_TypeHash = GameCore::Utilities::MakeHash(type);
    } else {
        m_Type.Empty();
        m_TypeHash = 0;
    }
}



// Linux XP2 RVA 0x231ec70
const char * Type::GetTypeName() const {
    return m_Type.c_str();
}



} // namespace GameCore::Definition
