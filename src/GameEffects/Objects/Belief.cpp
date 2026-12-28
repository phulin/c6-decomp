#include "GameEffects/Logging/Functions.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameEffects/Objects/Belief.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IModifierObjectInterface.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/Requirements/PlayerHasImprovement.hpp"
#include "au/GameEffects/Objects/Belief.cpp.h"
#include <sstream>

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23e8620
Belief::Belief(const GameEffects::BeliefReference& belief) : m_Belief(belief) {}

// Linux XP2 RVA 0x23e86f0
std::string Belief::GetTypeName() const {
    return "LOC_MODIFIER_OBJECT_BELIEF";
}

// Linux XP2 RVA 0x23e8730
std::string Belief::GetName() const {
    const auto* definition = GameCore::Definitions::GetBeliefDefinitions().At(
        static_cast<uint32_t>(std::get<0>(m_Belief)));
    if (definition) return definition->GetName();
    return "Unknown Belief";
}

// Linux XP2 RVA 0x23e8bc0
GameCore::Game::Instance * Belief::EditGame() { return GameCore::Context::Globals::EditGame(); }

// Linux XP2 RVA 0x23e8be0
const GameCore::Game::Instance * Belief::GetGame() const { return GameCore::Context::Globals::GetGame(); }

} // namespace GameEffects::Objects

// Linux XP2 RVA 0x23e8a30
bool GameEffects::Objects::Belief::IsTemporary() const { return false; }

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23e8b80
const GameEffects::BeliefReference Belief::GetBelief() const {
    return m_Belief;
}

// Linux XP2 RVA 0x23e8ba0
const GameEffects::ReligionReference Belief::GetReligion() const {
    return std::get<1>(m_Belief);
}

// Linux XP2 RVA 0x23e86d0
static const GameEffects::ModifierObjectTypeId Belief_TypeId = {0x0983574e, 0xc3b5, 0x4345, {0xbf, 0x5a, 0x9f, 0x74, 0x84, 0x5b, 0x66, 0x97}};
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


// Linux XP2 RVA 0x23e88a0
std::string Belief::ToString() const {
    const auto founder = std::get<1>(m_Belief);
    std::stringstream text;
    text << "Belief: " << static_cast<int>(std::get<0>(m_Belief)) << ", Player: " << static_cast<int>(std::get<0>(founder))
         << ", Religion: " << static_cast<int>(std::get<1>(founder));
    return text.str();
}

} // namespace GameEffects::Objects
