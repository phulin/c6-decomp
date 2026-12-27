#include "GameCore/Player/AdditionalPillaging.hpp"
#include "GameCore/Player/BannedDiploActionsSpecificCivilizations.hpp"
#include "GameCore/Player/ChopFeatureBehavior.hpp"
#include "GameCore/Player/CityResource.hpp"
#include "GameCore/Player/CityWarWeariness.hpp"
#include "GameCore/Player/DiploActionPrereqOverride.hpp"
#include "GameCore/Player/DiplomaticCombatModifier.hpp"
#include "GameCore/Player/DiplomaticMovementModifier.hpp"
#include "GameCore/Player/DiplomaticYieldModifier.hpp"
#include "GameCore/Player/GovernmentSlot.hpp"
#include "GameCore/Player/IncursionData.hpp"
#include "GameCore/Player/MessageData.hpp"
#include "GameCore/Player/OldPromiseData_Do_Not_Use.hpp"
#include "GameCore/Player/TouristCount.hpp"
#include "GameCore/Player/TreeManagement.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/Player.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2a6dd30
OStream& operator<<(OStream& stream, const GameCore::Player::GovernmentSlot& value) {
    stream << value.m_ePolicyType;
    stream << value.m_eSlotType;
    return stream;
}

// Linux XP2 RVA 0x2a6dd60
IStream& operator>>(IStream& stream, GameCore::Player::GovernmentSlot& value) {
    stream >> value.m_ePolicyType;
    stream >> value.m_eSlotType;
    return stream;
}

// Linux XP2 RVA 0x2a6def0
OStream& operator<<(OStream& stream, const GameCore::Player::TouristCount& value) {
    stream << value.m_ePlayerTouristsFrom;
    stream << value.m_iTouristCount;
    return stream;
}

// Linux XP2 RVA 0x2a6df20
IStream& operator>>(IStream& stream, GameCore::Player::TouristCount& value) {
    stream >> value.m_ePlayerTouristsFrom;
    stream >> value.m_iTouristCount;
    return stream;
}

// Linux XP2 RVA 0x2a9bd40
OStream& operator<<(OStream& stream, const GameCore::Player::CityWarWeariness& value) {
    stream << value.m_cityID;
    stream << value.m_iAmenitiesLost;
    return stream;
}

// Linux XP2 RVA 0x2a9bd70
IStream& operator>>(IStream& stream, GameCore::Player::CityWarWeariness& value) {
    stream >> value.m_cityID;
    stream >> value.m_iAmenitiesLost;
    return stream;
}

// Linux XP2 RVA 0x2a9bda0
OStream& operator<<(OStream& stream, const GameCore::Player::OldPromiseData_Do_Not_Use& value) {
    stream << value.m_TurnMade;
    stream << value.m_bPromiseSkipped;
    stream << value.m_bPromiseBroken;
    return stream;
}

// Linux XP2 RVA 0x2a9bde0
IStream& operator>>(IStream& stream, GameCore::Player::OldPromiseData_Do_Not_Use& value) {
    stream >> value.m_TurnMade;
    stream >> value.m_bPromiseSkipped;
    stream >> value.m_bPromiseBroken;
    return stream;
}

// Linux XP2 RVA 0x2a9bf40
OStream& operator<<(OStream& stream, const GameCore::Player::IncursionData& value) {
    stream << value.m_TurnMade;
    return stream;
}

// Linux XP2 RVA 0x2a9bf50
IStream& operator>>(IStream& stream, GameCore::Player::IncursionData& value) {
    stream >> value.m_TurnMade;
    return stream;
}

// Linux XP2 RVA 0x2a9c0e0
OStream& operator<<(OStream& stream, const GameCore::Player::MessageData& value) {
    const int version = 1;
    stream << version;
    stream << value.m_isKudo;
    stream << value.m_isHiddenAgenda;
    stream << value.m_recipient;
    stream << value.m_messageHash;
    return stream;
}

// Linux XP2 RVA 0x2a9c140
IStream& operator>>(IStream& stream, GameCore::Player::MessageData& value) {
    int version;
    stream >> version;
    stream >> value.m_isKudo;
    stream >> value.m_isHiddenAgenda;
    stream >> value.m_recipient;
    stream >> value.m_messageHash;
    return stream;
}

// Linux XP2 RVA 0x2a9c1a0
OStream& operator<<(OStream& stream, const GameCore::Player::DiplomaticYieldModifier& value) {
    const int version = 2;
    stream << version;
    stream << value.m_eSource;
    stream << value.m_iTurnsActive;
    stream << value.m_eYieldType;
    stream << value.m_iYieldModifier;
    stream << value.m_bStackWithOtherDiploYieldModifiers;
    return stream;
}

