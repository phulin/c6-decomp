#pragma once

#include "GameCore/Diplomacy/Statement/MakeDeal.hpp"

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x2722df0
inline Deal::ProposalAction MakeDeal::GetDealAction() const { return m_eAction; }

} // namespace GameCore::Diplomacy::Statement
