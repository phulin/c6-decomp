#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"

namespace GameCore::Unit {

struct MovementNode : public GameCore::Pathfinder::ResultNode {
    short m_iPortalSource;
    short m_iPortalDestination;
    // XP2 declaration 0x26b1660
    MovementNode();
    // XP2 declaration 0x26aec20
    void Copy(const GameCore::Pathfinder::ResultNode & kSrc);
    const GameCore::Unit::MovementNode * GetTurnDest(int) const;
};

} // namespace GameCore::Unit

namespace GameCore::Unit { struct MovementNode; }

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Unit {

class MovementNodeArray : public ::Types::Vector<GameCore::Unit::MovementNode, ::Types::LinearAlloc::Default<1, 0> > {
public:
    // XP2 declaration 0x26aec30
    const GameCore::Unit::MovementNode * GetTurnDest(int iTurn) const;
    MovementNodeArray();
};

// Linux XP2 RVA 0x2ce59b0
 inline MovementNodeArray::MovementNodeArray() = default;

} // namespace GameCore::Unit

#include "Civ6/Src/GameCore/Core/Common/Unit_Movement_PlotList.h"

namespace GameCore::Unit {

struct MovementObstacles {
    GameCore::Unit::Movement::PlotList rivers;
};

} // namespace GameCore::Unit

class FAutoArchive;
class FAutoArchiveHeader;
namespace GameCore::Formation { class Instance; }
namespace GameCore::Game { class IInstance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Player { class ComponentID; }
namespace GameCore::Player { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { struct InitializationParameters; }
namespace GameCore::Unit { class Instance; }
namespace GameCore::Unit { class MovementNodeArray; }
namespace GameCore::Unit { struct MovementObstacles; }
namespace Serialization { class IStream; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Game_ComponentAccessor.h"

#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Unit {

class Manager : public GameCore::Unit::CManager {
protected:
    static uint ms_uiComponentIndex;
    static uint ms_uiComponentID;
public:
    // XP2 declaration 0x26aece0
    static const GameCore::Unit::Manager & Get();
    // XP2 declaration 0x26aed00
    static GameCore::Unit::Manager & Edit();
    // XP2 declaration 0x26aed20
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x26aeda0
    static GameCore::Unit::Manager * CreateComponent();
    // XP2 declaration 0x26aee10
    Manager();
    // XP2 declaration 0x26aee30
    // XP2 declaration 0x26aee40
    virtual ~Manager();
    // XP2 declaration 0x26aee60
    virtual void Initialize(GameCore::Game::IInstance * pkParent);
    // XP2 declaration 0x26aee70
    virtual void Uninitialize();
    // XP2 declaration 0x26aee80
    virtual void Reset();
    // XP2 declaration 0x26aeeb0
    virtual GameCore::Unit::Instance * InitUnit(GameCore::Player::Instance * pPlayer, const char * szUnitType, GameCore::PlotCoord kLocation);
    // XP2 declaration 0x26aef20
    virtual GameCore::Unit::Instance * InitUnit(GameCore::Player::Instance * pPlayer, GameCore::UnitTypes eUnit, GameCore::PlotCoord kLocation);
    // XP2 declaration 0x26aefa0
    virtual GameCore::Unit::Instance * InitUnit(GameCore::Player::Instance * pPlayer, GameCore::PlotCoord kLocation, const GameCore::Unit::InitializationParameters & params);
    // XP2 declaration 0x26aeff0
    virtual bool Kill(GameCore::Unit::Instance * pkUnit, bool bDelayDeletion, GameCore::PlayerTypes eKillingPlayer);
    // XP2 declaration 0x26af000
    virtual bool DestroyUnit(GameCore::Unit::Instance * pkUnit, bool bDelayDeletion);
    // XP2 declaration 0x26af2c0
    virtual void ChangeDamage(GameCore::Unit::Instance * pkUnit, int iDamageDelta, GameCore::PlayerTypes eDamagedByWho);
    // XP2 declaration 0x26af300
    virtual bool DoDelayedDeath(GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x26af340
    virtual void ChangeOwner(GameCore::Unit::Instance * unit, GameCore::PlayerTypes eNewOwner, bool bLevied, bool bMoveToValidLocation, GameCore::Unit::Instance ** pOutputUnit);
    // XP2 declaration 0x26af6a0
    virtual void Heal(GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x26af6c0
    virtual void RestoreMovement(GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x26af7d0
    virtual void RestoreMovement(GameCore::Formation::Instance * pkFormation);
    // XP2 declaration 0x26af860
    virtual void RestoreAttacksRemaining(GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x26af880
    virtual void ChangeMovesRemaining(GameCore::Unit::Instance * pkUnit, int iMovesDelta);
    // XP2 declaration 0x26af8b0
    virtual void FinishMoves(GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x26af8c0
    virtual bool AreTheSameType(GameCore::UnitTypes eFirstUnitType, GameCore::UnitTypes eSecondUnitType) const;
    // XP2 declaration 0x26af9f0
    virtual bool AreSameFormationClass(GameCore::UnitTypes eFirstUnitType, GameCore::UnitTypes eSecondUnitType) const;
    // XP2 declaration 0x26afa40
    virtual bool AreSameFormationClass(const GameCore::Definition::UnitReference pkFirstUnitDefinition, const GameCore::Definition::UnitReference pkSecondUnitDefinition) const;
    // XP2 declaration 0x26afa70
    virtual const GameCore::EraTypes GetEra(GameCore::Definition::UnitReference pUnitInfo) const;
    // XP2 declaration 0x26afb70
    virtual void SetHiddenVisibility(GameCore::Unit::Instance * pkUnit, bool bState);
    // XP2 declaration 0x26afd90
    static FAutoArchive * CreateUnit(FAutoArchiveHeader & archiveHeader, ::Serialization::IStream & archiveData);
    // XP2 declaration 0x26afe20
    static bool DestroyUnit(FAutoArchiveHeader & destroyArchive);
    // XP2 declaration 0x26afe80
    static FAutoArchive * CreateFormation(FAutoArchiveHeader & archiveHeader, ::Serialization::IStream & archiveData);
    // XP2 declaration 0x26aff10
    static bool DestroyFormation(FAutoArchiveHeader & destroyArchive);
    // XP2 declaration 0x26aff80
    static bool GetMoveToPath(const GameCore::Player::ComponentID & kUnit, uint nEndPlotID, GameCore::Unit::MovementNodeArray & movementNodes, GameCore::Unit::MovementObstacles & obstacles);
    // XP2 declaration 0x26b04a0
    virtual bool TryReBase(GameCore::Unit::Instance * pkUnit, const GameCore::Map::Plot::Instance * pkCurrentBasePlot, bool bForced);
    // XP2 declaration 0x26b05c0
    virtual bool ReBaseUnit(GameCore::Unit::Instance * pkUnit, const GameCore::PlotCoord & kCurrentLocation, const GameCore::PlotCoord & kTargetLocation, bool bForced);
    // XP2 declaration 0x26b0aa0
    virtual bool MoveUnit(GameCore::Unit::Instance * pkUnit, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x26b0b20
    virtual bool PlaceUnit(GameCore::Unit::Instance * pkUnit, const GameCore::PlotCoord & kLocation);
};

inline MovementNode::MovementNode() : m_iPortalSource(-1), m_iPortalDestination(-1) {}
}

namespace GameCore::Unit {
inline Manager::Manager() = default;
}
namespace GameCore::Unit {
inline Manager::~Manager() = default;
}
