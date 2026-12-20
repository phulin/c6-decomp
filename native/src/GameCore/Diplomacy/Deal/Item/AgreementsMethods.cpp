#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Types/Functions.hpp"

namespace GameCore::Diplomacy::Deal::Item {

// Linux XP2 RVA 0x2c6db20
uint Agreements::GetType() const { return ms_uiTypeHash; }

// Linux XP2 RVA 0x2c6b0a0
Agreements::Agreements() { m_uiSubType = static_cast<uint>(AgreementTypes::NO_DIPLOACTION); }

// Linux XP2 RVA 0x2c6bc90
bool Agreements::IsBidirectional() const {
    return GetAgreementType() != AgreementTypes::OPEN_BORDERS &&
           GetAgreementType() != AgreementTypes::THIRD_PARTY_WAR;
}

// Linux XP2 RVA 0x2c6d190
Types Agreements::GetValueCategory() const { return GetAgreementType() == AgreementTypes::RESEARCH_AGREEMENT ? Types::TECHNOLOGY : Types::NONE; }

// Linux XP2 RVA 0x206f6f0
AgreementTypes Agreements::GetAgreementType() const { return static_cast<AgreementTypes>(m_uiSubType); }

// Linux XP2 RVA 0x2c6bf10
void Agreements::SetAgreementType(AgreementTypes eAgreementType) { m_uiSubType = static_cast<uint>(eAgreementType); }

// Linux XP2 RVA 0x2c6d170
uint Agreements::TranslateValueType(uint uiForSubType, uint eValueType) {
    if (uiForSubType == static_cast<uint>(AgreementTypes::RESEARCH_AGREEMENT))
        return static_cast<uint>(GameCore::Types::GetIndex(static_cast<TechTypes>(eValueType)));
    return eValueType;
}

// Linux XP2 RVA 0x2c6bf20
Instance& Agreements::operator=(const Instance& rhs) {
    if (this != &rhs && GetType() == rhs.GetType()) {
        Instance::operator=(rhs);
    }
    return *this;
}

} // namespace GameCore::Diplomacy::Deal::Item
