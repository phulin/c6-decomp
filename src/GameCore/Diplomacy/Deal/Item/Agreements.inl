#pragma once

#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"

namespace GameCore::Diplomacy::Deal::Item {

// Linux XP2 RVA 0x206f6f0
inline AgreementTypes Agreements::GetAgreementType() const { return static_cast<AgreementTypes>(m_uiSubType); }

} // namespace GameCore::Diplomacy::Deal::Item
