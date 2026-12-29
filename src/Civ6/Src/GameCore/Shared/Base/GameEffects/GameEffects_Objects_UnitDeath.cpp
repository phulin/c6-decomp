#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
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
#include "Reconstruction/inc/GameEffects/Functions.hpp"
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
#include "au/Serialization/GameEffects/Objects.cpp.h"

#include <cstdint>
#include <memory>
#include <tuple>

#include "Reconstruction/inc/GameEffects/Logging/Functions.hpp"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Results.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "au/GameEffects/Objects/UnitDeath.cpp.h"
#include <sstream>

// Linux XP2 RVA 0x2373960
bool GameEffects::Objects::UnitDeath::IsFixedLocation() const {
    return true;
}

namespace GameEffects::Objects {

// Linux XP2 RVA 0x2373150
UnitDeath::UnitDeath(const GameCore::Combat::Results * combatResults, int UniqueID)
    : m_UniqueID(UniqueID),
      m_VictimUnit(GameCore::UnitTypes(-1)),
      m_VictimPlayer(GameCore::PlayerTypes(-1)),
      m_KillingPlayer(GameCore::PlayerTypes(-1)),
      m_KillingUnit(GameCore::UnitTypes(-1)),
      m_KillingDistrict(GameCore::DistrictTypes(-1)) {
    m_Turn = -1;
    if (!combatResults) return;

    for (auto & i : m_RandNumbers) {
        i = GameCore::Context::Globals::GetGame()->GetRandNum(
            100, "Random value for UnitDeath Object");
    }

    if (combatResults->GetUnit(GameCore::Combat::MEMBER_ATTACKER) &&
        combatResults->GetUnit(GameCore::Combat::MEMBER_ATTACKER)->IsDelayedDeath()) {
        if (combatResults->GetUnit(GameCore::Combat::MEMBER_DEFENDER)) {
            const auto * pDefender = combatResults->GetUnit(GameCore::Combat::MEMBER_DEFENDER);
            m_KillingUnit = pDefender->GetType();
            m_KillingPlayer = pDefender->GetOwner();
        } else if (combatResults->GetDistrict(GameCore::Combat::MEMBER_DEFENDER)) {
            const auto * pDefender = combatResults->GetDistrict(GameCore::Combat::MEMBER_DEFENDER);
            m_KillingDistrict = pDefender->GetType();
            m_KillingPlayer = pDefender->GetOwner();
        }

        const auto * pUnit = combatResults->GetUnit(GameCore::Combat::MEMBER_ATTACKER);
        m_VictimUnit = pUnit->GetType();
        m_VictimPlayer = pUnit->GetOwner();
        m_Turn = UnitDeath::GetGame()->GetCurrentGameTurn();
    } else {
        if (!combatResults->GetUnit(GameCore::Combat::MEMBER_DEFENDER) ||
            !combatResults->GetUnit(GameCore::Combat::MEMBER_DEFENDER)->IsDelayedDeath()) return;

        if (combatResults->GetUnit(GameCore::Combat::MEMBER_ATTACKER)) {
            const auto * pDefender = combatResults->GetUnit(GameCore::Combat::MEMBER_ATTACKER);
            m_KillingUnit = pDefender->GetType();
            m_KillingPlayer = pDefender->GetOwner();
        } else if (combatResults->GetDistrict(GameCore::Combat::MEMBER_ATTACKER)) {
            const auto * pDefender = combatResults->GetDistrict(GameCore::Combat::MEMBER_ATTACKER);
            m_KillingDistrict = pDefender->GetType();
            m_KillingPlayer = pDefender->GetOwner();
        }

        const auto * pUnit = combatResults->GetUnit(GameCore::Combat::MEMBER_DEFENDER);
        m_VictimUnit = pUnit->GetType();
        m_VictimPlayer = pUnit->GetOwner();
        m_Turn = UnitDeath::GetGame()->GetCurrentGameTurn();
    }

    m_PlotID = combatResults->GetLocation();
}

// Linux XP2 RVA 0x23734b0
std::string UnitDeath::GetTypeName() const {
    return "LOC_MODIFIER_OBJECT_UNIT_DEATH";
}

// Linux XP2 RVA 0x23734f0
std::string UnitDeath::GetName() const {
    return "UnitDeath";
}

// Linux XP2 RVA 0x2373460
const GameCore::Game::Instance * UnitDeath::GetGame() const { return GameCore::Context::Globals::GetGame(); }

// Linux XP2 RVA 0x2373890
GameCore::Game::Instance * UnitDeath::EditGame() { return GameCore::Context::Globals::EditGame(); }

// Linux XP2 RVA 0x23738c0
const GameEffects::PlotReference UnitDeath::GetPlot() const {
    return GameCore::Context::Globals::EditMap()->EditPlot(m_PlotID);
}

// Linux XP2 RVA 0x23738f0
const GameEffects::PlotIndex UnitDeath::GetPlotIndex() const {
    const auto plot = UnitDeath::GetPlot();
    return plot ? plot->GetIndex() : -1;
}

// Linux XP2 RVA 0x2373920
const GameCore::PlotCoord UnitDeath::GetPlotLocation() const {
    return m_PlotID;
}

} // namespace GameEffects::Objects

// Linux XP2 RVA 0x2373880
bool GameEffects::Objects::UnitDeath::IsTemporary() const { return false; }

