#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Unit_RebellionTag.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/Unit_RebellionTag.cpp.h"













namespace GameCore::Definition {

// Linux XP2 RVA 0x221e590
void Unit_RebellionTag::SetForbiddenTag(const char * forbiddenTag) {
    if (forbiddenTag) m_ForbiddenTag = forbiddenTag;
    else m_ForbiddenTag.Clear();
}











} // namespace GameCore::Definition
