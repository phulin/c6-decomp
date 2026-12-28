#include "FAutoVariableAccess.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/GreatPeople.cpp.h"

namespace Serialization {

static const int CurrentVersion_Game_GreatPeople = 5;

// Linux XP2 RVA 0x29cdd50
OStream& operator<<(OStream& stream, const GameCore::Game::GreatPeople::TimelineEntry& value) {
    stream << CurrentVersion_Game_GreatPeople;
    stream << value.m_eIndividual;
    stream << value.m_eClass;
    stream << value.m_eEra;
    stream << value.m_iCost;
    stream << value.m_eClaimant;
    stream << value.m_iTurnGranted;
    return stream;
}

// Linux XP2 RVA 0x29cddc0
IStream& operator>>(IStream& stream, GameCore::Game::GreatPeople::TimelineEntry& value) {
    int version;
    stream >> version;
    stream >> value.m_eIndividual;
    stream >> value.m_eClass;
    stream >> value.m_eEra;
    stream >> value.m_iCost;
    stream >> value.m_eClaimant;
    ReadVersioned(stream, value.m_iTurnGranted, version, 3, -1);
    return stream;
}

// Linux XP2 RVA 0x29cde50
OStream& operator<<(OStream& stream, const GameCore::Game::GreatPeople::RejectionEntry& value) {
    stream << CurrentVersion_Game_GreatPeople;
    stream << value.m_eIndividual;
    stream << value.m_eRejectingPlayer;
    return stream;
}

// Linux XP2 RVA 0x29cde90
IStream& operator>>(IStream& stream, GameCore::Game::GreatPeople::RejectionEntry& value) {
    int version;
    stream >> version;
    stream >> value.m_eIndividual;
    stream >> value.m_eRejectingPlayer;
    return stream;
}

// Linux XP2 RVA 0x29cded0
OStream& operator<<(OStream& stream, const GameCore::Game::GreatPeople::GuaranteeEntry& value) {
    stream << CurrentVersion_Game_GreatPeople;
    stream << value.m_eClass;
    stream << value.m_ePlayer;
    stream << value.m_eEra;
    return stream;
}

// Linux XP2 RVA 0x29cdf20
IStream& operator>>(IStream& stream, GameCore::Game::GreatPeople::GuaranteeEntry& value) {
    int version;
    stream >> version;
    stream >> value.m_eClass;
    stream >> value.m_ePlayer;
    ReadVersioned(stream, value.m_eEra, version, 5, static_cast<GameCore::EraTypes>(-1));
    return stream;
}

// Linux XP2 RVA 0x29cdf90
OStream& operator<<(OStream& stream, const GameCore::Game::GreatPeople& value) {
    stream << CurrentVersion_Game_GreatPeople;
    stream << value.m_bTimelineInitialized;
    stream << value.m_vPastTimeline;
    WriteIndexHashArray(stream, value.m_vPresentTimeline.get().begin(),
                        GameCore::Definitions::GetGreatPersonClassDefinitions());
    stream << value.m_vRejectionList;
    stream << value.m_vGuaranteeList;
    return stream;
}

// Linux XP2 RVA 0x29ce020
IStream& operator>>(IStream& stream, GameCore::Game::GreatPeople& value) {
    int iVersion;
    stream >> iVersion;
    stream >> value.m_bTimelineInitialized;
    stream >> value.m_vPastTimeline;
    ReadIndexHashArray(stream, value.m_vPresentTimeline.edit().begin(),
                       GameCore::Definitions::GetGreatPersonClassDefinitions());
    if (iVersion <= 3) {
        uint uiNumGreatPersonClasses =
            GameCore::Definitions::GetGreatPersonClassDefinitions().GetCount();
        GameCore::Game::GreatPeople::Timeline vUnused;
        vUnused.resize(uiNumGreatPersonClasses, GameCore::Game::GreatPeople::TimelineEntry{});
        ReadIndexHashArray(stream, vUnused.begin(),
                           GameCore::Definitions::GetGreatPersonClassDefinitions());
    }
    stream >> value.m_vRejectionList;
    if (iVersion >= 2) {
        stream >> value.m_vGuaranteeList;
    }
    return stream;
}

} // namespace Serialization
