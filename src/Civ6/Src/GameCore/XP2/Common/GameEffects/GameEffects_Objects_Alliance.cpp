#include "Reconstruction/inc/GameEffects/Logging/Functions.hpp"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Alliance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "au/GameEffects/Objects/Alliance.cpp.h"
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
