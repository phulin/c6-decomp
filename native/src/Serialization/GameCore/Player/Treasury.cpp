#include "FAutoVariableAccess.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

static const int CurrentVersion = 10;

// Linux XP2 RVA 0x2b99260
OStream& operator<<(OStream& stream, const GameCore::Player::Treasury& value) {
    stream << CurrentVersion;
    stream << value.m_xGoldBalance;
    stream << value.m_xGoldRateChange;
    stream << value.m_xCachedNetIncomeExcludingTrade;
    stream << value.m_iBankruptcyAmenities;
    stream << value.m_iMaintDiscountPerUnit;
    stream << value.m_iUnitUpgradeDiscountPercent;
    stream << value.m_iMaintDiscountPerWMDModifier;
    stream << value.m_iLeviedUnitUpgradeDiscountPercent;
    stream << value.m_xCachedNetIncome;
    stream << value.m_xGoldInterestPercent;
    WriteIndexHashArray(stream, value.m_axGoldDispersalChange.get().data(),
                        GameCore::Definitions::GetImprovementDefinitions());
    stream << value.m_aiGoldDiplomaticDeals;
    return stream;
}

} // namespace Serialization
