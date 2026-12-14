#include "GameCore/Definition/BoostName.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ec570
void BoostName::SetBoostType(const char* boostType) {
    m_BoostType = boostType ? boostType : "";
    m_BoostTypeHash = boostType ? GameCore::Utilities::MakeHash(boostType) : 0;
}

// Linux XP2 RVA 0x22245e0
BoostName::BoostName() = default;

// Linux XP2 RVA 0x2278e40
// Linux XP2 RVA 0x2278e70
BoostName::~BoostName() = default;

// Linux XP2 RVA 0x231af60
void BoostName::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231af90
const char* BoostName::GetTypeName() const {
    return m_BoostType.c_str();
}

} // namespace GameCore::Definition
