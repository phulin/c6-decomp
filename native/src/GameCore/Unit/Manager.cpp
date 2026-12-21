#include "FixedPointT.inl"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include <limits>
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Player/Formations.hpp"
#include "FAutoArchive.hpp"
#include "FAutoArchiveHeader.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/InitializationParameters.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/MovementNodeArray.hpp"
#include "GameCore/Unit/MovementObstacles.hpp"
#include "Serialization/IStream.hpp"

// Linux XP2 RVA 0x26aee70
void GameCore::Unit::Manager::Uninitialize() {
}

namespace GameCore::Unit {

// Linux XP2 RVA 0x26aee10
Manager::Manager() = default;

// Linux XP2 RVA 0x26aee60
void Manager::Initialize(Game::IInstance* pkParent) {
    m_pkParent = pkParent;
}

// Linux XP2 RVA 0x26aeff0
bool Manager::Kill(Instance* pkUnit, bool bDelayDeletion, PlayerTypes eKillingPlayer) {
    return DestroyUnit(pkUnit, bDelayDeletion);
}

// Linux XP2 RVA 0x26af880
void Manager::ChangeMovesRemaining(Instance* pkUnit, int iMovesDelta) {
    pkUnit->ChangeMovesRemaining(FixedPoint(iMovesDelta));
}

// Linux XP2 RVA 0x26af8b0
void Manager::FinishMoves(Instance* pkUnit) {
    pkUnit->FinishMoves();
}

// Linux XP2 RVA 0x26aece0
const Manager& Manager::Get() {
    return *static_cast<const Manager*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x26aed00
Manager& Manager::Edit() {
    return *static_cast<Manager*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x26aed20
void Manager::RegisterComponent(const char* pszComponentID, Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x26aeda0
Manager* Manager::CreateComponent() {
    return new Manager();
}

// Linux XP2 RVA 0x26aee80
void Manager::Reset() {
    auto* parent = m_pkParent;
    Uninitialize();
    Initialize(parent);
}

// Linux XP2 RVA 0x26aee30
// Linux XP2 RVA 0x26aee40
Manager::~Manager() = default;

// Linux XP2 RVA 0x26afd90
FAutoArchive* Manager::CreateUnit(FAutoArchiveHeader& archiveHeader, ::Serialization::IStream& archiveData) {
    const Player::ComponentID id(archiveHeader.GetID());
    auto* unit = Context::Globals::EditPlayer(id.GetPlayer()).EditUnits().CreateAt(id.GetID());
    if (!unit) return nullptr;
    unit->GetAutoArchive().load(archiveData);
    unit->PostAutoArchiveCreate();
    unit->RestoreVisualState();
    return &unit->GetAutoArchive();
}

// Linux XP2 RVA 0x26afe20
bool Manager::DestroyUnit(FAutoArchiveHeader& destroyArchive) {
    const Player::ComponentID id(destroyArchive.GetID());
    auto* unit = Edit().EditUnit(id);
    if (!unit) return false;
    Edit().Kill(unit, false, PlayerTypes::NO_PLAYER);
    return true;
}

// Linux XP2 RVA 0x26afe80
FAutoArchive* Manager::CreateFormation(FAutoArchiveHeader& archiveHeader, ::Serialization::IStream& archiveData) {
    const Player::ComponentID id(archiveHeader.GetID());
    auto* formation = Context::Globals::EditPlayer(id.GetPlayer()).EditFormations().CreateAt(id.GetID());
    if (!formation) return nullptr;
    formation->GetAutoArchive().load(archiveData);
    formation->PostAutoArchiveCreate();
    return &formation->GetAutoArchive();
}

// Linux XP2 RVA 0x26aff10
bool Manager::DestroyFormation(FAutoArchiveHeader& destroyArchive) {
    const Player::ComponentID id(destroyArchive.GetID());
    auto& formations = Context::Globals::EditPlayer(id.GetPlayer()).EditFormations();
    auto* formation = formations.Find(id.GetID());
    if (!formation) return false;
    formations.Destroy(formation);
    return true;
}

// Linux XP2 RVA 0x26afa70
const EraTypes Manager::GetEra(Definition::UnitReference pUnitInfo) const {
    auto result = EraTypes::NO_ERA;
    if (!pUnitInfo) return result;
    if (Context::Globals::GetContext()) {
        const auto& eras = Definitions::GetEraDefinitions();
        const auto start = Context::Globals::GetContext()->GetConfiguration().GetStartEra();
        // XP2 uses chronology for the fallback and collection indices for prerequisites.
        result = static_cast<EraTypes>(eras.Find(static_cast<uint>(start))->GetChronologyIndex());
    }
    int chronology = std::numeric_limits<int>::min();
    if (const auto* tech = pUnitInfo->GetPrereqTechReference()) {
        const auto* era = tech->GetEraReference();
        if (era && era->GetChronologyIndex() > chronology) {
            chronology = era->GetChronologyIndex();
            result = static_cast<EraTypes>(era->GetCollectionIndex());
        }
    }
    if (const auto* civic = pUnitInfo->GetPrereqCivicReference()) {
        const auto* era = civic->GetEraReference();
        if (era && era->GetChronologyIndex() > chronology) {
            chronology = era->GetChronologyIndex();
            result = static_cast<EraTypes>(era->GetCollectionIndex());
        }
    }
    return result;
}

} // namespace GameCore::Unit
