#include "String/BasicT.inl"
#include "GameCore/Definition/AllowedMove.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/AllowedMove.cpp.h"



// Linux XP2 RVA 0x2113cf0
int32 GameCore::Definition::AllowedMove::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}













namespace GameCore::Definition {

// Linux XP2 RVA 0x21e9190
void AllowedMove::SetAllowedMoveType(const char * allowedMoveType) {
    if (allowedMoveType) {
        m_AllowedMoveType = allowedMoveType;
        m_AllowedMoveTypeHash = GameCore::Utilities::MakeHash(allowedMoveType);
    } else {
        m_AllowedMoveType.Empty();
        m_AllowedMoveTypeHash = 0;
    }
}







} // namespace GameCore::Definition
