#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/GameCore_IndexTypes_Serializer.parts/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/District/Instance.cpp.h"

namespace Serialization {

static const int CurrentVersion_District_Instance = 15;

// Linux XP2 RVA 0x291cd70
OStream& operator<<(OStream& stream, const GameCore::District::Instance& value) {
    stream << CurrentVersion_District_Instance;
    stream << value.m_id;
    stream << value.m_kLocation;
    stream << value.m_iCityID;
    stream << value.m_eDistrictType;
    stream << value.m_iGarrisonDamage;
    stream << value.m_iOuterDefensesDamage;
    stream << value.m_iLastTurnDamaged;
    stream << value.m_iRemainingAttacks;
    stream << value.m_iCost;
    stream << value.m_bIsComplete;
    value.m_kProperties.get().Serialize(
        stream, Data::VariantSerializationOptions::SaveKeyNames);
    stream << value.m_aYieldChanges;
    stream << value.m_aBaseYieldChanges;
    stream << value.m_aYieldAdjacencyModifiers;
    stream << value.m_iExtraRegionalRange;
    stream << value.m_iExtraRegionalEntertainment;
    stream << value.m_iExtraEntertainment;
    stream << value.m_aExtraRegionalYields;
    stream << value.m_aTourismAdjacencyYieldModifier;
    stream << value.m_iTourismChange;
    stream << value.m_aYieldAdjacencyMirrors;
    WriteIndexHashArray(stream, value.m_aGreatPersonPointChanges.get().begin(),
                        GameCore::Definitions::GetGreatPersonClassDefinitions());
    stream << value.m_iGreatPersonPointMultiplier;
    stream << value.m_iGreatPersonPointAdder;
    stream << value.m_iAirSlotsModifier;
    stream << value.m_iWithinOneHexEspionageDefenseBonus;
    stream << value.m_bUnderSiege;
    stream << value.m_bPillaged;
    return stream;
}

// Linux XP2 RVA 0x291cf60
IStream& operator>>(IStream& stream, GameCore::District::Instance& value) {
    int version;
    stream >> version;
    stream >> value.m_id;
    stream >> value.m_kLocation;
    stream >> value.m_iCityID;
    stream >> value.m_eDistrictType;
    stream >> value.m_iGarrisonDamage;
    stream >> value.m_iOuterDefensesDamage;
    stream >> value.m_iLastTurnDamaged;
    stream >> value.m_iRemainingAttacks;
    stream >> value.m_iCost;
    stream >> value.m_bIsComplete;
    value.m_kProperties.edit().Unserialize(stream, nullptr);

    GameCore::IndexSerializer::YieldTypes_ReadArray(stream, value.m_aYieldChanges.edit(), false);
    using YieldIndexList = GameCore::IndexList<
        int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>,
        &GameCore::Definitions::GetYieldDefinitions, void>;
    ReadVersioned(stream, value.m_aBaseYieldChanges, version, 9, YieldIndexList(0));
    GameCore::IndexSerializer::YieldTypes_ReadArray(
        stream, value.m_aYieldAdjacencyModifiers.edit(), false);
    ReadVersioned(stream, value.m_iExtraRegionalRange, version, 2, 0);
    ReadVersioned(stream, value.m_iExtraRegionalEntertainment, version, 2, 0);
    ReadVersioned(stream, value.m_iExtraEntertainment, version, 10, 0);
    ReadVersioned(stream, value.m_aExtraRegionalYields, version, 2, YieldIndexList(0));
    ReadVersioned(stream, value.m_aTourismAdjacencyYieldModifier, version, 14,
                  YieldIndexList(0));
    ReadVersioned(stream, value.m_iTourismChange, version, 3, 0);
    if (version >= 4) {
        stream >> value.m_aYieldAdjacencyMirrors;
    }
    ReadIndexHashArrayVersioned(
        stream, value.m_aGreatPersonPointChanges.edit().begin(),
        GameCore::Definitions::GetGreatPersonClassDefinitions(), version, 5, 0);
    ReadVersioned(stream, value.m_iGreatPersonPointMultiplier, version, 11, 0);
    ReadVersioned(stream, value.m_iGreatPersonPointAdder, version, 12, 0);
    ReadVersioned(stream, value.m_iAirSlotsModifier, version, 6, 0);
    ReadVersioned(stream, value.m_iWithinOneHexEspionageDefenseBonus, version, 15, 0);
    ReadVersioned(stream, value.m_bUnderSiege, version, 7, false);
    ReadVersioned(stream, value.m_bPillaged, version, 13, false);
    value.m_syncArchive.SetID(value.GetComponentID().GetBits());
    return stream;
}

} // namespace Serialization
