#pragma once

#include "GameCore/Definition/CivicPrereq.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2520100
inline const GameCore::Definition::Civic * CivicPrereq::GetPrereqCivicReference() const { return m_PrereqCivicReference; }

} // namespace GameCore::Definition
