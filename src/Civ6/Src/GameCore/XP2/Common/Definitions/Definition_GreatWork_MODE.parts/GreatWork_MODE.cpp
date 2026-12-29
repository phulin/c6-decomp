#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_MODE.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/GreatWork_MODE.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231c830
const char * GreatWork_MODE::GetTypeName() const {
    return m_GreatWorkType.c_str();
}

} // namespace GameCore::Definition

namespace GameCore::Definition {

void GreatWork_MODE::SetRequiredGovernor(const char * requiredGovernor) {
    if (requiredGovernor) {
        m_RequiredGovernor = requiredGovernor;
        m_RequiredGovernorHash = GameCore::Utilities::MakeHash(requiredGovernor);
    } else {
        m_RequiredGovernor.Clear();
        m_RequiredGovernorHash = 0;
    }
}

} // namespace GameCore::Definition
