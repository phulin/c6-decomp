#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "Serialization/Array.inl"
#include "Serialization/FieldStreams.inl"
#include "String/BasicT.inl"
#include "au/Serialization/GameCore/Unit/Experience.cpp.h"

namespace Serialization {

static const int CurrentVersion_Unit_Experience = 7;

// Linux XP2 RVA 0x2c17db0
OStream& operator<<(OStream& stream, const GameCore::Unit::Experience& value) {
    stream << CurrentVersion_Unit_Experience;
    stream << value.m_bCanPromote;
    stream << value.m_bExperienceLocked;
    stream << value.m_iExperience;
    stream << value.m_iLevel;
    stream << value.m_iStoredPromotions;
    stream << value.m_iPromoteNoFinishMoves;
    stream << value.m_xGeneralExperienceModifier;
    WriteIndexHashArray(stream, &value.m_abPromotionsEarned.front(),
                        GameCore::Definitions::GetUnitPromotionDefinitions());
    stream << value.m_sVeteranName;
    stream << value.m_bCanPromoteNotifyNeeded;
    stream << value.m_xAttackingExperienceModifierPercent;
    return stream;
}

// Linux XP2 RVA 0x2c17e70
IStream& operator>>(IStream& stream, GameCore::Unit::Experience& value) {
    int version;
    stream >> version;
    stream >> value.m_bCanPromote;
    ReadVersioned(stream, value.m_bExperienceLocked, version, 3, false);
    stream >> value.m_iExperience;
    stream >> value.m_iLevel;
    ReadVersioned(stream, value.m_iStoredPromotions, version, 6, 0);
    ReadVersioned(stream, value.m_iPromoteNoFinishMoves, version, 7, 0);
    stream >> value.m_xGeneralExperienceModifier;
    ReadIndexHashArray(stream, &value.m_abPromotionsEarned.front(),
                       GameCore::Definitions::GetUnitPromotionDefinitions());
    ReadVersioned(stream, value.m_sVeteranName, version, 2,
                  String::Base<String::UTF8>::EmptyString);
    ReadVersioned(stream, value.m_bCanPromoteNotifyNeeded, version, 4, false);
    ReadVersioned(stream, value.m_xAttackingExperienceModifierPercent, version, 5, 0);
    return stream;
}

} // namespace Serialization
