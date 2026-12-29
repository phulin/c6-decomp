#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Formation/Instance.cpp.h"

namespace Serialization {

static const int CurrentVersion_Formation_Instance = 1;

// Linux XP2 RVA 0x293b440
OStream& operator<<(OStream& stream, const GameCore::Formation::Instance& value) {
    stream << CurrentVersion_Formation_Instance;
    stream << value.m_id;
    stream << value.m_kLocation;
    stream << value.m_eOwner;
    stream << value.m_xMovesRemaining;
    EnumToStream(stream, value.m_eDomain);
    stream << value.m_bIsEmbarked;
    stream << value.m_bCanEmbark;
    stream << value.m_bCanAttack;
    stream << value.m_bIsRangedCombat;
    stream << value.m_bCanCapture;
    stream << value.m_bHasMoved;
    stream << value.m_bHasMovedIntoZOC;
    stream << value.m_bIgnoresZOC;
    stream << value.m_kLastPath;
    stream << value.m_kLastPathCacheLocation;
    stream << value.m_kUnitIDList;
    return stream;
}

// Linux XP2 RVA 0x293b560
IStream& operator>>(IStream& loadFrom, GameCore::Formation::Instance& writeTo) {
    int version;
    loadFrom >> version;
    loadFrom >> writeTo.m_id;
    loadFrom >> writeTo.m_kLocation;
    loadFrom >> writeTo.m_eOwner;
    loadFrom >> writeTo.m_xMovesRemaining;
    EnumFromStream(loadFrom, writeTo.m_eDomain.edit());
    loadFrom >> writeTo.m_bIsEmbarked;
    loadFrom >> writeTo.m_bCanEmbark;
    loadFrom >> writeTo.m_bCanAttack;
    loadFrom >> writeTo.m_bIsRangedCombat;
    loadFrom >> writeTo.m_bCanCapture;
    loadFrom >> writeTo.m_bHasMoved;
    loadFrom >> writeTo.m_bHasMovedIntoZOC;
    loadFrom >> writeTo.m_bIgnoresZOC;
    loadFrom >> writeTo.m_kLastPath;
    loadFrom >> writeTo.m_kLastPathCacheLocation;
    loadFrom >> writeTo.m_kUnitIDList;
    writeTo.m_bEvaluatingOperation = false;
    writeTo.m_pPlayer = writeTo.m_eOwner != GameCore::PlayerTypes(-1)
        ? &GameCore::Context::Globals::GetPlayer(writeTo.m_eOwner.get())
        : nullptr;
    writeTo.m_syncArchive.SetID(writeTo.GetComponentID().GetBits());
    return loadFrom;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/IgnoreRivers.inl"
#include "Reconstruction/inc/c6elems.hpp"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.parts/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Reconstruction/src/GameCore/InvalidID.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Formations.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/MovementModifiers.hpp"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/FormationAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Validation.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "au/GameCore/Formation/Instance.cpp.h"

namespace GameCore::Formation {

template<class T, class... Args>
T GetFormationsMoves(const GameCore::Player::Units & kUnits, const UnitIDList & kUnitIDList,
                     T (GameCore::Unit::Instance::*query)(Args...) const, Args... args) {
    T minimum(9001);
    T escort(0);
    for (const auto id : kUnitIDList) {
        auto * pkUnit = kUnits.Find(id);
        if (!pkUnit) continue;
        const T moves = (pkUnit->*query)(args...);
        if (moves < minimum) minimum = moves;
        if (pkUnit->GetMovementModifiers().HasEscortMobility() && moves > escort) escort = moves;
    }
    return minimum > escort ? minimum : escort;
}

// Linux XP2 RVA 0x293b6f0
Instance::Instance()
    : m_syncArchive(*this, AutoVariableString("Formation"), AutoVariable::GetSyncManager()),
      m_id(AutoVariableString("m_id"), m_syncArchive, GameCore::INVALID_ID, false),
      m_kLocation(AutoVariableString("m_kLocation"), m_syncArchive),
      m_eOwner(AutoVariableString("m_eOwner"), m_syncArchive),
      m_xMovesRemaining(AutoVariableString("m_xMovesRemaining"), m_syncArchive),
      m_eDomain(AutoVariableString("m_eDomain"), m_syncArchive),
      m_bIsEmbarked(AutoVariableString("m_bIsEmbarked"), m_syncArchive, false, false),
      m_bCanEmbark(AutoVariableString("m_bCanEmbark"), m_syncArchive, false, false),
      m_bCanAttack(AutoVariableString("m_bCanAttack"), m_syncArchive, false, false),
      m_bIsRangedCombat(AutoVariableString("m_bIsRangedCombat"), m_syncArchive),
      m_bCanCapture(AutoVariableString("m_bCanCapture"), m_syncArchive),
      m_bHasMoved(AutoVariableString("m_bHasMoved"), m_syncArchive),
      m_bHasMovedIntoZOC(AutoVariableString("m_bHasMovedIntoZOC"), m_syncArchive, false, true),
      m_bIgnoresZOC(AutoVariableString("m_bIgnoresZOC"), m_syncArchive, false, true),
      m_bEvaluatingOperation(AutoVariableString("m_bEvaluatingOperation"), m_syncArchive, false, true),
      m_kLastPath(AutoVariableString("m_kLastPath"), m_syncArchive, true),
      m_kLastPathCacheLocation(AutoVariableString("m_kLastPathCacheLocation"), m_syncArchive),
      m_kUnitIDList(AutoVariableString("m_kUnitIDList"), m_syncArchive) {
    m_syncArchive.getHeader().SetPriority(0);
}

// Linux XP2 RVA 0x293bdf0
Instance::~Instance() {
    auto it = m_kUnitIDList.edit().begin();
    const auto end = m_kUnitIDList.edit().end();
    while (it != end) {
        auto* pkUnit = m_pPlayer->GetUnits().Find(*it);
        if (pkUnit) pkUnit->SetFormation(nullptr);
        ++it;
    }
}

// Linux XP2 RVA 0x293c040
void Instance::Initialize(GameCore::Player::Instance * pPlayer) {
    m_pPlayer = pPlayer;
    m_kLocation.edit().SetInvalid();
    m_kUnitIDList.edit().clear();
    m_bIsEmbarked = false;
    m_bCanEmbark = false;
    m_bCanAttack = false;
    m_bHasMoved = false;
    m_bHasMovedIntoZOC = false;
    m_bEvaluatingOperation = false;
    m_eOwner = m_pPlayer->GetID();
    m_xMovesRemaining = GameCore::FixedPoint(0);
}

// Linux XP2 RVA 0x293c150
bool Instance::CanAddUnit(GameCore::IDType iUnitID) const {
    return CanAddUnit(m_pPlayer->GetUnits().Find(iUnitID));
}

// Linux XP2 RVA 0x293c180
bool Instance::CanAddUnit(const GameCore::Unit::Instance * pNewUnit) const {
    if (!pNewUnit) return false;
    const auto & kUnitIDList = m_kUnitIDList.get();
    if (!kUnitIDList.size()) return true;

    auto it = kUnitIDList.begin();
    auto * pCurrentUnit = m_pPlayer->GetUnits().Find(*it);
    if (pNewUnit->GetDomain() == GameCore::DomainTypes::DOMAIN_AIR || pNewUnit->IsDelayedDeath() || pNewUnit->IsDead() ) return false;
    if (pNewUnit->GetLocation() != pCurrentUnit->GetLocation()) return false;
    if (pNewUnit->GetDefinition()->IsMakeTradeRoute()) return false;
    if (pNewUnit->GetDefinition()->IsSpy()) return false;

    auto eCurrentUnitFormationClass = pCurrentUnit->GetFormationClass();
    auto eNewUnitFormationClass = pNewUnit->GetFormationClass();
    bool bNewUnitIsSupport = eNewUnitFormationClass == FormationClassTypes::FORMATION_CLASS_SUPPORT;
    bool bNewUnitIsCivilian = eNewUnitFormationClass == FormationClassTypes::FORMATION_CLASS_CIVILIAN;
    if (kUnitIDList.size() == 1 &&
        ((bNewUnitIsCivilian && eCurrentUnitFormationClass == FormationClassTypes::FORMATION_CLASS_SUPPORT) ||
         (bNewUnitIsSupport && eCurrentUnitFormationClass == FormationClassTypes::FORMATION_CLASS_CIVILIAN)))
        return false;

    GameCore::Unit::ConstInstanceArray kOtherFormationUnits;
    const auto * pkCurrentFormation = pNewUnit->GetFormation();
    if (pkCurrentFormation) {
        pkCurrentFormation->GetUnits(&kOtherFormationUnits);
        for (; it != kUnitIDList.end(); ++it) {
            if (*it == pNewUnit->GetID()) return false;
            pCurrentUnit = m_pPlayer->GetUnits().Find(*it);
            eCurrentUnitFormationClass = pCurrentUnit->GetFormationClass();
            if (kOtherFormationUnits.size() > 0) {
                for (const auto* const pkOtherUnit : kOtherFormationUnits) {
                    eNewUnitFormationClass = pkOtherUnit->GetFormationClass();
                    if (eNewUnitFormationClass == FormationClassTypes::FORMATION_CLASS_AIR ||
                        eCurrentUnitFormationClass == FormationClassTypes::FORMATION_CLASS_AIR ||
                        eNewUnitFormationClass == eCurrentUnitFormationClass) return false;
                }
            }
        }
    }
    return true;
}

// Linux XP2 RVA 0x293c3b0
uint Instance::GetUnits(GameCore::Unit::ConstInstanceArray * pkDest) const {
    pkDest->clear();
    const GameCore::Player::Units & kUnits = m_pPlayer->GetUnits();
    for (auto it = m_kUnitIDList.get().begin(); it != m_kUnitIDList.get().end(); ++it) {
        const auto * pkUnit = kUnits.Find(*it);
        if (pkUnit) pkDest->push_back(pkUnit);
    }
    return pkDest->size();
}

// Linux XP2 RVA 0x293c450
void Instance::AddUnit(GameCore::IDType iUnitID) {
    if (!CanAddUnit(iUnitID)) return;
    m_kUnitIDList.edit().push_back(iUnitID);
    auto * pJoinUnit = m_pPlayer->GetUnits().Find(iUnitID);
    if (!pJoinUnit) return;
    if (auto * pPrevFormation = pJoinUnit->EditFormation()) {
        pPrevFormation->RemoveUnit(pJoinUnit->GetID());
        if (!pPrevFormation->GetUnitCount()) m_pPlayer->EditFormations().Destroy(pPrevFormation);
    }
    pJoinUnit->SetFormation(this);
    UpdateAttributes();
    const uint nUnitCount = GetUnitCount();
    if (nUnitCount <= 1) return;
    auto * pGame = GameCore::Context::Globals::GetGame();
    auto & formationChangedEvent = pGame->GetSignals().OnUnitFormationChanged;
    formationChangedEvent.Dispatch(pJoinUnit);
    const auto * pUnit = nUnitCount == 2 ? m_pPlayer->GetUnits().Find(GetUnitID(0)) : nullptr;
    GameCore::Reporting::Event::Send(0x7222312b, pJoinUnit->GetComponentID(),
        pUnit ? pUnit->GetComponentID() : GameCore::Player::UnitID());
}

// Linux XP2 RVA 0x293c5c0
void Instance::RemoveUnit(GameCore::IDType iUnitID) {
    auto iter = m_kUnitIDList.edit().begin();
    const auto end = m_kUnitIDList.edit().end();
    UnitIDList formationUnitList;
    for (; iter != end; ++iter) {
        formationUnitList.push_back(*iter);
        if (*iter != iUnitID) continue;
        auto * pUnit = m_pPlayer->GetUnits().Find(iUnitID);
        if (pUnit) pUnit->SetFormation(nullptr);
        m_kUnitIDList.edit().erase(iter);
        UpdateAttributes();
        const uint nUnitCount = GetUnitCount();
        if (pUnit && nUnitCount) {
            auto* game = GameCore::Context::Globals::GetGame();
            auto& changed = game->GetSignals().OnUnitFormationChanged;
            changed.Dispatch(pUnit);
            auto* other = nUnitCount == 1 ? m_pPlayer->GetUnits().Find(GetUnitID(0)) : nullptr;
            GameCore::Reporting::Event::Send(0x45b4e4f8,
                pUnit->GetComponentID(), other ? other->GetComponentID() : GameCore::Player::UnitID());
        }
    }
    for (uint i = 0; i < formationUnitList.size(); ++i) {
        auto * pUnit = m_pPlayer->GetUnits().Find(formationUnitList[i]);
        if (pUnit && pUnit->GetFormation())
            GameCore::Reporting::Event::Send(0xcc1b6864, pUnit->GetComponentID());
    }
}

// Linux XP2 RVA 0x293c830
void Instance::UpdateAttributes() {
    m_bIsEmbarked = false;
    m_bCanEmbark = false;
    m_bCanAttack = false;
    m_bIsRangedCombat = false;
    m_bCanCapture = false;
    m_bIgnoresZOC = false;
    m_eDomain = GameCore::DomainTypes::NO_DOMAIN;
    const auto & unitDefinitions = GameCore::Definitions::GetUnitDefinitions();
    for (auto it = m_kUnitIDList.get().begin(); it != m_kUnitIDList.get().end(); ++it) {
        const auto * pkUnit = m_pPlayer->GetUnits().Find(*it);
        m_bIsEmbarked.edit() |= pkUnit->IsEmbarked();
        m_bCanEmbark.edit() |= pkUnit->CanEmbark();
        m_bCanAttack.edit() |= pkUnit->CanAttack();
        m_bIgnoresZOC.edit() |= pkUnit->IgnoresZOC();
        m_bIsRangedCombat.edit() |= pkUnit->GetRangedCombat() > pkUnit->GetCombat(false) ||
            pkUnit->GetBombardCombat() > pkUnit->GetCombat(false);
        m_bHasMoved.edit() |= pkUnit->HasMoved();
        auto unitDefinition = unitDefinitions.At(static_cast<uint32_t>(pkUnit->GetType()));
        if (unitDefinition) m_bCanCapture.edit() |= unitDefinition->IsCanCapture();
        else m_bCanCapture.edit() = false;
        if (pkUnit->IsEmbarked()) m_eDomain = GameCore::DomainTypes::DOMAIN_SEA;
        else
            m_eDomain = m_eDomain == GameCore::DomainTypes::NO_DOMAIN ? pkUnit->GetDomain() :
                (m_eDomain.get() < pkUnit->GetDomain() ? m_eDomain.get() : pkUnit->GetDomain());
    }

    const auto xMovesRemaining = GetFormationsMoves(m_pPlayer->GetUnits(), m_kUnitIDList.get(),
        &GameCore::Unit::Instance::GetMovementMovesRemaining);
    if (m_xMovesRemaining != xMovesRemaining) {
        m_xMovesRemaining = xMovesRemaining;
        for (auto it = m_kUnitIDList.get().begin(); it != m_kUnitIDList.get().end(); ++it) {
            const auto * pkUnit = m_pPlayer->GetUnits().Find(*it);
            GameCore::Reporting::Event::Send(0xc50d66d6,
                pkUnit->GetComponentID(), m_xMovesRemaining.get());
        }
    }
}

// Linux XP2 RVA 0x293cbd0
uint Instance::GetUnits(GameCore::Unit::InstanceArray * pkDest) const {
    pkDest->clear();
    const GameCore::Player::Units & kUnits = m_pPlayer->GetUnits();
    for (auto it = m_kUnitIDList.get().begin(); it != m_kUnitIDList.get().end(); ++it) {
        auto * pkUnit = kUnits.Find(*it);
        if (pkUnit) pkDest->push_back(pkUnit);
    }
    return pkDest->size();
}

// Linux XP2 RVA 0x293ccf0
GameCore::Unit::Instance * Instance::EditCombatUnit() {
    GameCore::Unit::Instance* pkUnit = nullptr;
    GameCore::Player::Units & kUnits = m_pPlayer->EditUnits();
    UnitIDList & kUnitList = m_kUnitIDList.edit();
    for (auto it = kUnitList.begin(); it != kUnitList.end(); ++it) {
        pkUnit = kUnits.Find(*it);
        if (pkUnit->IsCombat()) break;
    }
    return pkUnit;
}

// Linux XP2 RVA 0x293cd80
bool Instance::IncludesUnitOfDomain(GameCore::DomainTypes eDomain) const {
    for (auto it = m_kUnitIDList.get().begin(); it != m_kUnitIDList.get().end(); ++it) {
        auto * pCurrentUnit = m_pPlayer->GetUnits().Find(*it);
        if (pCurrentUnit->GetDomain() == eDomain) return true;
    }
    return false;
}

// Linux XP2 RVA 0x293ce00
bool Instance::IncludesUnitOfClass(GameCore::FormationClassTypes eFormation) const {
    for (const auto it : m_kUnitIDList.get()) {
        auto * pCurrentUnit = m_pPlayer->GetUnits().Find(it);
        if (pCurrentUnit->GetFormationClass() == eFormation) return true;
    }
    return false;
}

// Linux XP2 RVA 0x293cef0
void Instance::SetHasMovedIntoZOC(bool bHasMoved) {
    m_bHasMovedIntoZOC = bHasMoved;
    GameCore::Reporting::Event::Send(0xc52231ab, GetComponentID(),
        m_bHasMovedIntoZOC.get());
}

// Linux XP2 RVA 0x293cf50
void Instance::ChangeMovesRemaining(GameCore::FixedPoint xDelta) {
    GameCore::FixedPoint xNewMovesRemaining = GameCore::FixedPoint(0) > m_xMovesRemaining.get() + xDelta
        ? GameCore::FixedPoint(0) : m_xMovesRemaining.get() + xDelta;
    const bool bChanged = xNewMovesRemaining != m_xMovesRemaining.get();
    m_xMovesRemaining = xNewMovesRemaining;
    GameCore::Player::Units & kUnits = m_pPlayer->EditUnits();
    for (auto it = m_kUnitIDList.get().begin(); it != m_kUnitIDList.get().end(); ++it) {
        auto * pkUnit = kUnits.Find(*it);
        if (!pkUnit) continue;
        pkUnit->SetEligibleToHeal(pkUnit->GetHealthModifiers().CanHealAfterAction());
        if (!pkUnit->ChangeMovesRemaining(xDelta) && bChanged)
            GameCore::Reporting::Event::Send(0x3d75b3ed,
                                            GetComponentID(), m_xMovesRemaining.get());
    }
    UpdateAttributes();
}

// Linux XP2 RVA 0x293d100
bool Instance::CanMove() const { return m_xMovesRemaining.get() > GameCore::FixedPoint(0); }

// Linux XP2 RVA 0x293d130
int Instance::GetBaseMoves(GameCore::DomainTypes eMovementDomain) const {
    return GetFormationsMoves(m_pPlayer->GetUnits(), m_kUnitIDList.get(),
        &GameCore::Unit::Instance::GetBaseMoves, GameCore::DomainTypes::NO_DOMAIN);
}

// Linux XP2 RVA 0x293d160
int Instance::GetMaxMoves() const {
    return GetFormationsMoves(m_pPlayer->GetUnits(), m_kUnitIDList.get(), &GameCore::Unit::Instance::GetMaxMoves);
}

// Linux XP2 RVA 0x293d190
void Instance::RestoreMovement() {
    const int iFormationMaxMoves = GetMaxMoves();
    const bool bMovementPointsChange = m_xMovesRemaining != GameCore::FixedPoint(iFormationMaxMoves);
    if (m_xMovesRemaining.get().AsInt() != iFormationMaxMoves) m_xMovesRemaining = GameCore::FixedPoint(iFormationMaxMoves);
    SetHasMoved(false);
    const bool bZOCChanged = m_bHasMovedIntoZOC.get();
    m_bHasMovedIntoZOC = false;
    UpdateAttributes();
    if (bMovementPointsChange)
        GameCore::Reporting::Event::Send(0x3d75b3ed, GetComponentID(),
            m_xMovesRemaining.get());
    if (bZOCChanged)
        GameCore::Reporting::Event::Send(0xc52231ab, GetComponentID(),
            m_bHasMovedIntoZOC.get());
}

// Linux XP2 RVA 0x293d2c0
void Instance::SetHasMoved(bool bState) {
    m_bHasMoved = bState;
    GameCore::Player::Units & kUnits = m_pPlayer->EditUnits();
    for (auto it = m_kUnitIDList.get().begin(); it != m_kUnitIDList.get().end(); ++it) {
        auto * pkUnit = kUnits.Find(*it);
        if (pkUnit) pkUnit->SetNeedsAttention(false);
    }
}

// Linux XP2 RVA 0x293d350
void Instance::FinishMoves() {
    m_xMovesRemaining = GameCore::FixedPoint(0);
    m_bHasMoved = true;
    GameCore::Player::Units & kUnits = m_pPlayer->EditUnits();
    for (auto it = m_kUnitIDList.get().begin(); it != m_kUnitIDList.get().end(); ++it) {
        auto * pkUnit = kUnits.Find(*it);
        if (pkUnit) pkUnit->FinishMoves();
    }
    UpdateAttributes();
}

// Linux XP2 RVA 0x293d400
void Instance::SyncMovesRemaining() { UpdateAttributes(); }

// Linux XP2 RVA 0x293d410
void Instance::UpdateTechUnlocks() { UpdateAttributes(); }

// Linux XP2 RVA 0x293d4d0
bool Instance::GetIgnoreCost(GameCore::TerrainTypes eTerrainType) const {
    bool ignoreCost = true;
    const GameCore::Player::Units & kUnits = m_pPlayer->GetUnits();
    for (auto it = m_kUnitIDList.get().begin(); it != m_kUnitIDList.get().end(); ++it) {
        const auto * pkUnit = kUnits.Find(*it);
        if (!pkUnit) continue;
        if (!pkUnit->GetIgnoreTerrain(eTerrainType)) ignoreCost = false;
        else if (pkUnit->GetMovementModifiers().HasEscortMobility()) return true;
    }
    return ignoreCost;
}

// Linux XP2 RVA 0x293d590
bool Instance::GetIgnoreCost(GameCore::FeatureTypes eFeatureType) const {
    bool ignoreCost = true;
    const GameCore::Player::Units & kUnits = m_pPlayer->GetUnits();
    for (auto it = m_kUnitIDList.get().begin(); it != m_kUnitIDList.get().end(); ++it) {
        const auto * pkUnit = kUnits.Find(*it);
        if (!pkUnit) continue;
        if (!pkUnit->GetIgnoreFeature(eFeatureType)) ignoreCost = false;
        else if (pkUnit->GetMovementModifiers().HasEscortMobility()) return true;
    }
    return ignoreCost;
}

// Linux XP2 RVA 0x293d6d0
bool Instance::GetIgnoreShores() const {
    bool ignoreShores = true;
    const GameCore::Player::Units & kUnits = m_pPlayer->GetUnits();
    for (auto it = m_kUnitIDList.get().begin(); it != m_kUnitIDList.get().end(); ++it) {
        const auto * pkUnit = kUnits.Find(*it);
        if (!pkUnit) continue;
        if (!pkUnit->GetMovementModifiers().CanIgnoreShores()) ignoreShores = false;
        else if (pkUnit->GetMovementModifiers().HasEscortMobility()) return true;
    }
    return ignoreShores;
}

// Linux XP2 RVA 0x293d780
bool Instance::GetIgnoreCliffs() const {
    bool ignoreCliffs = true;
    const GameCore::Player::Units & kUnits = m_pPlayer->GetUnits();
    for (auto it = m_kUnitIDList.get().begin(); it != m_kUnitIDList.get().end(); ++it) {
        const auto * pkUnit = kUnits.Find(*it);
        if (!pkUnit) continue;
        if (!pkUnit->GetMovementModifiers().CanIgnoreCliffs()) ignoreCliffs = false;
        else if (pkUnit->GetMovementModifiers().HasEscortMobility()) return true;
    }
    return ignoreCliffs;
}

// Linux XP2 RVA 0x293d830
bool Instance::GetIgnoreRivers() const {
    bool ignoreRivers = true;
    const GameCore::Player::Units & kUnits = m_pPlayer->GetUnits();
    for (auto it = m_kUnitIDList.get().begin(); it != m_kUnitIDList.get().end(); ++it) {
        const auto * pkUnit = kUnits.Find(*it);
        if (!pkUnit) continue;
        if (!pkUnit->GetMovementModifiers().CanIgnoreRivers()) ignoreRivers = false;
        else if (pkUnit->GetMovementModifiers().HasEscortMobility()) return true;
    }
    return ignoreRivers;
}

// Linux XP2 RVA 0x293d8e0
void Instance::ClearPathCache() {
    m_kLastPath.edit().clear();
    m_kLastPathCacheLocation.edit().SetInvalid();
}

// Linux XP2 RVA 0x293d910
const GameCore::Map::Plot::Instance * Instance::GetPathFirstPlot() const {
    const uint uiPathSize = m_kLastPath.get().size();
    if (uiPathSize) {
        const auto & kNode = uiPathSize == 1 ? m_kLastPath.get().front() : m_kLastPath.get()[uiPathSize - 2];
        return GameCore::Context::Globals::GetMap()->GetPlotCheckInvalid(kNode.m_iX, kNode.m_iY);
    }
    return nullptr;
}

// Linux XP2 RVA 0x293d9c0
const GameCore::Formation::PathNode * Instance::GetPathFirstNode() const {
    const uint uiPathSize = m_kLastPath.get().size();
    if (uiPathSize) {
        if (uiPathSize == 1) return static_cast<const PathNode *>(&m_kLastPath.get().front());
        return static_cast<const PathNode *>(&m_kLastPath.get()[uiPathSize - 2]);
    }
    return nullptr;
}

// Linux XP2 RVA 0x293da40
void Instance::PostAutoArchiveCreate() {
    m_syncArchive.SetID(GetComponentID().GetBits());
    m_pPlayer = &GameCore::Context::Globals::GetPlayer(GetOwner());
    for (auto iter = m_kUnitIDList.get().begin(); iter != m_kUnitIDList.get().end(); ++iter) {
        auto * pkUnit = m_pPlayer->GetUnits().Find(*iter);
        if (pkUnit) pkUnit->SetFormation(this);
    }
}

// Linux XP2 RVA 0x293daf0
uint Instance::GetLocationLayer() const {
    GameCore::PlotCoord kLocation = GetLocation();
    if (!kLocation.IsValid()) return -1;
    const auto & kUnitIDList = m_kUnitIDList.get();
    if (kUnitIDList.size() <= 0) return -1;
    const GameCore::Map::UnitContainer & kMapUnits = GameCore::Map::GetInstance().GetUnits();
    const GameCore::Player::UnitID kUnitID(GetOwner(), m_kUnitIDList.get().at(0));
    return kMapUnits.GetUnitLayerID(kUnitID, kLocation.x, kLocation.y);
}

// Linux XP2 RVA 0x293dba0
GameCore::ReligionTypes Instance::GetReligionType() const {
    for (auto itr = m_kUnitIDList.get().begin(); itr != m_kUnitIDList.get().end(); ++itr) {
        const auto * pkUnit = m_pPlayer->GetUnits().Find(*itr);
        if (pkUnit) return pkUnit->GetReligion().GetReligionType();
    }
    return GameCore::ReligionTypes(-1);
}

} // namespace GameCore::Formation

#include "Reconstruction/inc/AutoVariableBodies.hpp"
