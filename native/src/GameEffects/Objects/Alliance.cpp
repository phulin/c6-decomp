#include "GameEffects/Logging/Functions.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameEffects/Objects/Alliance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IModifierObjectInterface.hpp"

namespace GameEffects::Objects {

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

// Linux XP2 RVA 0x23e7f20
GameEffects::ModifierObjectTypeId Alliance::GetTypeId() const {
    return {0x691227ab, 0x7c56, 0x4bd9, {0xb1, 0x0a, 0x72, 0x9d, 0x2b, 0x75, 0x66, 0x9d}};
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

} // namespace GameEffects::Objects
