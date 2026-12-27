#pragma once
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.inl"
namespace GameCore::Diplomacy::Deal::Item {
inline Agreements::~Agreements() { Revoke(); }
}
namespace GameCore::Diplomacy::Deal::Item {
inline Agreements::Agreements() { m_uiSubType = static_cast<uint>(AgreementTypes::NO_DIPLOACTION); }
}
namespace GameCore::Diplomacy::Deal::Item {
inline void Agreements::SetAgreementType(AgreementTypes eAgreementType) { m_uiSubType = static_cast<uint>(eAgreementType); }
}
