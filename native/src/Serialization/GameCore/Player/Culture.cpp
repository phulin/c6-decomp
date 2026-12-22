#include "GameCore/Player/BuildingFavor.hpp"
#include "GameCore/Player/CultureBombTrigger.hpp"
#include "GameCore/Player/FeatureUnlock.hpp"
#include "GameCore/Player/GovernmentSlotReplacement.hpp"
#include "GameCore/Player/GovernmentTypeSlotModifier.hpp"
#include "GameCore/Player/GreatWorkObjectTourismModifier.hpp"
#include "GameCore/Player/PolicyFavor.hpp"
#include "GameCore/Player/TourismIntoFavor.hpp"
#include "Serialization/Array.inl"

namespace Serialization {

static const int CurrentVersion = 45;

// Linux XP2 RVA 0x2a6dd90
OStream& operator<<(OStream& stream, const GameCore::Player::GovernmentSlotReplacement& value) {
    stream << CurrentVersion;
    stream << value.m_eReplacedSlotType;
    stream << value.m_eAddedSlotType;
    stream << value.m_bReplacesAll;
    return stream;
}

// Linux XP2 RVA 0x2a6de50
OStream& operator<<(OStream& stream, const GameCore::Player::GovernmentTypeSlotModifier& value) {
    stream << CurrentVersion;
    stream << value.m_eGovernmentType;
    stream << value.m_eSlotType;
    stream << value.m_iDelta;
    return stream;
}

// Linux XP2 RVA 0x2a6dea0
IStream& operator>>(IStream& stream, GameCore::Player::GovernmentTypeSlotModifier& value) {
    int version;
    stream >> version;
    stream >> value.m_eGovernmentType;
    stream >> value.m_eSlotType;
    stream >> value.m_iDelta;
    return stream;
}

// Linux XP2 RVA 0x2a6dfd0
OStream& operator<<(OStream& stream, const GameCore::Player::CultureBombTrigger& value) {
    stream << CurrentVersion;
    stream << value.m_eBuilding;
    stream << value.m_eDistrict;
    stream << value.m_eImprovement;
    stream << value.m_bCapturesOwnedTerritory;
    return stream;
}

// Linux XP2 RVA 0x2a6e090
OStream& operator<<(OStream& stream, const GameCore::Player::FeatureUnlock& value) {
    stream << CurrentVersion;
    stream << value.m_eFeature;
    stream << value.m_eCivic;
    return stream;
}

// Linux XP2 RVA 0x2a6e0d0
IStream& operator>>(IStream& stream, GameCore::Player::FeatureUnlock& value) {
    int version;
    stream >> version;
    stream >> value.m_eFeature;
    stream >> value.m_eCivic;
    return stream;
}

// Linux XP2 RVA 0x2a6e110
OStream& operator<<(OStream& stream, const GameCore::Player::TourismIntoFavor& value) {
    stream << CurrentVersion;
    stream << value.m_iTourism;
    stream << value.m_iFavor;
    return stream;
}

// Linux XP2 RVA 0x2a6e150
IStream& operator>>(IStream& stream, GameCore::Player::TourismIntoFavor& value) {
    int version;
    stream >> version;
    stream >> value.m_iTourism;
    stream >> value.m_iFavor;
    return stream;
}

// Linux XP2 RVA 0x2a6e190
OStream& operator<<(OStream& stream, const GameCore::Player::GreatWorkObjectTourismModifier& value) {
    stream << CurrentVersion;
    stream << value.m_eGreatWorkObjectType;
    stream << value.m_iTourismMod;
    stream << value.m_bNoTourism;
    return stream;
}

// Linux XP2 RVA 0x2a6e1e0
IStream& operator>>(IStream& stream, GameCore::Player::GreatWorkObjectTourismModifier& value) {
    int version;
    stream >> version;
    stream >> value.m_eGreatWorkObjectType;
    stream >> value.m_iTourismMod;
    stream >> value.m_bNoTourism;
    return stream;
}

// Linux XP2 RVA 0x2a6e230
OStream& operator<<(OStream& stream, const GameCore::Player::PolicyFavor& value) {
    stream << CurrentVersion;
    stream << value.m_ePolicy;
    stream << value.m_iFavorPerTurn;
    return stream;
}

// Linux XP2 RVA 0x2a6e270
IStream& operator>>(IStream& stream, GameCore::Player::PolicyFavor& value) {
    int version;
    stream >> version;
    stream >> value.m_ePolicy;
    stream >> value.m_iFavorPerTurn;
    return stream;
}

// Linux XP2 RVA 0x2a6e2b0
OStream& operator<<(OStream& stream, const GameCore::Player::BuildingFavor& value) {
    stream << CurrentVersion;
    stream << value.m_eBuilding;
    stream << value.m_iFavorPerTurn;
    return stream;
}

// Linux XP2 RVA 0x2a6e2f0
IStream& operator>>(IStream& stream, GameCore::Player::BuildingFavor& value) {
    int version;
    stream >> version;
    stream >> value.m_eBuilding;
    stream >> value.m_iFavorPerTurn;
    return stream;
}

// Linux XP2 RVA 0x2a6e030
IStream& operator>>(IStream& stream, GameCore::Player::CultureBombTrigger& value) {
    int version;
    stream >> version;
    stream >> value.m_eBuilding;
    stream >> value.m_eDistrict;
    stream >> value.m_eImprovement;
    value.m_bCapturesOwnedTerritory = true;
    if (version >= 44) stream >> value.m_bCapturesOwnedTerritory;
    return stream;
}

} // namespace Serialization
