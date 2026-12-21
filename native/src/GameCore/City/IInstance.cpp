#include "GameCore/Map/Instance.hpp"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoArchiveClassContainer.inl"
#include "AutoVariableString.hpp"
#include "AutoVariable/Functions.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/IInstance.hpp"
#include "GameCore/City/IInitializationParameters.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/CityID.hpp"

// Linux XP2 RVA 0x288cf10
void GameCore::City::IInstance::InitializePostLoad() {
}

namespace GameCore::City {

// Linux XP2 RVA 0x288cb70
IInstance::IInstance()
    : m_syncArchive(*this, "City", AutoVariable::GetSyncManager()),
      m_id("m_id", m_syncArchive, uint(-1), false),
      m_kLocation("m_kLocation", m_syncArchive),
      m_eOwner("m_eOwner", m_syncArchive),
      m_eOriginalOwner("m_eOriginalOwner", m_syncArchive),
      m_kAttributes("m_kAttributes", m_syncArchive),
      m_kProperties("m_kProperties", m_syncArchive) {}

// Linux XP2 RVA 0x288ce40
void IInstance::Initialize(const IInitializationParameters&) {
    m_kLocation.edit().SetInvalid();
    m_kProperties.edit().Clear(nullptr);
    m_kAttributes.edit().Clear(nullptr);
}

// Linux XP2 RVA 0x1fe2720
uint IInstance::GetID() const {
    return m_id.get();
}

// Linux XP2 RVA 0x1fe2200
GameCore::Player::CityID IInstance::GetComponentID() const {
    return Player::CityID(m_eOwner.get(), m_id.get());
}

// Linux XP2 RVA 0x1fe29b0
const GameCore::PlotCoord & IInstance::GetLocation() const {
    return m_kLocation.get();
}

// Linux XP2 RVA 0x285fbf0
int IInstance::GetX() const {
    return m_kLocation.get().x;
}

// Linux XP2 RVA 0x285fc00
int IInstance::GetY() const {
    return m_kLocation.get().y;
}

// Linux XP2 RVA 0x1fe2290
GameCore::PlayerTypes IInstance::GetOwner() const {
    return m_eOwner.get();
}

// Linux XP2 RVA 0x265afd0
const Data::TypedVariantMap & IInstance::GetDynamicProperties() const {
    return m_kProperties.get();
}

// Linux XP2 RVA 0x288cdc0
// Linux XP2 RVA 0x288ce30
IInstance::~IInstance() = default;

// Linux XP2 RVA 0x288ce90
bool IInstance::IsHuman() const {
    return Player::Manager::GetInstance().GetPlayer(m_eOwner.get()).IsHuman();
}

// Linux XP2 RVA 0x288ceb0
bool IInstance::IsAI() const {
    return !Player::Manager::GetInstance().GetPlayer(m_eOwner.get()).IsHuman();
}

// Linux XP2 RVA 0x288cee0
const GameCore::Map::Plot::Instance * IInstance::GetPlot() const {
    return Map::GetInstance().GetPlot(m_kLocation.get().x, m_kLocation.get().y);
}

} // namespace GameCore::City

// Linux XP2 RVA 0x206e2c0
GameCore::PlayerTypes GameCore::City::IInstance::GetOriginalOwner() const { return m_eOriginalOwner.get(); }
