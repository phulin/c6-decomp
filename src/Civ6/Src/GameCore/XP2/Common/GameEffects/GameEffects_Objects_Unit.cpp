#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDValue.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Reconstruction/inc/GameEffects/Logging/Functions.hpp"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Belief.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerHasImprovement.h"
#include "au/GameEffects/Objects/Unit.cpp.h"
#include <sstream>

// Linux XP2 RVA 0x23f14a0
bool GameEffects::Objects::Unit::IsFixedLocation() const {
    return false;
}

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23f0b90
Unit::Unit(const GameCore::Unit::Instance* unit, GameEffects::UnitSubType subType, int32_t subValue) {
    m_Unit = unit ? unit->GetComponentID() : GameCore::Player::UnitID{};
    m_SubType = unit ? subType : GameEffects::UnitSubType::Base;
    m_SubValue = unit ? subValue : 0;
}

// Linux XP2 RVA 0x23f0d00
GameEffects::ModifierObjectReference Unit::GetPrimaryObject() {
    return GameEffects::MakeObject(Unit::GetUnit());
}

// Linux XP2 RVA 0x23f0d30
std::string Unit::GetTypeName() const {
    return "LOC_MODIFIER_OBJECT_UNIT";
}

// Linux XP2 RVA 0x23f0d70
std::string Unit::GetName() const {
    const auto* unit = Unit::GetUnit();
    return unit ? unit->GetName() : "Unknown Unit";
}

// Linux XP2 RVA 0x23f13d0
const GameCore::PlayerTypes Unit::GetPlayerId() const {
    return m_Unit.GetOwner();
}

// Linux XP2 RVA 0x23f13f0
const GameEffects::PlotReference Unit::GetPlot() const {
    const auto* unit = Unit::GetUnit();
    return unit ? const_cast<GameCore::Map::Plot::Instance*>(unit->GetPlot()) : nullptr;
}

// Linux XP2 RVA 0x23f1420
const GameEffects::PlotIndex Unit::GetPlotIndex() const {
    const auto* plot = Unit::GetPlot();
    return plot ? plot->GetIndex() : -1;
}

// Linux XP2 RVA 0x23f1450
const GameCore::PlotCoord Unit::GetPlotLocation() const {
    const auto* plot = Unit::GetPlot();
    return plot ? plot->GetLocation() : GameCore::PlotCoord();
}

// Linux XP2 RVA 0x23f14c0
const GameCore::TeamTypes Unit::GetTeam() const {
    const auto* player = Unit::GetPlayer();
    return player ? player->GetTeam() : GameCore::TeamTypes(-1);
}

// Linux XP2 RVA 0x23f1530
GameCore::Game::Instance * Unit::EditGame() { return GameCore::Context::Globals::EditGame(); }

// Linux XP2 RVA 0x23f1550
const GameCore::Game::Instance * Unit::GetGame() const { return GameCore::Context::Globals::GetGame(); }

} // namespace GameEffects::Objects

// Linux XP2 RVA 0x23f12b0
bool GameEffects::Objects::Unit::IsTemporary() const { return false; }

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23f0d20
const GameCore::Unit::Instance * Unit::GetUnit() const {
    return GameCore::Unit::CManager::GetUnit(m_Unit);
}

// Linux XP2 RVA 0x23f12e0
GameCore::Unit::Instance * Unit::EditUnit() {
    return GameCore::Unit::CManager::EditUnit(m_Unit);
}

// Linux XP2 RVA 0x23f1310
GameCore::Player::ComponentID Unit::GetUnitComponentId() const {
    return m_Unit;
}

// Linux XP2 RVA 0x23f1350
GameCore::Player::Instance * Unit::EditPlayer() {
    return GameCore::Context::Globals::GetPlayerManager().EditValidPlayer(m_Unit.GetOwner());
}

// Linux XP2 RVA 0x23f1390
const GameCore::Player::Instance * Unit::GetPlayer() const {
    return GameCore::Context::Globals::GetPlayerManager().GetValidPlayer(m_Unit.GetOwner());
}

// Linux XP2 RVA 0x23f14f0
const GameCore::Player::List * Unit::GetTeamPlayers() const {
    const auto id = Unit::GetTeam();
    return id == GameCore::TeamTypes(-1) ? nullptr : GameCore::Context::Globals::GetPlayerManager().GetTeamPlayers(id);
}

// Linux XP2 RVA 0x23f0ce0
static const GameEffects::ModifierObjectTypeId Unit_TypeId = {0xa06020a3, 0xe437, 0x4735, {0x93, 0x11, 0x43, 0xb6, 0x24, 0x33, 0xad, 0x67}};
GameEffects::ModifierObjectTypeId Unit::GetTypeId() const {
    return Unit_TypeId;
}

// Linux XP2 RVA 0x23f0dd0
IModifierObjectInterface* Unit::QueryInterface(const ModifierObjectTypeId& type, bool report) {
    if (type == IUnitInterface::GetInterfaceTypeId())
        return static_cast<IUnitInterface*>(this);
    if (type == IPlayerInterface::GetInterfaceTypeId())
        return static_cast<IPlayerInterface*>(this);
    if (type == IPlotInterface::GetInterfaceTypeId())
        return static_cast<IPlotInterface*>(this);
    if (type == ITeamInterface::GetInterfaceTypeId())
        return static_cast<ITeamInterface*>(this);
    if (type == IGameInterface::GetInterfaceTypeId())
        return static_cast<IGameInterface*>(this);
    if (report) Logging::ObjectDoesNotSupportInterface(Unit::ToString(), type);
    return nullptr;
}

// Linux XP2 RVA 0x23f1160
bool Unit::operator<(const IModifierObject& rhs) const {
    if (!(rhs.GetTypeId() == Unit::GetTypeId()))
        return rhs.GetTypeId() < Unit::GetTypeId();
    const auto& other = static_cast<const Unit&>(rhs);
    return std::tie(m_Unit, m_SubType, m_SubValue) < std::tie(other.m_Unit, other.m_SubType, other.m_SubValue);
}

// Linux XP2 RVA 0x23f1230
bool Unit::operator==(const IModifierObject& rhs) const {
    if (!(rhs.GetTypeId() == Unit::GetTypeId()))
        return false;
    const auto& other = static_cast<const Unit&>(rhs);
    return m_Unit == other.m_Unit &&
           m_SubType == other.m_SubType &&
           m_SubValue == other.m_SubValue;
}

// Linux XP2 RVA 0x23f0f20
std::string Unit::ToString() const {
    std::stringstream text;
    text << "Unit: " << m_Unit.GetID() << ", Owner: " << static_cast<int>(m_Unit.GetOwner())
         << ", SubType: " << static_cast<int>(m_SubType) << ", SubValue: " << m_SubValue;
    const auto* unit = Unit::GetUnit();
    if (unit) {
        text << ", Type: " << static_cast<int>(unit->GetType()) << " Position: " << unit->GetX() << "x" << unit->GetY();
    }
    return text.str();
}

} // namespace GameEffects::Objects
