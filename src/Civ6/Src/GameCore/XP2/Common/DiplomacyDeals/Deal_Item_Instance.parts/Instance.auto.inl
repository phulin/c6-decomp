#pragma once
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
namespace GameCore::Diplomacy::Deal::Item {
inline void Instance::SetID(uint uiID) { m_id = uiID; }
}
namespace GameCore::Diplomacy::Deal::Item {
inline uint Instance::GetParentID() const { return m_uiParentID; }
}
namespace GameCore::Diplomacy::Deal::Item {
inline const Deal::Instance* Instance::GetDeal() const { return m_pkParentDeal; }
}
namespace GameCore::Diplomacy::Deal::Item {
inline void Instance::SetDeal(Deal::Instance* pkParentDeal) { m_pkParentDeal = pkParentDeal; }
}
namespace GameCore::Diplomacy::Deal::Item {
inline int Instance::GetEnactedTurn() const { return m_iEnactTurn; }
}
namespace GameCore::Diplomacy::Deal::Item {
inline bool Instance::IsChild() const { return m_uiParentID != 0; }
}
namespace GameCore::Diplomacy::Deal::Item {
inline bool Instance::IsEnacted() const { return m_iEnactTurn >= 0; }
}
namespace GameCore::Diplomacy::Deal::Item {
inline int Instance::GetEndTurn() const { return m_iEnactTurn + m_iDuration; }
}
namespace GameCore::Diplomacy::Deal::Item {
inline void Instance::SetSubType(uint uiSubType) { m_uiSubType = uiSubType; }
}
namespace GameCore::Diplomacy::Deal::Item {
inline void Instance::SetAmount(int iAmount) {}
}
namespace GameCore::Diplomacy::Deal::Item {
inline void Instance::PostEnact(uint dealId) {}
}
namespace GameCore::Diplomacy::Deal::Item {
inline bool Instance::IsLocked() const { return m_bIsLocked; }
}
namespace GameCore::Diplomacy::Deal::Item {
inline void Instance::SetLocked(bool bState) { m_bIsLocked = bState; }
}
namespace GameCore::Diplomacy::Deal::Item {
inline void Instance::OnRemoveFromDeal(Deal::Instance* pkParentDeal) {}
}
namespace GameCore::Diplomacy::Deal::Item {
inline bool Instance::IsUnacceptable() const { return m_bIsUnacceptable; }
}
namespace GameCore::Diplomacy::Deal::Item {
inline void Instance::SetUnacceptable(bool bState) { m_bIsUnacceptable = bState; }
}
namespace GameCore::Diplomacy::Deal::Item {
inline void Instance::SetParent(const Instance* pkParent) { m_uiParentID = pkParent ? pkParent->GetID() : 0; }
}
namespace GameCore::Diplomacy::Deal::Item {
inline const Instance* Instance::GetParent() const { return m_uiParentID && m_pkParentDeal ? m_pkParentDeal->GetItemByID(m_uiParentID) : nullptr; }
}
namespace GameCore::Diplomacy::Deal::Item {
inline Instance* Instance::EditParent() { return m_uiParentID && m_pkParentDeal ? m_pkParentDeal->EditItemByID(m_uiParentID) : nullptr; }
}
