#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Formation {

using UnitIDList = ::Types::Vector<unsigned int, ::Types::LinearAlloc::DefaultInline<unsigned int, 4, 1, 51> >;

} // namespace GameCore::Formation

class FAutoArchive;
namespace GameCore::Combat { class Manager; }
namespace GameCore::Formation { class Movement; }
namespace GameCore::Formation { class PathNode; }
namespace GameCore { struct LayeredPlotCoord; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Player { class ComponentID; }
namespace GameCore::Player { class Formations; }
namespace GameCore::Player { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit { class Placement; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Containers.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Formation { class Instance; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Formation::Instance &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Formation::Instance &);
}

namespace GameCore::Formation {

class Instance {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Formation::Instance &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Formation::Instance &);
    friend class GameCore::Combat::Manager;
    friend class GameCore::Player::Formations;
    friend class GameCore::Unit::Placement;
    friend class Movement;
protected:
    FAutoArchiveClassContainer<GameCore::Formation::Instance> m_syncArchive;
    GameCore::Player::Instance * m_pPlayer;
    FAutoVariable<unsigned int, GameCore::Formation::Instance> m_id;
    FAutoVariable<GameCore::PlotCoord, GameCore::Formation::Instance> m_kLocation;
    FAutoVariable<GameCore::PlayerTypes, GameCore::Formation::Instance> m_eOwner;
    FAutoVariable<FixedPointT<8>, GameCore::Formation::Instance> m_xMovesRemaining;
    FAutoVariable<GameCore::DomainTypes, GameCore::Formation::Instance> m_eDomain;
    FAutoVariable<bool, GameCore::Formation::Instance> m_bIsEmbarked;
    FAutoVariable<bool, GameCore::Formation::Instance> m_bCanEmbark;
    FAutoVariable<bool, GameCore::Formation::Instance> m_bCanAttack;
    FAutoVariable<bool, GameCore::Formation::Instance> m_bIsRangedCombat;
    FAutoVariable<bool, GameCore::Formation::Instance> m_bCanCapture;
    FAutoVariable<bool, GameCore::Formation::Instance> m_bHasMoved;
    FAutoVariable<bool, GameCore::Formation::Instance> m_bHasMovedIntoZOC;
    FAutoVariable<bool, GameCore::Formation::Instance> m_bIgnoresZOC;
    FAutoVariable<bool, GameCore::Formation::Instance> m_bEvaluatingOperation;
    FAutoVariable<GameCore::Pathfinder::ResultNodeArray, GameCore::Formation::Instance> m_kLastPath;
    FAutoVariable<GameCore::PlotCoord, GameCore::Formation::Instance> m_kLastPathCacheLocation;
    FAutoVariable<::Types::Vector<unsigned int, ::Types::LinearAlloc::DefaultInline<unsigned int, 4, 1, 51> >, GameCore::Formation::Instance> m_kUnitIDList;
public:
    // XP2 declaration 0x293b6f0
    Instance();
    // XP2 declaration 0x293bdf0
    ~Instance();
    // XP2 declaration 0x293c040
    void Initialize(GameCore::Player::Instance * pPlayer);
    // XP2 declaration 0x2a54680
    GameCore::IDType GetID() const;
    // XP2 declaration 0x28e1300
    const GameCore::PlotCoord & GetLocation() const;
    // XP2 declaration 0x293daf0
    uint GetLocationLayer() const;
    GameCore::LayeredPlotCoord GetLayeredLocation() const;
    // XP2 declaration 0x26b0cb0
    GameCore::PlayerTypes GetOwner() const;
    // XP2 declaration 0x293de70
    GameCore::Player::ComponentID GetComponentID() const;
    // XP2 declaration 0x293c150
    bool CanAddUnit(GameCore::IDType iUnitID) const;
    // XP2 declaration 0x293c180
    bool CanAddUnit(const GameCore::Unit::Instance * pNewUnit) const;
    // XP2 declaration 0x293c450
    void AddUnit(GameCore::IDType iUnitID);
    // XP2 declaration 0x293c5c0
    void RemoveUnit(GameCore::IDType iUnitID);
    // XP2 declaration 0x20214f0
    uint GetUnitCount() const;
    // XP2 declaration 0x2424880
    GameCore::IDType GetUnitID(uint uiIndex) const;
    // XP2 declaration 0x2021500
    const GameCore::Formation::UnitIDList & GetUnits() const;
    // XP2 declaration 0x293cbd0
    uint GetUnits(GameCore::Unit::InstanceArray * pkDest) const;
    // XP2 declaration 0x293c3b0
    uint GetUnits(GameCore::Unit::ConstInstanceArray * pkDest) const;
    // XP2 declaration 0x293cc70
    const GameCore::Unit::Instance * GetCombatUnit() const;
    // XP2 declaration 0x293ccf0
    GameCore::Unit::Instance * EditCombatUnit();
    // XP2 declaration 0x293cd80
    bool IncludesUnitOfDomain(GameCore::DomainTypes eDomain) const;
    // XP2 declaration 0x293ce00
    bool IncludesUnitOfClass(GameCore::FormationClassTypes eFormation) const;
    // XP2 declaration 0x213d320
    GameCore::FixedPoint GetMovesRemaining() const;
    // XP2 declaration 0x293d100
    bool CanMove() const;
    // XP2 declaration 0x293d130
    int GetBaseMoves(GameCore::DomainTypes eMovementDomain) const;
    // XP2 declaration 0x293d160
    int GetMaxMoves() const;
    // XP2 declaration 0x293d190
    void RestoreMovement();
    // XP2 declaration 0x293d350
    void FinishMoves();
    // XP2 declaration 0x293d400
    void SyncMovesRemaining();
    // XP2 declaration 0x293d410
    void UpdateTechUnlocks();
    // XP2 declaration 0x293d420
    bool GetIgnoreCost() const;
    // XP2 declaration 0x293d650
    int GetBarbarianTribeIndex() const;
    // XP2 declaration 0x293d4d0
    bool GetIgnoreCost(GameCore::TerrainTypes eTerrainType) const;
    // XP2 declaration 0x293d590
    bool GetIgnoreCost(GameCore::FeatureTypes eFeatureType) const;
    // XP2 declaration 0x293d6d0
    bool GetIgnoreShores() const;
    // XP2 declaration 0x293d780
    bool GetIgnoreCliffs() const;
    // XP2 declaration 0x293d830
    bool GetIgnoreRivers() const;
    // XP2 declaration 0x2beefa0
    bool CanEmbark() const;
    // XP2 declaration 0x213d050
    bool CanCapture() const;
    // XP2 declaration 0x2beefd0
    bool IsEmbarked() const;
    // XP2 declaration 0x294aba0
    bool CanAttack() const;
    // XP2 declaration 0x293ce70
    bool IncludesRangedCombatUnits() const;
    // XP2 declaration 0x293ce80
    bool IncludesReligiousCombatUnits() const;
    // XP2 declaration 0x294abb0
    bool HasMoved() const;
    // XP2 declaration 0x26b0c10
    bool HasMovedIntoZOC() const;
    // XP2 declaration 0x293cef0
    void SetHasMovedIntoZOC(bool bHasMoved);
    // XP2 declaration 0x2702e40
    GameCore::DomainTypes GetDomain() const;
    // XP2 declaration 0x293dba0
    GameCore::ReligionTypes GetReligionType() const;
    // XP2 declaration 0x294aed0
    bool IgnoresZOC() const;
    // XP2 declaration 0x294ac00
    bool IsEvaluatingOperation() const;
    // XP2 declaration 0x2da30d0
    void SetEvaluatingOperation(bool bState);
    // XP2 declaration 0x293d8e0
    void ClearPathCache();
    // XP2 declaration 0x293d910
    const GameCore::Map::Plot::Instance * GetPathFirstPlot() const;
    // XP2 declaration 0x293d970
    const GameCore::Map::Plot::Instance * GetPathLastPlot() const;
    // XP2 declaration 0x293d9c0
    const GameCore::Formation::PathNode * GetPathFirstNode() const;
    // XP2 declaration 0x293da00
    const GameCore::Formation::PathNode * GetPathLastNode() const;
    // XP2 declaration 0x293da30
    const GameCore::Pathfinder::ResultNodeArray & GetPathNodeArray() const;
    // XP2 declaration 0x26b0d30
    FAutoArchive & GetAutoArchive();
    // XP2 declaration 0x293da40
    void PostAutoArchiveCreate();
protected:
    // XP2 declaration 0x293cf50
    void ChangeMovesRemaining(GameCore::FixedPoint xDelta);
    // XP2 declaration 0x293c830
    void UpdateAttributes();
    // XP2 declaration 0x293d2c0
    void SetHasMoved(bool bState);
};

} // namespace GameCore::Formation

namespace GameCore::Formation {

// Linux XP2 RVA 0x20214f0
inline uint Instance::GetUnitCount() const { return m_kUnitIDList.get().size(); }

// Linux XP2 RVA 0x2021500
inline const UnitIDList& Instance::GetUnits() const { return m_kUnitIDList.get(); }

} // namespace GameCore::Formation

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/src/GameCore/InvalidID.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
namespace GameCore::Formation {
inline GameCore::IDType Instance::GetID() const { return m_id.get(); }
}
namespace GameCore::Formation {
inline GameCore::FixedPoint Instance::GetMovesRemaining() const { return m_xMovesRemaining.get(); }
}

namespace GameCore::Formation {
inline void Instance::SetEvaluatingOperation(bool bState) { m_bEvaluatingOperation = bState; }
}
namespace GameCore::Formation {
inline FAutoArchive & Instance::GetAutoArchive() { return m_syncArchive; }
}
inline const GameCore::PlotCoord & GameCore::Formation::Instance::GetLocation() const { return m_kLocation.get(); }
inline GameCore::PlayerTypes GameCore::Formation::Instance::GetOwner() const { return m_eOwner.get(); }
inline bool GameCore::Formation::Instance::CanEmbark() const { return m_bCanEmbark.get(); }
inline bool GameCore::Formation::Instance::CanCapture() const { return m_bCanCapture.get(); }
inline bool GameCore::Formation::Instance::IsEmbarked() const { return m_bIsEmbarked.get(); }
inline bool GameCore::Formation::Instance::CanAttack() const { return m_bCanAttack.get(); }
inline bool GameCore::Formation::Instance::HasMoved() const { return m_bHasMoved.get(); }
inline bool GameCore::Formation::Instance::HasMovedIntoZOC() const { return m_bHasMovedIntoZOC.get(); }
inline GameCore::DomainTypes GameCore::Formation::Instance::GetDomain() const { return m_eDomain.get(); }
inline bool GameCore::Formation::Instance::IgnoresZOC() const { return m_bIgnoresZOC.get(); }
inline bool GameCore::Formation::Instance::IsEvaluatingOperation() const { return m_bEvaluatingOperation.get(); }
namespace GameCore::Formation {
inline GameCore::Player::ComponentID Instance::GetComponentID() const {
    return Player::ComponentID(m_eOwner.get(), m_id.get(), Player::ComponentID::FORMATION);
}
}
namespace GameCore::Formation {
inline GameCore::IDType Instance::GetUnitID(uint uiIndex) const {
    const auto & kUnitIDList = m_kUnitIDList.get();
    return uiIndex < kUnitIDList.size() ? kUnitIDList[uiIndex] : GameCore::Player::ComponentID::INVALID_ID;
}
}

namespace GameCore::Formation {
inline bool Instance::GetIgnoreCost() const {
    bool ignoreCost = true;
    const GameCore::Player::Units & kUnits = m_pPlayer->GetUnits();
    for (auto it = m_kUnitIDList.get().begin(); it != m_kUnitIDList.get().end(); ++it) {
        const auto * pkUnit = kUnits.Find(*it);
        if (!pkUnit) continue;
        if (!pkUnit->GetIgnoreTerrainCost()) ignoreCost = false;
        else if (pkUnit->GetMovementModifiers().HasEscortMobility()) return true;
    }
    return ignoreCost;
}
}

inline const GameCore::Pathfinder::ResultNodeArray & GameCore::Formation::Instance::GetPathNodeArray() const { return m_kLastPath.get(); }
