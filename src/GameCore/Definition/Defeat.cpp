#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Defeat.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Defeat.cpp.h"













namespace GameCore::Definition {



// Linux XP2 RVA 0x21f1cf0
void Defeat::SetDefeatType(const char * defeatType) {
    uint32 defeatTypeHash = 0;
    if (defeatType) {
        m_DefeatType = defeatType;
        defeatTypeHash = GameCore::Utilities::MakeHash(defeatType);
    } else {
        m_DefeatType.Empty();
    }
    m_DefeatTypeHash = defeatTypeHash;
}

















} // namespace GameCore::Definition
