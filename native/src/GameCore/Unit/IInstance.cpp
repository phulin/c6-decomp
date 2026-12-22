#include "FAutoVariableAccess.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoArchiveClassContainer.inl"
#include "AutoVariableString.hpp"
#include "AutoVariable/Functions.hpp"
#include "GameCore/Unit/IInstance.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Cache/Map/Functions.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Cache/Map/UnitContainer.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/LayeredPlotCoord.hpp"

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c1c180
IInstance::IInstance()
    : m_syncArchive(*this, "Unit", AutoVariable::GetSyncManager()),
      m_kDefinitionRef(nullptr),
      m_id("m_id", m_syncArchive, uint(-1), false),
      m_eTypeIndex("m_eTypeIndex", m_syncArchive),
      m_eAIType("m_eAIType", m_syncArchive),
      m_kLocation("m_kLocation", m_syncArchive),
      m_eFacingDirection("m_eFacingDirection", m_syncArchive),
      m_eOwner("m_eOwner", m_syncArchive),
      m_eOriginalOwner("m_eOriginalOwner", m_syncArchive),
      m_kAttributes("m_kAttributes", m_syncArchive),
      m_kProperties("m_kProperties", m_syncArchive),
      m_bProcessedTurn("m_bProcessedTurn", m_syncArchive) {}

// Linux XP2 RVA 0x1fe4de0
UnitAITypes IInstance::GetAIType() const {
    return m_eAIType.get();
}

// Linux XP2 RVA 0x1fe4ef0
UnitTypes IInstance::GetType() const {
    return m_eTypeIndex.get();
}

// Linux XP2 RVA 0x2004620
const PlotCoord& IInstance::GetLocation() const {
    return m_kLocation.get();
}

// Linux XP2 RVA 0x2004670
PlayerTypes IInstance::GetOwner() const {
    return m_eOwner.get();
}

// Linux XP2 RVA 0x2021490
uint IInstance::GetID() const {
    return m_id.get();
}

// Linux XP2 RVA 0x20214c0
bool IInstance::HasProcessedTurn() const {
    return m_bProcessedTurn.get();
}

// Linux XP2 RVA 0x2421a00
const ::Data::TypedVariantMap& IInstance::GetDynamicProperties() const {
    return m_kProperties.get();
}

// Linux XP2 RVA 0x20037c0
Definition::UnitReference IInstance::GetDefinition() const {
    return m_kDefinitionRef;
}

// Linux XP2 RVA 0x213cd10
int IInstance::GetX() const {
    return m_kLocation.get().x;
}

// Linux XP2 RVA 0x213cd20
int IInstance::GetY() const {
    return m_kLocation.get().y;
}

// Linux XP2 RVA 0x21a3c40
LayeredPlotCoord IInstance::GetLayeredLocation() const {
    return LayeredPlotCoord(m_kLocation.get(), GetLocationLayer());
}

// Linux XP2 RVA 0x2c1c740
bool IInstance::IsHuman() const {
    return Player::Manager::GetInstance().GetPlayer(m_eOwner.get()).IsHuman();
}

// Linux XP2 RVA 0x2c1c760
bool IInstance::IsAI() const {
    return !Player::Manager::GetInstance().GetPlayer(m_eOwner.get()).IsHuman();
}

// Linux XP2 RVA 0x2c1c820
const Map::Plot::Instance* IInstance::GetPlot() const {
    return Map::GetInstance().GetPlot(m_kLocation.get().x, m_kLocation.get().y);
}

// Linux XP2 RVA 0x2c1c850
void IInstance::InitializePostLoad() {
    InitializeDefinition(m_eTypeIndex.get());
}

// Linux XP2 RVA 0x2c1c6e0
void IInstance::InitializeDefinition(UnitTypes eUnitType) {
    const auto definition = Definitions::GetUnitDefinitions().Find(static_cast<uint>(eUnitType));
    uint collectionIndex;
    if (definition) {
        m_kDefinitionRef = definition;
        collectionIndex = definition->GetCollectionIndex();
    } else {
        m_kDefinitionRef = nullptr;
        collectionIndex = uint(-1);
    }
    m_eTypeIndex.edit() = static_cast<UnitTypes>(collectionIndex);
}

// Linux XP2 RVA 0x2c1c640
bool IInstance::Initialize(UnitTypes eUnitType) {
    m_kLocation.edit().SetInvalid();
    m_eFacingDirection.edit() = DirectionTypes::NO_DIRECTION;
    m_eAIType.edit() = UnitAITypes::NO_UNIT_AI;
    m_bProcessedTurn.edit() = false;
    m_kProperties.edit().Clear(nullptr);
    m_kAttributes.edit().Clear(nullptr);
    InitializeDefinition(eUnitType);
    return m_kDefinitionRef != nullptr;
}

// Linux XP2 RVA 0x2c1c590
// Linux XP2 RVA 0x2c1c630
IInstance::~IInstance() = default;

// Linux XP2 RVA 0x2c1c790
uint IInstance::GetLocationLayer() const {
    const auto location = GetLocation();
    if (!location.IsValid()) return ~0u;
    const Map::IInstance& map = IsKindOf(0) ? static_cast<const Map::IInstance&>(Map::GetInstance())
                                           : static_cast<const Map::IInstance&>(Cache::Map::GetInstance());
    return map.GetUnits().GetUnitLayerID(GetComponentID(), location.x, location.y);
}

} // namespace GameCore::Unit

// Linux XP2 RVA 0x26b0c20
GameCore::PlayerTypes GameCore::Unit::IInstance::GetOriginalOwner() const { return m_eOriginalOwner.get(); }

namespace GameCore::Unit {

// Linux XP2 RVA 0x20e82e0
GameCore::Player::UnitID IInstance::GetComponentID() const {
    return Player::UnitID(m_eOwner.get(), m_id.get());
}

} // namespace GameCore::Unit
