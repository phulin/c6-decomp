#include "GameCore/Diplomacy/Deal/Item/Agreements.inl"
#include "GameCore/Types/Functions.hpp"
#include "au/GameCore/Diplomacy/Deal/Item/AgreementsMethods.cpp.h"

namespace GameCore::Diplomacy::Deal::Item {

// Linux XP2 RVA 0x3c0051c
uint Agreements::ms_uiTypeHash = 0x8bbf84cc;

// Linux XP2 RVA 0x2c6db20
uint Agreements::GetType() const { return ms_uiTypeHash; }



// Linux XP2 RVA 0x2c6bc90
bool Agreements::IsBidirectional() const {
    if (GetAgreementType() == AgreementTypes::OPEN_BORDERS ||
        GetAgreementType() == AgreementTypes::THIRD_PARTY_WAR) return false;
    return true;
}

// Linux XP2 RVA 0x2c6d190
Types Agreements::GetValueCategory() const { return GetAgreementType() == AgreementTypes::RESEARCH_AGREEMENT ? Types::TECHNOLOGY : Types::NONE; }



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
