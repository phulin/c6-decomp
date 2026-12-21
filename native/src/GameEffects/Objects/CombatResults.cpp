#include "GameEffects/Logging/Functions.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameEffects/Objects/CombatResults.hpp"
#include "GameCore/Combat/Results.hpp"
#include "GameCore/PlotCoord.hpp"
#include <sstream>
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IModifierObjectInterface.hpp"

// Linux XP2 RVA 0x2434eb0
bool GameEffects::Objects::CombatResults::IsFixedLocation() const {
    return true;
}

// Linux XP2 RVA 0x2373020
bool GameEffects::Objects::CombatResults::IsTemporary() const { return true; }

// Linux XP2 RVA 0x2373030
const GameCore::Combat::Results * GameEffects::Objects::CombatResults::GetCombatResults() const { return m_CombatResults; }

namespace GameEffects::Objects {

// Linux XP2 RVA 0x2373120
int CombatResults::GetRandomValue(int index) const {
    return static_cast<unsigned>(index) < 3 ? m_RandNumbers[index] : 100;
}

// Linux XP2 RVA 0x2372c60
GameEffects::ModifierObjectTypeId CombatResults::GetTypeId() const {
    return {0x00a1ee72, 0x82db, 0x4599, {0x89, 0x18, 0x49, 0x0b, 0x9e, 0x95, 0x2e, 0xde}};
}

// Linux XP2 RVA 0x2372df0
std::string CombatResults::ToString() const {
    std::stringstream stream;
    stream << "CombatResults";
    return stream.str();
}

// Linux XP2 RVA 0x2372d00
IModifierObjectInterface* CombatResults::QueryInterface(const ModifierObjectTypeId& type, bool report) {
    if (type == ICombatResultsInterface::GetInterfaceTypeId())
        return static_cast<ICombatResultsInterface*>(this);
    if (type == IPlotInterface::GetInterfaceTypeId())
        return static_cast<IPlotInterface*>(this);
    if (type == IRandomInterface::GetInterfaceTypeId())
        return static_cast<IRandomInterface*>(this);
    if (report) Logging::ObjectDoesNotSupportInterface(CombatResults::ToString(), type);
    return nullptr;
}

// Linux XP2 RVA 0x2372f30
bool CombatResults::operator<(const IModifierObject& rhs) const {
    if (!(rhs.GetTypeId() == CombatResults::GetTypeId()))
        return rhs.GetTypeId() < CombatResults::GetTypeId();
    return ModifierObject::GetInstanceId() < static_cast<const CombatResults&>(rhs).ModifierObject::GetInstanceId();
}

// Linux XP2 RVA 0x2372fc0
bool CombatResults::operator==(const IModifierObject& rhs) const {
    if (!(rhs.GetTypeId() == CombatResults::GetTypeId()))
        return false;
    return ModifierObject::GetInstanceId() == static_cast<const CombatResults&>(rhs).ModifierObject::GetInstanceId();
}

} // namespace GameEffects::Objects
