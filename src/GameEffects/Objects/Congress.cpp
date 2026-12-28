#include "GameEffects/Logging/Functions.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameEffects/Objects/Congress.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IModifierObjectInterface.hpp"
#include "au/GameEffects/Objects/Congress.cpp.h"

#include <sstream>

namespace GameEffects::Objects {



// Linux XP2 RVA 0x23e9d40
GameCore::Game::Instance * Congress::EditGame() { return GameCore::Context::Globals::EditGame(); }

// Linux XP2 RVA 0x23e9d60
const GameCore::Game::Instance * Congress::GetGame() const { return GameCore::Context::Globals::GetGame(); }

} // namespace GameEffects::Objects

// Linux XP2 RVA 0x23e9c90
bool GameEffects::Objects::Congress::IsTemporary() const { return false; }

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23e9a20
static const GameEffects::ModifierObjectTypeId Congress_TypeId = {0x4cc798de, 0x25c9, 0x41ea, {0x8a, 0xad, 0xaa, 0x5f, 0xc2, 0x5f, 0xdc, 0xf7}};
GameEffects::ModifierObjectTypeId Congress::GetTypeId() const {
    return Congress_TypeId;
}

// Linux XP2 RVA 0x23e9a40
std::string Congress::GetTypeName() const {
    return "LOC_MODIFIER_OBJECT_CONGRESS";
}

// Linux XP2 RVA 0x23e9a80
std::string Congress::GetName() const {
    return "World Congress";
}

// Linux XP2 RVA 0x23e9b50
std::string Congress::ToString() const {
    std::stringstream stream;
    stream << "World Congress";
    return stream.str();
}

// Linux XP2 RVA 0x23e9ac0
IModifierObjectInterface* Congress::QueryInterface(const ModifierObjectTypeId& type, bool report) {
    if (type == IGameInterface::GetInterfaceTypeId())
        return static_cast<IGameInterface*>(this);
    if (report) Logging::ObjectDoesNotSupportInterface(Congress::ToString(), type);
    return nullptr;
}

// Linux XP2 RVA 0x23e9ca0
bool Congress::operator<(const IModifierObject& rhs) const {
    if (!(rhs.GetTypeId() == Congress::GetTypeId()))
        return rhs.GetTypeId() < Congress::GetTypeId();
    return false;
}

// Linux XP2 RVA 0x23e9d10
bool Congress::operator==(const IModifierObject& rhs) const {
    return rhs.GetTypeId() == Congress::GetTypeId();
}

} // namespace GameEffects::Objects