namespace GameEffects::Objects {

// Linux XP2 RVA 0x2373980
int UnitDeath::GetRandomValue(int index) const {
    return static_cast<unsigned>(index) < 3 ? m_RandNumbers[index] : 100;
}

// Linux XP2 RVA 0x2373490
static const GameEffects::ModifierObjectTypeId UnitDeath_TypeId = {0x4692ad40, 0x38f9, 0x4dc0, {0x90, 0xa8, 0xbd, 0xfc, 0xc6, 0x2f, 0xd8, 0x43}};
GameEffects::ModifierObjectTypeId UnitDeath::GetTypeId() const {
    return UnitDeath_TypeId;
}

// Linux XP2 RVA 0x2373650
std::string UnitDeath::ToString() const {
    std::stringstream stream;
    stream << "UnitDeath";
    return stream.str();
}

// Linux XP2 RVA 0x2373530
IModifierObjectInterface* UnitDeath::QueryInterface(const ModifierObjectTypeId& type, bool report) {
    if (type == IPlotInterface::GetInterfaceTypeId())
        return static_cast<IPlotInterface*>(this);
    if (type == IGameInterface::GetInterfaceTypeId())
        return static_cast<IGameInterface*>(this);
    if (type == IUnitDeathInterface::GetInterfaceTypeId())
        return static_cast<IUnitDeathInterface*>(this);
    if (type == IRandomInterface::GetInterfaceTypeId())
        return static_cast<IRandomInterface*>(this);
    if (report) Logging::ObjectDoesNotSupportInterface(UnitDeath::ToString(), type);
    return nullptr;
}

// Linux XP2 RVA 0x2373790
bool UnitDeath::operator<(const IModifierObject& rhs) const {
    if (!(rhs.GetTypeId() == UnitDeath::GetTypeId()))
        return rhs.GetTypeId() < UnitDeath::GetTypeId();
    const auto& other = static_cast<const UnitDeath&>(rhs);
    return m_UniqueID < other.m_UniqueID;
}

// Linux XP2 RVA 0x2373820
bool UnitDeath::operator==(const IModifierObject& rhs) const {
    if (!(rhs.GetTypeId() == UnitDeath::GetTypeId()))
        return false;
    const auto& other = static_cast<const UnitDeath&>(rhs);
    return m_UniqueID == other.m_UniqueID;
}

} // namespace GameEffects::Objects

// Linux XP2 RVA 0x2434ed0
const GameCore::UnitTypes GameEffects::Objects::UnitDeath::GetVictimUnitType() const {
    return m_VictimUnit;
}

// Linux XP2 RVA 0x2434ee0
const GameCore::PlayerTypes GameEffects::Objects::UnitDeath::GetVictimPlayerType() const {
    return m_VictimPlayer;
}

// Linux XP2 RVA 0x2434ef0
const GameCore::UnitTypes GameEffects::Objects::UnitDeath::GetKillerUnitType() const {
    return m_KillingUnit;
}

// Linux XP2 RVA 0x2434f00
const GameCore::DistrictTypes GameEffects::Objects::UnitDeath::GetKillerDistrictType() const {
    return m_KillingDistrict;
}

// Linux XP2 RVA 0x2434f10
const GameCore::PlayerTypes GameEffects::Objects::UnitDeath::GetKillerPlayerType() const {
    return m_KillingPlayer;
}

// Linux XP2 RVA 0x2434f20
const int GameEffects::Objects::UnitDeath::GetTurnOfDeath() const {
    return m_Turn;
}

static unsigned int GameEffects_UnitDeath_CurrentVersion = 1;

namespace Serialization {

// Linux XP2 RVA 0x23739b0
OStream& operator<<(OStream& saveTo,
                    const std::shared_ptr<GameEffects::Objects::UnitDeath>& readFrom) {
    saveTo << GameEffects_UnitDeath_CurrentVersion;
    saveTo << readFrom->m_UniqueID;
    saveTo << readFrom->m_VictimUnit;
    saveTo << readFrom->m_VictimPlayer;
    saveTo << readFrom->m_KillingPlayer;
    saveTo << readFrom->m_KillingUnit;
    saveTo << readFrom->m_KillingDistrict;
    saveTo << readFrom->m_PlotID;
    saveTo << readFrom->m_Turn;
    return saveTo;
}

// Linux XP2 RVA 0x2373a60
IStream& operator>>(IStream& loadFrom,
                    std::shared_ptr<GameEffects::Objects::UnitDeath>& writeTo) {
    unsigned int version = 0;
    loadFrom >> version;
    (void)version;

    int uniqueId = -1;
    loadFrom >> uniqueId;
    writeTo = std::static_pointer_cast<GameEffects::Objects::UnitDeath>(
        GameEffects::MakeObject(static_cast<const GameCore::Combat::Results*>(nullptr), uniqueId));
    loadFrom >> writeTo->m_VictimUnit;
    loadFrom >> writeTo->m_VictimPlayer;
    loadFrom >> writeTo->m_KillingPlayer;
    loadFrom >> writeTo->m_KillingUnit;
    loadFrom >> writeTo->m_KillingDistrict;
    loadFrom >> writeTo->m_PlotID;
    loadFrom >> writeTo->m_Turn;
    return loadFrom;
}

} // namespace Serialization
