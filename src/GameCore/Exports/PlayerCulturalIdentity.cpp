#include "auto/GameCore/Exports/PlayerCulturalIdentity.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Functions.hpp"
#include "auto/GameCore/Player/Cities.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/InstanceID.inl"
#include "GameCore/City/Instance.inl"
#include "auto/GameCore/City/CulturalIdentity.inl"
#include "auto/Types/Functions.inl"
#include "auto/GameCore/Interfaces/ICvUnknown.inl"
#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Interfaces/IPlayerCulturalIdentity1.hpp"
#include "GameCore/Exports/PlayerCulturalIdentity.hpp"

namespace GameCore::Exports {

} // namespace GameCore::Exports

namespace GameCore::Exports {

} // namespace GameCore::Exports

namespace GameCore::Exports {

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8d890
void PlayerCulturalIdentity::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c8d830
void * PlayerCulturalIdentity::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == GameCore::Interfaces::ICvUnknown::GetInterfaceId() || guidInterface == GameCore::Interfaces::IPlayerCulturalIdentity1::GetInterfaceId()) {
        IncrementReference();
        return this;
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c8e1b0
unsigned int PlayerCulturalIdentity::IncrementReference() {
    m_uiRefCount = m_uiRefCount + 1;
    return m_uiRefCount + 1;
}

} // namespace GameCore::Exports
