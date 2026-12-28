#include "FAutoVariableCopy.inl"
#include "FixedPointT.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "Serialization/FieldStreams.inl"
#include "Types/Vector.inl"
#include "au/Serialization/GameCore/Player/Treasury.cpp.h"

namespace Serialization {

static const int CurrentVersion_Player_Treasury = 10;

// Linux XP2 RVA 0x2b99260
OStream& operator<<(OStream& stream, const GameCore::Player::Treasury& value) {
    stream << CurrentVersion_Player_Treasury;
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

// Linux XP2 RVA 0x2b99350
IStream& operator>>(IStream& stream, GameCore::Player::Treasury& value) {
    int version;
    stream >> version;
    stream >> value.m_xGoldBalance;
    stream >> value.m_xGoldRateChange;
    ReadVersioned(stream, value.m_xCachedNetIncomeExcludingTrade.edit(), version, 9, 0);
    ReadVersioned(stream, value.m_iBankruptcyAmenities.edit(), version, 2, 0);
    stream >> value.m_iMaintDiscountPerUnit;
    ReadVersioned(stream, value.m_iUnitUpgradeDiscountPercent, version, 3, 0);
    ReadVersioned(stream, value.m_iMaintDiscountPerWMDModifier, version, 7, 0);
    ReadVersioned(stream, value.m_iLeviedUnitUpgradeDiscountPercent, version, 8, 0);
    ReadVersioned(stream, value.m_xCachedNetIncome, version, 5, 0);
    ReadVersioned(stream, value.m_xGoldInterestPercent, version, 10, 0);

    ReadIndexHashArrayVersioned(
        stream, value.m_axGoldDispersalChange.edit().data(),
        GameCore::Definitions::GetImprovementDefinitions(), version, 4, FixedPointT<8>(0));
    ReadVersioned(stream, value.m_aiGoldDiplomaticDeals, version, 6,
                  value.m_aiGoldDiplomaticDeals);
    return stream;
}

} // namespace Serialization
