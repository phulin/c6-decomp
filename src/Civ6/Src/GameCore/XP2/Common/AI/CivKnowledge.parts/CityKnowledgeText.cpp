#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledgeOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_RangeAttack.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.parts/Sequence.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include <algorithm>
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "au/GameCore/AI/CityKnowledgeText.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x1ffc7e0
void CityKnowledge::Write(Serialization::OStream & stream) const {
    const uint version = 7;
    stream << version;
    Serialization::EnumToStream(stream, m_id.GetOwner());
    stream << m_id.GetID();
    stream << m_turnsSinceObservation;
    stream << m_population;
    stream << m_location;
    stream << m_region;
    stream << m_isOriginalCapital;
    stream << m_isCapital;
    stream << m_isOccupied;
    stream << m_cityReligion;
    stream << m_currentLoyalty;
    stream << m_loyaltyChangePerTurn;
    stream << m_nextCivIdentity;
    stream << m_cityDefenses;
    Serialization::WriteIndexHashArray(stream, &m_expectedYield.front(),
                                       Definitions::GetYieldDefinitions());
    Serialization::WriteIndexHashArray(stream, &m_hasBuildings.front(),
                                       Definitions::GetBuildingDefinitions());
    Serialization::WriteIndexHashArray(stream, &m_buildingsInProgress.front(),
                                       Definitions::GetBuildingDefinitions());
    Serialization::WriteIndexHashArray(stream, &m_cityDistricts.front(),
                                       Definitions::GetDistrictDefinitions());
    stream << m_greatWorksInCity;
    stream << m_ownedResources;
}

// Linux XP2 RVA 0x1ffc990
void CityKnowledge::Read(Serialization::IStream & stream) {
    uint version;
    stream >> version;
    GameCore::PlayerTypes owner;
    uint id;
    Serialization::EnumFromStream(stream, owner);
    stream >> id;
    m_id = GameCore::Player::CityID(owner, id);
    stream >> m_turnsSinceObservation;
    stream >> m_population;
    stream >> m_location;
    stream >> m_region;
    Serialization::ReadVersioned(stream, m_isOriginalCapital, version, 5, false);
    stream >> m_isCapital;
    Serialization::ReadVersioned(stream, m_isOccupied, version, 4, false);
    Serialization::ReadVersioned(stream, m_cityReligion, version, 2,
                                 GameCore::ReligionTypes(-1));
    Serialization::ReadVersioned(stream, m_currentLoyalty, version, 6,
                                 GameCore::FixedPoint(100));
    Serialization::ReadVersioned(stream, m_loyaltyChangePerTurn, version, 6,
                                 GameCore::FixedPoint(0));
    Serialization::ReadVersioned(stream, m_nextCivIdentity, version, 6,
                                 GameCore::PlayerTypes(-1));
    stream >> m_cityDefenses;
    Serialization::ReadIndexHashArray(stream, &m_expectedYield.front(),
                                      Definitions::GetYieldDefinitions());
    Serialization::ReadIndexHashArray(stream, &m_hasBuildings.front(),
                                      Definitions::GetBuildingDefinitions());
    Serialization::ReadIndexHashArray(stream, &m_buildingsInProgress.front(),
                                      Definitions::GetBuildingDefinitions());
    Serialization::ReadIndexHashArrayVersioned(stream, &m_cityDistricts.front(),
                                               Definitions::GetDistrictDefinitions(), version, 3, 0);
    Serialization::ReadVersioned(stream, m_greatWorksInCity, version, 7, m_greatWorksInCity);
    Serialization::ReadVersioned(stream, m_ownedResources, version, 7, m_ownedResources);
}

// Linux XP2 RVA 0x1ffd9d0
AutoVariableString CityKnowledge::toString() const {
    AutoVariableString text;
    text.sprintf("City %d %d at %d %d, Region %d, %s capital, Pop %d, last seen %d, religion %d, yields: ",
        m_id.GetOwner(), m_id.GetID(), m_location.x, m_location.y, m_region,
        (m_isCapital ? "Is" : "Is not"), m_population, m_turnsSinceObservation, m_cityReligion);
    text << m_expectedYield;
    text.append("Bldgs: ");
    text << m_hasBuildings;
    text << m_buildingsInProgress;
    text.append("Districts: ");
    text << m_cityDistricts;
    text.append_sprintf("Religion %d, Defenses: ", m_cityReligion);
    for (auto defense = m_cityDefenses.begin(), end = m_cityDefenses.end(); defense != end; ++defense) {
        text.append_sprintf("District %d %d type %d Garrison %3.1f, Outer Def %3.1f, Attack %3.1f ",
                defense->DistrictId.GetOwner(), defense->DistrictId.GetID(), defense->District,
                defense->GarrisonDefense.AsFloat(), defense->OuterDefense.AsFloat(), defense->AttackStrength.AsFloat());
    }
    return text;
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x1ffd980
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::CityKnowledge & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.h"
#include "au/GameCore/AI/PlayerKnowledge.cpp.h"

#include <algorithm>

namespace GameCore::AI {

// Linux XP2 RVA 0x1fffad0
void PlayerKnowledge::Update() {
    if (m_playerId == static_cast<GameCore::PlayerTypes>(-1)) {
        return;
    }

    m_victoryProgress = 0;
    const GameCore::Player::Instance & player =
        GameCore::Context::Globals::GetPlayer(m_playerId);
    const GameCore::Game::VictoryManager & victoryManager =
        GameCore::Context::Globals::GetGame()->GetVictoryManager();

    int totalProgress;
    int curProgress;
    for (const auto & victory : victoryManager.GetVictoryRequirements()) {
        if (victory.TeamId != player.GetTeam()) {
            continue;
        }
        if (!victory.RequirementSet) {
            continue;
        }
        if (victory.RequirementSet->GetProgress(curProgress, totalProgress) &&
            totalProgress > 0) {
            const GameCore::FixedPoint progress =
                GameCore::FixedPoint(curProgress) / GameCore::FixedPoint(totalProgress);
            m_victoryProgress = std::max(m_victoryProgress, progress);
        }
    }
}

} // namespace GameCore::AI
