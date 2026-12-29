#include "Civ6/Src/GameCore/Interfaces/GameCore_Game_CapabilityTypes.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/Core/Common/Export_GameCapabilities.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Reconstruction/auto/Types/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Export_GameCapabilities.inl"

namespace GameCore::Exports {

// Linux XP2 RVA 0x293b1e0
GameCapabilities::GameCapabilities(const GameCore::Game::Capabilities::Manager * pkGameCapabilities)
    : m_pkGameCapabilities(pkGameCapabilities), m_uiRefCount(1) {}

// Linux XP2 RVA 0x293b280
void GameCapabilities::Destroy() {
    DecrementReference();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x293b1c0
void GameCapabilities::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x293b1d0
void * GameCapabilities::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x293b220
void * GameCapabilities::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IGameCapabilities1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IGameCapabilities1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x293b290
bool GameCapabilities::HasCapability(const char * pszCapability) const {
    if (m_pkGameCapabilities) return m_pkGameCapabilities->HasCapability(pszCapability);
    return false;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x293b2b0
bool GameCapabilities::HasCapability(GameCore::Game::CapabilityTypes::Types eType) const {
    if (m_pkGameCapabilities) return m_pkGameCapabilities->HasCapability(static_cast<unsigned int>(eType));
    return false;
}

} // namespace GameCore::Exports
