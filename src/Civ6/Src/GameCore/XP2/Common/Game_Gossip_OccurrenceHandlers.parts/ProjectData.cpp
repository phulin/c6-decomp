#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_OccurrenceHandlers.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/Gossip/ProjectData.cpp.h"

namespace Serialization {

static const int CurrentVersion_Game_Gossip_ProjectData = 6;

// Linux XP2 RVA 0x29b6610
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::ProjectData& value) {
    stream << CurrentVersion_Game_Gossip_ProjectData;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.eProject), GameCore::Definitions::GetProjectDefinitions());
    return stream;
}

// Linux XP2 RVA 0x29b6650
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::ProjectData& value) {
    int version;
    stream >> version;
    value.eProject = static_cast<GameCore::ProjectTypes>(ReadHashToIndex(stream, GameCore::Definitions::GetProjectDefinitions()));
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/Gossip/RockConcertData.cpp.h"

namespace Serialization {

static const int CurrentVersion_Game_Gossip_RockConcertData = 6;

// Linux XP2 RVA 0x29b66f0
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::RockConcertData& value) {
    stream << CurrentVersion_Game_Gossip_RockConcertData;
    stream << value.eBandPlayer;
    stream << value.cityID;
    stream << value.szBandName;
    stream << value.eResult;
    return stream;
}

// Linux XP2 RVA 0x29b6750
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::RockConcertData& value) {
    int version;
    stream >> version;
    stream >> value.eBandPlayer;
    stream >> value.cityID;
    stream >> value.szBandName;
    stream >> value.eResult;
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/Gossip/StrategyData.cpp.h"

namespace Serialization {

static const int CurrentVersion_Game_Gossip_StrategyData = 6;

// Linux XP2 RVA 0x29b6850
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::StrategyData& value) {
    stream << CurrentVersion_Game_Gossip_StrategyData;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.iStrategy), GameCore::Definitions::GetStrategyDefinitions());
    stream << value.bStarted;
    return stream;
}

// Linux XP2 RVA 0x29b68a0
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::StrategyData& value) {
    int version;
    stream >> version;
    value.iStrategy = static_cast<int>(ReadHashToIndex(stream, GameCore::Definitions::GetStrategyDefinitions()));
    stream >> value.bStarted;
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/Gossip/UnitImprovementBuildingData.cpp.h"

namespace Serialization {

static const int CurrentVersion_Game_Gossip_UnitImprovementBuildingData = 6;

// Linux XP2 RVA 0x29b6a80
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::UnitImprovementBuildingData& value) {
    stream << CurrentVersion_Game_Gossip_UnitImprovementBuildingData;
    stream << value.eUnit;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.eImprovement), GameCore::Definitions::GetImprovementDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.eBuilding), GameCore::Definitions::GetBuildingDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.eDistrict), GameCore::Definitions::GetDistrictDefinitions());
    return stream;
}

// Linux XP2 RVA 0x29b6af0
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::UnitImprovementBuildingData& value) {
    int version;
    stream >> version;
    stream >> value.eUnit;
    value.eImprovement = static_cast<GameCore::ImprovementTypes>(ReadHashToIndexVersioned(
        stream, GameCore::Definitions::GetImprovementDefinitions(), version, 6, -1));
    value.eBuilding = static_cast<GameCore::BuildingTypes>(ReadHashToIndexVersioned(
        stream, GameCore::Definitions::GetBuildingDefinitions(), version, 6, -1));
    value.eDistrict = static_cast<GameCore::DistrictTypes>(ReadHashToIndexVersioned(
        stream, GameCore::Definitions::GetDistrictDefinitions(), version, 6, -1));
    if (version < 6) {
        stream >> value.eImprovement;
        stream >> value.eBuilding;
    }
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/Gossip/OccurrenceList.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x29b6c60
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::OccurrenceList& items) {
    stream << static_cast<unsigned>(items.size());
    for (auto it = items.begin(); it != items.end(); ++it) {
        const auto* item = (*it).get();
        stream << static_cast<unsigned>(item->GetType());
        item->Write(stream);
    }
    return stream;
}

// Linux XP2 RVA 0x29b6d30
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::OccurrenceList& items) {
    unsigned count;
    stream >> count;
    auto& manager = GameCore::Game::Gossip::Manager::Edit();
    for (; count; --count) {
        unsigned type;
        stream >> type;
        auto* item = manager.CreateOccurrence(static_cast<GameCore::GossipTypes>(type));
        item->Read(stream);
        // XP2 constructs the shared_ptr from Occurrence*, whose vtable has no
        // destructor. Deleting a derived occurrence through this base is unsafe.
        const std::shared_ptr<GameCore::Game::Gossip::Occurrence> occurrence(item);
        items.push_back(occurrence);
    }
    return stream;
}

} // namespace Serialization

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Reconstruction/src/GameCore/Game/Gossip/OccurrenceInstance.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/Types/Types_ptr64.parts/ptr64.inl"
#ifdef _MSC_VER
#include "Reconstruction/src/GameCore/Game/Gossip/Descriptions.inl"
#endif
#include "Reconstruction/inc/GameCore/Game/Gossip/OccurrenceFactories.inl"
#include "au/GameCore/Game/Gossip/Occurrence.cpp.h"

namespace Serialization {
IStream& operator>>(IStream&, GameCore::GossipTypes&);
IStream& operator>>(IStream&, GameCore::PlayerTypes&);
OStream& operator<<(OStream&, const GameCore::GossipTypes&);
OStream& operator<<(OStream&, const GameCore::PlayerTypes&);
} // namespace Serialization

namespace GameCore::Game::Gossip {

// Linux XP2 RVA 0x29b6df0
void Occurrence::Read(Serialization::IStream& loadFrom) {
    Serialization::operator>>(loadFrom, m_eType);
    loadFrom >> m_iGameTurn;
    Serialization::operator>>(loadFrom, m_eViewedPlayer);
}

// Linux XP2 RVA 0x29b6e30
void Occurrence::Write(Serialization::OStream& saveTo) const {
    Serialization::operator<<(saveTo, m_eType);
    saveTo << m_iGameTurn;
    Serialization::operator<<(saveTo, m_eViewedPlayer);
}

} // namespace GameCore::Game::Gossip
