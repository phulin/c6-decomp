#include "FAutoVariableAccess.inl"
#include "FixedPointT.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/TreeManagement.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Player/Techs.cpp.h"

namespace Serialization {

static const int CurrentVersion_Player_Techs = 6;

// Linux XP2 RVA 0x2b89f90
OStream& operator<<(OStream& stream, const GameCore::Player::Techs& value) {
    stream << CurrentVersion_Player_Techs;
    stream << value.m_kResearchQueue;
    stream << value.m_xResearchOverflow;
    stream << value.m_xScienceRateChange;
    stream << value.m_iModifiedBoost;
    WriteIndexHashArray(stream, &value.m_abHasTech.get().front(),
                        GameCore::Definitions::GetTechnologyDefinitions());
    WriteIndexHashArray(stream, &value.m_abBoostTriggered.get().front(),
                        GameCore::Definitions::GetTechnologyDefinitions());
    WriteIndexHashArray(stream, &value.m_axResearchProgress.get().front(),
                        GameCore::Definitions::GetTechnologyDefinitions());
    stream << value.m_iNumRandomTechBoostsOnNewEra;
    stream << value.m_iNumTechsRepeated;
    stream << value.m_iFreeTechBoostWonderEra;
    return stream;
}

// Linux XP2 RVA 0x2b8a090
IStream& operator>>(IStream& stream, GameCore::Player::Techs& value) {
    int version;
    stream >> version;
    value.Reset();
    stream >> value.m_kResearchQueue;
    stream >> value.m_xResearchOverflow;
    stream >> value.m_xScienceRateChange;
    ReadVersioned(stream, value.m_iModifiedBoost.edit(), version, 3, 0);
    ReadIndexHashArray(stream, &value.m_abHasTech.edit().front(),
                       GameCore::Definitions::GetTechnologyDefinitions());
    ReadIndexHashArray(stream, &value.m_abBoostTriggered.edit().front(),
                       GameCore::Definitions::GetTechnologyDefinitions());
    ReadIndexHashArray(stream, &value.m_axResearchProgress.edit().front(),
                       GameCore::Definitions::GetTechnologyDefinitions());
    ReadVersioned(stream, value.m_iNumRandomTechBoostsOnNewEra.edit(), version, 2, 0);
    if (version <= 4) {
        GameCore::Player::TreeManagement treeManagement;
        stream >> treeManagement;
    }
    ReadVersioned(stream, value.m_iNumTechsRepeated.edit(), version, 4, 0);
    ReadVersioned(stream, value.m_iFreeTechBoostWonderEra.edit(), version, 6, 0);
    return stream;
}

} // namespace Serialization
