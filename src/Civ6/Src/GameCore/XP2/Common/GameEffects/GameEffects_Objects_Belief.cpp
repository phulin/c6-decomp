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

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Belief.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"

#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerHasImprovement.h"

#include <sstream>

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23e8620
Belief::Belief(const GameEffects::BeliefReference& belief) : m_Belief(belief) {}

// Linux XP2 RVA 0x23e86b0
Belief::~Belief() {}

// Linux XP2 RVA 0x23e86d0
static const GameEffects::ModifierObjectTypeId Belief_TypeId = {0x0983574e, 0xc3b5, 0x4345, {0xbf, 0x5a, 0x9f, 0x74, 0x84, 0x5b, 0x66, 0x97}};

// Linux XP2 RVA 0x23e86f0
std::string Belief::GetTypeName() const {
    return "LOC_MODIFIER_OBJECT_BELIEF";
}

// Linux XP2 RVA 0x23e8730
std::string Belief::GetName() const {
    const auto& definitions = GameCore::Definitions::GetBeliefDefinitions();
    const auto* definition = definitions.At(
        static_cast<uint32_t>(std::get<0>(m_Belief)));
    if (definition) return definition->GetName();
    return "Unknown Belief";
}

GameEffects::ModifierObjectTypeId Belief::GetTypeId() const {
    return Belief_TypeId;
}

// Linux XP2 RVA 0x23e87b0
IModifierObjectInterface* Belief::QueryInterface(const ModifierObjectTypeId& type, bool report) {
    if (type == IBeliefInterface::GetInterfaceTypeId())
        return static_cast<IBeliefInterface*>(this);
    if (type == IReligionInterface::GetInterfaceTypeId())
        return static_cast<IReligionInterface*>(this);
    if (type == IGameInterface::GetInterfaceTypeId())
        return static_cast<IGameInterface*>(this);
    if (report) Logging::ObjectDoesNotSupportInterface(Belief::ToString(), type);
    return nullptr;
}

// Linux XP2 RVA 0x23e88a0
std::string Belief::ToString() const {
    const auto founder = std::get<1>(m_Belief);
    std::stringstream text;
    text << "Belief: " << static_cast<int>(std::get<0>(m_Belief)) << ", Player: " << static_cast<int>(std::get<0>(founder))
         << ", Religion: " << static_cast<int>(std::get<1>(founder));
    return text.str();
}

} // namespace GameEffects::Objects

// Linux XP2 RVA 0x23e8a30
bool GameEffects::Objects::Belief::IsTemporary() const { return false; }

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23e8a40
bool Belief::operator<(const IModifierObject& rhs) const {
    if (!(rhs.GetTypeId() == Belief::GetTypeId()))
        return rhs.GetTypeId() < Belief::GetTypeId();
    const auto& other = static_cast<const Belief&>(rhs);
    return m_Belief < other.m_Belief;
}

// Linux XP2 RVA 0x23e8b00
bool Belief::operator==(const IModifierObject& rhs) const {
    if (!(rhs.GetTypeId() == Belief::GetTypeId()))
        return false;
    const auto& other = static_cast<const Belief&>(rhs);
    return m_Belief == other.m_Belief;
}

// Linux XP2 RVA 0x23e8b80
const GameEffects::BeliefReference Belief::GetBelief() const {
    return m_Belief;
}

// Linux XP2 RVA 0x23e8ba0
const GameEffects::ReligionReference Belief::GetReligion() const {
    return std::get<1>(m_Belief);
}

// Linux XP2 RVA 0x23e8bc0
GameCore::Game::Instance * Belief::EditGame() { return GameCore::Context::Globals::EditGame(); }

// Linux XP2 RVA 0x23e8be0
const GameCore::Game::Instance * Belief::GetGame() const { return GameCore::Context::Globals::GetGame(); }

} // namespace GameEffects::Objects

static unsigned int Serialization_CurrentVersion = 1;

namespace Serialization {

// Linux XP2 RVA 0x23e8c00
OStream& operator<<(OStream& saveTo,
                    const std::shared_ptr<GameEffects::Objects::Belief>& readFrom) {
    saveTo << Serialization_CurrentVersion;
    const auto* object = readFrom.get();
    const auto belief = object->GameEffects::Objects::Belief::GetBelief();
    const auto religion = object->GameEffects::Objects::Belief::GetReligion();
    saveTo << std::get<0>(belief);
    saveTo << std::get<0>(religion);
    saveTo << std::get<1>(religion);
    return saveTo;
}

// Linux XP2 RVA 0x23e8c70
IStream& operator>>(IStream& loadFrom,
                    std::shared_ptr<GameEffects::Objects::Belief>& writeTo) {
    unsigned int version = 0;
    loadFrom >> version;
    (void)version;

    GameCore::BeliefTypes eBelief = static_cast<GameCore::BeliefTypes>(-1);
    GameCore::PlayerTypes ePlayer = static_cast<GameCore::PlayerTypes>(-1);
    GameCore::ReligionTypes eReligion = static_cast<GameCore::ReligionTypes>(-1);
    loadFrom >> eBelief;
    loadFrom >> ePlayer;
    loadFrom >> eReligion;
    const GameEffects::ReligionReference religion{ePlayer, eReligion};
    const GameEffects::BeliefReference belief{eBelief, religion};
    writeTo = std::static_pointer_cast<GameEffects::Objects::Belief>(
        GameEffects::MakeObject(belief));
    return loadFrom;
}

} // namespace Serialization
