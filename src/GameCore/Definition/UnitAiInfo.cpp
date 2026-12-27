#include "String/BasicT.inl"
#include "GameCore/Definition/UnitAiInfo.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/UnitAiType.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/UnitAiInfo.cpp.h"







namespace GameCore::Definition {



// Linux XP2 RVA 0x221c520
void UnitAiInfo::SetAiType(const char * aiType) {
    if (aiType) {
        m_AiType = aiType;
        m_AiTypeHash = GameCore::Utilities::MakeHash(aiType);
    } else {
        m_AiType.Empty();
        m_AiTypeHash = 0;
    }
}











} // namespace GameCore::Definition
