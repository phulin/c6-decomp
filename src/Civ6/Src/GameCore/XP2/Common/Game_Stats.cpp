#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableCopy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/Stats.cpp.h"

namespace Serialization {

static const int CurrentVersion_Game_Stats = 4;

// Linux XP2 RVA 0x2a1b4b0
OStream& operator<<(OStream& stream, const GameCore::Game::Stats& value) {
    stream << CurrentVersion_Game_Stats;
    WriteIndexHashArray(stream, &value.m_aiNumUnitsConstructed.get().front(),
                        GameCore::Definitions::GetUnitDefinitions());
    stream << value.m_wondersBuilt;
    stream << value.m_TotalAlliancesFormed;
    stream << value.m_TotalEmergencyAlliancesFormed;
    stream << value.m_TotalFreeCities;
    stream << value.m_SmallestEmergencyAllianceSize;
    stream << value.m_LargestEmergencyAllianceSize;
    stream << value.m_AverageEmergencyAllianceSize;
    stream << value.m_NumUnitsKilled;
    return stream;
}

// Linux XP2 RVA 0x2a1b570
IStream& operator>>(IStream& stream, GameCore::Game::Stats& value) {
    int version;
    stream >> version;
    value.Reset();
    ReadIndexHashArray(stream, &value.m_aiNumUnitsConstructed.edit().front(),
                       GameCore::Definitions::GetUnitDefinitions());
    ReadVersioned(stream, value.m_wondersBuilt, version, 2, value.m_wondersBuilt);
    ReadVersioned(stream, value.m_TotalAlliancesFormed, version, 3, 0);
    ReadVersioned(stream, value.m_TotalEmergencyAlliancesFormed, version, 3, 0);
    ReadVersioned(stream, value.m_TotalFreeCities, version, 3, 0);
    ReadVersioned(stream, value.m_SmallestEmergencyAllianceSize, version, 3, 0);
    ReadVersioned(stream, value.m_LargestEmergencyAllianceSize, version, 3, 0);
    ReadVersioned(stream, value.m_AverageEmergencyAllianceSize, version, 3, 0.0f);
    ReadVersioned(stream, value.m_NumUnitsKilled, version, 4, 0);
    return stream;
}

} // namespace Serialization

#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.parts/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "au/GameCore/Game/Stats.cpp.h"

namespace GameCore::Game {

uint Stats::ms_uiComponentIndex = ~0u;
uint Stats::ms_uiComponentID = 0;

// Linux XP2 RVA 0x2a1b7f0
Stats * Stats::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Game_Stats.cpp"),
        69, 51, 0) Stats();
}

// Linux XP2 RVA 0x2a1b860
Stats::Stats()
    : m_syncArchive(*this, AutoVariableString("GameStats"), AutoVariable::GetSyncManager()),
      m_aiNumUnitsConstructed(AutoVariableString("m_aiNumUnitsConstructed"), m_syncArchive),
      m_wondersBuilt(AutoVariableString("m_wondersBuilt"), m_syncArchive),
      m_TotalAlliancesFormed(AutoVariableString("m_TotalAlliancesFormed"), m_syncArchive),
      m_TotalEmergencyAlliancesFormed(AutoVariableString("m_TotalEmergencyAlliancesFormed"), m_syncArchive),
      m_TotalFreeCities(AutoVariableString("m_TotalFreeCities"), m_syncArchive),
      m_SmallestEmergencyAllianceSize(AutoVariableString("m_SmallestEmergencyAllianceSize"), m_syncArchive),
      m_LargestEmergencyAllianceSize(AutoVariableString("m_LargestEmergencyAllianceSize"), m_syncArchive),
      m_AverageEmergencyAllianceSize(AutoVariableString("m_AverageEmergencyAllianceSize"), m_syncArchive),
      m_NumUnitsKilled(AutoVariableString("m_NumUnitsKilled"), m_syncArchive) {}

// Linux XP2 RVA 0x2a1bc40
// Linux XP2 RVA 0x2a1bd80
Stats::~Stats() {
    Uninitialize();
}

// Linux XP2 RVA 0x2a1b730
const GameCore::Game::Stats & Stats::Get() {
    return *static_cast<const Stats*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a1b750
GameCore::Game::Stats & Stats::Edit() {
    return *static_cast<Stats*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a1b770
void Stats::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

} // namespace GameCore::Game

namespace GameCore::Game {

// Linux XP2 RVA 0x2a1bda0
void Stats::Initialize(Game::IInstance* parent) {
    m_pkParent = parent;
    m_syncArchive.SetID(Player::ComponentID(PlayerTypes::NO_PLAYER, 0, Player::ComponentID::GAME_STATS).GetBits());
    m_buildingConstructedHandle = EditParent().GetSignals().OnBuildingConstructed.Subscribe(
        Message::Slot(this, &Stats::OnBuildingConstructed));
    Reset();
}

// Linux XP2 RVA 0x2a1bee0
void Stats::Reset() {
    const auto& units = Definitions::GetUnitDefinitions();
    m_aiNumUnitsConstructed.edit().clear();
    m_aiNumUnitsConstructed.edit().resize(units.GetCount(), 0);
    m_wondersBuilt.edit().Reset(0);
    m_TotalAlliancesFormed = 0;
    m_TotalEmergencyAlliancesFormed = 0;
    m_TotalFreeCities = 0;
    m_SmallestEmergencyAllianceSize = 0;
    m_LargestEmergencyAllianceSize = 0;
    m_AverageEmergencyAllianceSize = 0.0f;
    m_NumUnitsKilled.edit() = 0;
}

// Linux XP2 RVA 0x2a1be80
void Stats::OnBuildingConstructed(City::Instance*, BuildingTypes building, int plotIndex, bool original) {
    if (original && building != BuildingTypes::NO_BUILDING && plotIndex >= 0) {
        ++m_wondersBuilt.edit()[static_cast<int>(building)];
    }
}

// Linux XP2 RVA 0x2a1beb0
void Stats::Uninitialize() {
    m_syncArchive.SetID(0xffffffffu);
    m_buildingConstructedHandle.Unsubscribe();
}

} // namespace GameCore::Game

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Game {

void Stats::OnCombatOccuredBeforeSignal(const Combat::Results& result) {
    if ((result.GetUnit(Combat::MEMBER_ATTACKER) && result.GetUnit(Combat::MEMBER_ATTACKER)->IsDelayedDeath()) ||
        (result.GetUnit(Combat::MEMBER_DEFENDER) && result.GetUnit(Combat::MEMBER_DEFENDER)->IsDelayedDeath())) {
        int& killed = m_NumUnitsKilled.edit();
        killed = static_cast<int>(killed + 1u);
    }
}

} // namespace GameCore::Game
