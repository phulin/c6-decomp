#include "FAutoVariableAccess.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Techs.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

static const int CurrentVersion = 6;

// Linux XP2 RVA 0x2b89f90
OStream& operator<<(OStream& stream, const GameCore::Player::Techs& value) {
    stream << CurrentVersion;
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

} // namespace Serialization
