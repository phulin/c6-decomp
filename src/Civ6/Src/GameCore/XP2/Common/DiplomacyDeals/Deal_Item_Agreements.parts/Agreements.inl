#pragma once

#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.h"

namespace GameCore::Diplomacy::Deal::Item {

// Linux XP2 RVA 0x206f6f0
inline AgreementTypes Agreements::GetAgreementType() const { return static_cast<AgreementTypes>(m_uiSubType); }

} // namespace GameCore::Diplomacy::Deal::Item
