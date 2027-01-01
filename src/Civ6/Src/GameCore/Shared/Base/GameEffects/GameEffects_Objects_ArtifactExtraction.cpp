#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Utilities.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Alliance.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Objects_ArtifactExtraction.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Belief.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Congress.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_District.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Emergency.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Game.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Improvement.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Player.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_PotentialTradeRoute.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Team.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_TradeRoute.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Unit.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Objects_UnitDeath.h"

#include <cstdint>

#include <memory>

#include <tuple>

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Logging.h"

#include "CivTech/Libs/Types/Types_GUID.h"

#include <functional>

#include <sstream>

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

namespace GameEffects::Objects {

ArtifactExtraction::ArtifactExtraction(GameCore::PlotCoord plotId, int turn) {
    m_PlotID = plotId;
    m_Turn = turn;
    m_RandNumbers[0] = GameCore::Context::Globals::GetGame()->GetRandNum(
        100, "Random value for UnitDeath Object");
}

// Linux XP2 RVA 0x23724a0
ArtifactExtraction::~ArtifactExtraction() {}

// Linux XP2 RVA 0x23724c0
static const GameEffects::ModifierObjectTypeId ArtifactExtraction_TypeId = {0x3cdd3a5c, 0x1ded, 0x4be9, {0xbf, 0xb5, 0x3e, 0x5c, 0x99, 0x1a, 0x22, 0xbb}};

// Linux XP2 RVA 0x23724e0
std::string ArtifactExtraction::GetTypeName() const {
    return "LOC_MODIFIER_OBJECT_ARTIFACT_EXTRACTION";
}

GameEffects::ModifierObjectTypeId ArtifactExtraction::GetTypeId() const {
    return ArtifactExtraction_TypeId;
}

// Linux XP2 RVA 0x2372520
std::string ArtifactExtraction::GetName() const {
    return "Artifact Extraction";
}

// Linux XP2 RVA 0x2372560
IModifierObjectInterface* ArtifactExtraction::QueryInterface(const ModifierObjectTypeId& type, bool report) {
    if (type == IPlotInterface::GetInterfaceTypeId())
        return static_cast<IPlotInterface*>(this);
    if (type == IGameInterface::GetInterfaceTypeId())
        return static_cast<IGameInterface*>(this);
    if (type == IRandomInterface::GetInterfaceTypeId())
        return static_cast<IRandomInterface*>(this);
    if (report) Logging::ObjectDoesNotSupportInterface(ArtifactExtraction::ToString(), type);
    return nullptr;
}

// Linux XP2 RVA 0x23727b0
bool ArtifactExtraction::operator<(const IModifierObject& rhs) const {
    if (!(rhs.GetTypeId() == ArtifactExtraction::GetTypeId()))
        return rhs.GetTypeId() < ArtifactExtraction::GetTypeId();
    const auto& other = static_cast<const ArtifactExtraction&>(rhs);
    if (m_Turn != other.m_Turn) return m_Turn < other.m_Turn;
    // XP2 orders the converted coordinate pointers, not the coordinate values.
    return std::less<const int*>{}(m_PlotID, other.m_PlotID);
}

// Linux XP2 RVA 0x2372860
bool ArtifactExtraction::operator==(const IModifierObject& rhs) const {
    if (!(rhs.GetTypeId() == ArtifactExtraction::GetTypeId()))
        return false;
    const auto& other = static_cast<const ArtifactExtraction&>(rhs);
    return m_Turn == other.m_Turn && m_PlotID == other.m_PlotID;
}

// Linux XP2 RVA 0x2372650
std::string ArtifactExtraction::ToString() const {
    std::stringstream stream;
    stream << ArtifactExtraction::GetName();
    return stream.str();
}

} // namespace GameEffects::Objects

// Linux XP2 RVA 0x23728e0
bool GameEffects::Objects::ArtifactExtraction::IsTemporary() const { return false; }

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23728f0
GameCore::Game::Instance * ArtifactExtraction::EditGame() { return GameCore::Context::Globals::EditGame(); }

// Linux XP2 RVA 0x2372910
const GameCore::Game::Instance * ArtifactExtraction::GetGame() const { return GameCore::Context::Globals::GetGame(); }

// Linux XP2 RVA 0x2372930
const GameEffects::PlotReference ArtifactExtraction::GetPlot() const {
    return GameCore::Context::Globals::EditMap()->EditPlot(m_PlotID);
}

// Linux XP2 RVA 0x2372960
const GameEffects::PlotIndex ArtifactExtraction::GetPlotIndex() const {
    const auto plot = ArtifactExtraction::GetPlot();
    return plot ? plot->GetIndex() : -1;
}

// Linux XP2 RVA 0x2372990
const GameCore::PlotCoord ArtifactExtraction::GetPlotLocation() const {
    return m_PlotID;
}

} // namespace GameEffects::Objects

// Linux XP2 RVA 0x23729d0
bool GameEffects::Objects::ArtifactExtraction::IsFixedLocation() const {
    return true;
}

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23729f0
int ArtifactExtraction::GetRandomValue(int index) const {
    return static_cast<unsigned>(index) <= 0 ? m_RandNumbers[index] : 100;
}

} // namespace GameEffects::Objects

static unsigned int GameEffects_ArtifactExtraction_CurrentVersion = 1;

namespace Serialization {

// Linux XP2 RVA 0x2372a20
OStream& operator<<(OStream& saveTo,
                    const std::shared_ptr<GameEffects::Objects::ArtifactExtraction>& readFrom) {
    saveTo << GameEffects_ArtifactExtraction_CurrentVersion;
    saveTo << readFrom->m_PlotID;
    saveTo << readFrom->m_Turn;
    return saveTo;
}

// Linux XP2 RVA 0x2372a70
IStream& operator>>(IStream& loadFrom,
                    std::shared_ptr<GameEffects::Objects::ArtifactExtraction>& writeTo) {
    unsigned int version = 0;
    loadFrom >> version;
    (void)version;

    int turn = -1;
    GameCore::PlotCoord location;
    loadFrom >> turn;
    loadFrom >> location;
    writeTo = std::static_pointer_cast<GameEffects::Objects::ArtifactExtraction>(
        GameEffects::MakeObject(location, turn));
    return loadFrom;
}

} // namespace Serialization
