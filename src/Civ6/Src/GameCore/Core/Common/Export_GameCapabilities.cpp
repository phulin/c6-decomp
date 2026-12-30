#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Game_CapabilityTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/Core/Common/Export_GameCapabilities.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x293b1e0
GameCapabilities::GameCapabilities(const GameCore::Game::Capabilities::Manager * pkGameCapabilities)
    : m_pkGameCapabilities(pkGameCapabilities), m_uiRefCount(1) {}

// Linux XP2 RVA 0x293b280
void GameCapabilities::Destroy() {
    DecrementReference();
}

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

// Linux XP2 RVA 0x293b290
bool GameCapabilities::HasCapability(const char * pszCapability) const {
    if (m_pkGameCapabilities) return m_pkGameCapabilities->HasCapability(pszCapability);
    return false;
}

// Linux XP2 RVA 0x293b2b0
bool GameCapabilities::HasCapability(GameCore::Game::CapabilityTypes::Types eType) const {
    if (m_pkGameCapabilities) return m_pkGameCapabilities->HasCapability(static_cast<unsigned int>(eType));
    return false;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

GameCapabilities::~GameCapabilities() = default;

} // namespace GameCore::Exports
