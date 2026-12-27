#pragma once
#include "GameCore/Diplomacy/Deal/Item/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Item/Instance.inl"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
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
