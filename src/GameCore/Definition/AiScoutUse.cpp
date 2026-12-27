#include "String/BasicT.inl"
#include "GameCore/Definition/AiScoutUse.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/AiScoutUse.cpp.h"



// Linux XP2 RVA 0x210f9c0
int32 GameCore::Definition::AiScoutUse::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}







namespace GameCore::Definition {

// Linux XP2 RVA 0x21e8cf0
void AiScoutUse::SetScoutUseType(const char * scoutUseType) {
    if (scoutUseType) {
        m_ScoutUseType = scoutUseType;
        m_ScoutUseTypeHash = GameCore::Utilities::MakeHash(scoutUseType);
    } else {
        m_ScoutUseType.Empty();
        m_ScoutUseTypeHash = 0;
    }
}







} // namespace GameCore::Definition