// Linux XP2 RVA 0x2a9c290
OStream& operator<<(OStream& stream, const GameCore::Player::DiplomaticMovementModifier& value) {
    const int version = 1;
    stream << version;
    stream << value.m_eSource;
    stream << value.m_iTurnsActive;
    stream << value.m_iExtraMoves;
    return stream;
}

// Linux XP2 RVA 0x2a9c2e0
IStream& operator>>(IStream& stream, GameCore::Player::DiplomaticMovementModifier& value) {
    int version;
    stream >> version;
    stream >> value.m_eSource;
    stream >> value.m_iTurnsActive;
    stream >> value.m_iExtraMoves;
    return stream;
}

// Linux XP2 RVA 0x2a9c330
OStream& operator<<(OStream& stream, const GameCore::Player::DiplomaticCombatModifier& value) {
    const int version = 1;
    stream << version;
    stream << value.m_eSource;
    stream << value.m_iTurnsActive;
    stream << value.m_iCombatBonus;
    stream << value.m_bReligiousOnly;
    return stream;
}

// Linux XP2 RVA 0x2a9c390
IStream& operator>>(IStream& stream, GameCore::Player::DiplomaticCombatModifier& value) {
    int version;
    stream >> version;
    stream >> value.m_eSource;
    stream >> value.m_iTurnsActive;
    stream >> value.m_iCombatBonus;
    stream >> value.m_bReligiousOnly;
    return stream;
}

// Linux XP2 RVA 0x2a9c3f0
OStream& operator<<(OStream& stream, const GameCore::Player::DiploActionPrereqOverride& value) {
    const int version = 1;
    stream << version;
    stream << value.m_eDiploAction;
    stream << value.m_eCivicType;
    stream << value.m_eTechType;
    return stream;
}

// Linux XP2 RVA 0x2a9c440
IStream& operator>>(IStream& stream, GameCore::Player::DiploActionPrereqOverride& value) {
    int version;
    stream >> version;
    stream >> value.m_eDiploAction;
    stream >> value.m_eCivicType;
    stream >> value.m_eTechType;
    return stream;
}

// Linux XP2 RVA 0x2a9c490
OStream& operator<<(OStream& stream, const GameCore::Player::BannedDiploActionsSpecificCivilizations& value) {
    const int version = 1;
    stream << version;
    stream << value.m_eDiploAction;
    stream << value.m_eCivilization;
    return stream;
}

// Linux XP2 RVA 0x2a9c4e0
IStream& operator>>(IStream& stream, GameCore::Player::BannedDiploActionsSpecificCivilizations& value) {
    int version;
    stream >> version;
    stream >> value.m_eDiploAction;
    stream >> value.m_eCivilization;
    return stream;
}

// Linux XP2 RVA 0x2b4ed10
IStream& operator>>(IStream& stream, GameCore::Player::ChopFeatureBehavior& value) {
    stream >> value.m_eFeatureType;
    stream >> value.m_bBan;
    stream >> value.m_eYield;
    stream >> value.m_iAmount;
    return stream;
}

// Linux XP2 RVA 0x2b4ed60
OStream& operator<<(OStream& stream, const GameCore::Player::AdditionalPillaging& value) {
    stream << value.m_ePlunderType;
    stream << value.m_eImprovementType;
    stream << value.m_eDistrictType;
    stream << value.m_iAmount;
    return stream;
}

// Linux XP2 RVA 0x2b4edb0
IStream& operator>>(IStream& stream, GameCore::Player::AdditionalPillaging& value) {
    stream >> value.m_ePlunderType;
    stream >> value.m_eImprovementType;
    stream >> value.m_eDistrictType;
    stream >> value.m_iAmount;
    return stream;
}

// Linux XP2 RVA 0x2b6bca0
OStream& operator<<(OStream& stream, const GameCore::Player::CityResource& value) {
    stream << value.m_cityID;
    stream << value.m_eResource;
    return stream;
}

// Linux XP2 RVA 0x2b6bcd0
IStream& operator>>(IStream& stream, GameCore::Player::CityResource& value) {
    stream >> value.m_cityID;
    stream >> value.m_eResource;
    return stream;
}

// Linux XP2 RVA 0x2ba09c0
IStream& operator>>(IStream& stream, GameCore::Player::TreeManagement& value) {
    int version;
    stream >> version;
    stream >> value.m_currentDepth;
    return stream;
}

} // namespace Serialization
