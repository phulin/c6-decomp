#include "String/BasicT.inl"
#include "GameCore/Definition/SavingType.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/SavingType.cpp.h"



// Linux XP2 RVA 0x210d560
int32 GameCore::Definition::SavingType::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}







namespace GameCore::Definition {

// Linux XP2 RVA 0x2216ec0
void SavingType::SetSavingType(const char * savingType) {
    if (savingType) {
        m_SavingType = savingType;
        m_SavingTypeHash = GameCore::Utilities::MakeHash(savingType);
    } else {
        m_SavingType.Empty();
        m_SavingTypeHash = 0;
    }
}



// Linux XP2 RVA 0x231e1f0
const char * SavingType::GetTypeName() const {
    return m_SavingType.c_str();
}



} // namespace GameCore::Definition
