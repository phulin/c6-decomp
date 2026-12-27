#include "String/BasicT.inl"
#include "GameCore/Definition/Difficulty.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Difficulty.cpp.h"











namespace GameCore::Definition {

// Linux XP2 RVA 0x21f2280
void Difficulty::SetDifficultyType(const char * difficultyType) {
    if (difficultyType) {
        m_DifficultyType = difficultyType;
        m_DifficultyTypeHash = GameCore::Utilities::MakeHash(difficultyType);
    } else {
        m_DifficultyType.Empty();
        m_DifficultyTypeHash = 0;
    }
}













} // namespace GameCore::Definition
