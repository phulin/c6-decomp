#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/MomentDataType.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/MomentDataType.cpp.h"







namespace GameCore::Definition {

// Linux XP2 RVA 0x2203030
void MomentDataType::SetMomentDataType(const char * momentDataType) {
    if (momentDataType) {
        m_MomentDataType = momentDataType;
        m_MomentDataTypeHash = GameCore::Utilities::MakeHash(momentDataType);
    } else {
        m_MomentDataType.Empty();
        m_MomentDataTypeHash = 0;
    }
}



// Linux XP2 RVA 0x231cfd0
const char * MomentDataType::GetTypeName() const {
    return m_MomentDataType.c_str();
}





} // namespace GameCore::Definition
