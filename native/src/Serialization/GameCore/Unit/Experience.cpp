#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

static const int CurrentVersion = 7;

// Linux XP2 RVA 0x2c17db0
OStream& operator<<(OStream& stream, const GameCore::Unit::Experience& value) {
    stream << CurrentVersion;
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

} // namespace Serialization
