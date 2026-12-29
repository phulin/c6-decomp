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
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.parts/Vertex.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"

#include <cstdint>
#include <memory>
#include <tuple>

#include "Reconstruction/inc/GameEffects/Logging/Functions.hpp"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include <sstream>

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23e7e50
Alliance::Alliance(const GameEffects::AllianceReference& alliance) {
    if (std::get<0>(alliance) > std::get<1>(alliance)) {
        m_Alliance = std::make_tuple(std::get<1>(alliance), std::get<0>(alliance), std::get<2>(alliance));
    } else {
        m_Alliance = alliance;
    }
}

// Linux XP2 RVA 0x23e8480
GameCore::Game::Instance * Alliance::EditGame() { return GameCore::Context::Globals::EditGame(); }

// Linux XP2 RVA 0x23e84a0
const GameCore::Game::Instance * Alliance::GetGame() const { return GameCore::Context::Globals::GetGame(); }

} // namespace GameEffects::Objects

// Linux XP2 RVA 0x23e8310
bool GameEffects::Objects::Alliance::IsTemporary() const { return false; }

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23e8460
const GameEffects::AllianceReference Alliance::GetAlliance() const {
    return m_Alliance;
}

// Linux XP2 RVA 0x23e7f40
std::string Alliance::GetTypeName() const {
    return "LOC_MODIFIER_OBJECT_ALLIANCE";
}

// Linux XP2 RVA 0x23e7f80
std::string Alliance::GetName() const {
    const auto* first = GameCore::Context::Globals::GetPlayerManager().GetValidPlayer(std::get<0>(m_Alliance));
    const auto* second = GameCore::Context::Globals::GetPlayerManager().GetValidPlayer(std::get<1>(m_Alliance));
    if (first && second)
        return std::string(first->GetName()) + ", " + second->GetName();
    return "Unknown Alliance";
}

// Linux XP2 RVA 0x23e7f20
static const GameEffects::ModifierObjectTypeId Alliance_TypeId = {0x691227ab, 0x7c56, 0x4bd9, {0xb1, 0x0a, 0x72, 0x9d, 0x2b, 0x75, 0x66, 0x9d}};
GameEffects::ModifierObjectTypeId Alliance::GetTypeId() const {
    return Alliance_TypeId;
}

// Linux XP2 RVA 0x23e80e0
IModifierObjectInterface* Alliance::QueryInterface(const ModifierObjectTypeId& type, bool report) {
    if (type == IAllianceInterface::GetInterfaceTypeId())
        return static_cast<IAllianceInterface*>(this);
    if (type == IGameInterface::GetInterfaceTypeId())
        return static_cast<IGameInterface*>(this);
    if (report) Logging::ObjectDoesNotSupportInterface(Alliance::ToString(), type);
    return nullptr;
}

// Linux XP2 RVA 0x23e8320
bool Alliance::operator<(const IModifierObject& rhs) const {
    if (!(rhs.GetTypeId() == Alliance::GetTypeId()))
        return rhs.GetTypeId() < Alliance::GetTypeId();
    const auto& other = static_cast<const Alliance&>(rhs);
    return m_Alliance < other.m_Alliance;
}

// Linux XP2 RVA 0x23e83e0
bool Alliance::operator==(const IModifierObject& rhs) const {
    if (!(rhs.GetTypeId() == Alliance::GetTypeId()))
        return false;
    const auto& other = static_cast<const Alliance&>(rhs);
    return m_Alliance == other.m_Alliance;
}

// Linux XP2 RVA 0x23e81a0
std::string Alliance::ToString() const {
    std::stringstream text;
    text << "Alliance between: " << static_cast<int>(std::get<0>(m_Alliance)) << " and "
         << static_cast<int>(std::get<1>(m_Alliance));
    return text.str();
}

} // namespace GameEffects::Objects

static unsigned int Serialization_Alliance_CurrentVersion = 1;

namespace Serialization {

// Linux XP2 RVA 0x23e84c0
OStream& operator<<(OStream& saveTo,
                    const std::shared_ptr<GameEffects::Objects::Alliance>& readFrom) {
    saveTo << Serialization_Alliance_CurrentVersion;
    const auto alliance = readFrom->GameEffects::Objects::Alliance::GetAlliance();
    saveTo << std::get<0>(alliance);
    saveTo << std::get<1>(alliance);
    saveTo << std::get<2>(alliance);
    return saveTo;
}

// Linux XP2 RVA 0x23e8520
IStream& operator>>(IStream& loadFrom,
                    std::shared_ptr<GameEffects::Objects::Alliance>& writeTo) {
    unsigned int version = 0;
    loadFrom >> version;
    (void)version;

    GameCore::PlayerTypes first = static_cast<GameCore::PlayerTypes>(-1);
    GameCore::PlayerTypes second = static_cast<GameCore::PlayerTypes>(-1);
    GameCore::AllianceTypes type = static_cast<GameCore::AllianceTypes>(-1);
    loadFrom >> first;
    loadFrom >> second;
    loadFrom >> type;
    const GameEffects::AllianceReference reference{first, second, type};
    writeTo = std::static_pointer_cast<GameEffects::Objects::Alliance>(
        GameEffects::MakeObject(reference));
    return loadFrom;
}

} // namespace Serialization
