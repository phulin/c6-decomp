#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/StartEra_XP2.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/StartEra_XP2.cpp.h"









namespace GameCore::Definition {

// Linux XP2 RVA 0x22183e0
void StartEra_XP2::SetEraType(const char * eraType) {
    if (eraType) {
        m_EraType = eraType;
        m_EraTypeHash = GameCore::Utilities::MakeHash(eraType);
    } else {
        m_EraType.Clear();
        m_EraTypeHash = 0;
    }
}



// Linux XP2 RVA 0x231e5d0
const char * StartEra_XP2::GetTypeName() const {
    return m_EraType ? m_EraType.Get().c_str() : nullptr;
}



} // namespace GameCore::Definition
