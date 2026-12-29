#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeDeal.h"

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x2722df0
inline Deal::ProposalAction MakeDeal::GetDealAction() const { return m_eAction; }

} // namespace GameCore::Diplomacy::Statement
