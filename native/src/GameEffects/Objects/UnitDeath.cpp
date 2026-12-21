#include "GameEffects/Logging/Functions.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameEffects/Objects/UnitDeath.hpp"
#include "GameCore/Combat/Results.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IModifierObjectInterface.hpp"

#include <sstream>

// Linux XP2 RVA 0x2373960
bool GameEffects::Objects::UnitDeath::IsFixedLocation() const {
    return true;
}

namespace GameEffects::Objects {

// Linux XP2 RVA 0x2373460
const GameCore::Game::Instance * UnitDeath::GetGame() const { return GameCore::Context::Globals::GetGame(); }

// Linux XP2 RVA 0x2373890
GameCore::Game::Instance * UnitDeath::EditGame() { return GameCore::Context::Globals::EditGame(); }

} // namespace GameEffects::Objects

// Linux XP2 RVA 0x2373880
bool GameEffects::Objects::UnitDeath::IsTemporary() const { return false; }

namespace GameEffects::Objects {

// Linux XP2 RVA 0x2373980
int UnitDeath::GetRandomValue(int index) const {
    return static_cast<unsigned>(index) < 3 ? m_RandNumbers[index] : 100;
}

// Linux XP2 RVA 0x2373490
GameEffects::ModifierObjectTypeId UnitDeath::GetTypeId() const {
    return {0x4692ad40, 0x38f9, 0x4dc0, {0x90, 0xa8, 0xbd, 0xfc, 0xc6, 0x2f, 0xd8, 0x43}};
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
