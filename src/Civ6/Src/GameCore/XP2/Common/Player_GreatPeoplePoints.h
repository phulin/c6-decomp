#pragma once

#include <cstddef>
#include <EASTL/vector.h>

class AutoVariableString;

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Player {

struct YieldChangePerEarnedGreatPersonClassOnResourceType {
    GameCore::YieldTypes m_eYield;
    GameCore::GreatPersonClassTypes m_eGreatPersonClass;
    GameCore::ResourceTypes m_eResource;
    int m_iAmount;
    // XP2 declaration 0x2b14a30
    AutoVariableString toString() const;
    // XP2 declaration 0x2b14890
    YieldChangePerEarnedGreatPersonClassOnResourceType();
};

} // namespace GameCore::Player

namespace GameCore::Player { struct YieldChangePerEarnedGreatPersonClassOnResourceType; }

namespace GameCore::Player {

using YieldChangePerEarnedGreatPersonClassOnResourceTypeArray = eastl::vector<GameCore::Player::YieldChangePerEarnedGreatPersonClassOnResourceType, eastl::allocator>;

} // namespace GameCore::Player

class AutoVariableString;

namespace GameCore::Player {

struct GreatPersonEarnedBoost {
    GameCore::GreatPersonClassTypes m_eGreatPersonClass;
    bool m_bTechBoost;
    bool m_bOtherPlayers;
    // XP2 declaration 0x2b14a90
    AutoVariableString toString() const;
};

} // namespace GameCore::Player

namespace GameCore::Player { struct GreatPersonEarnedBoost; }

namespace GameCore::Player {

using GreatPersonEarnedBoostList = eastl::vector<GameCore::Player::GreatPersonEarnedBoost, eastl::allocator>;

} // namespace GameCore::Player

namespace GameCore::Cache::Player { class GreatPeoplePoints; }
namespace GameCore::Player { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Player { class GreatPeoplePoints; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Player::GreatPeoplePoints &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Player::GreatPeoplePoints &);
}

namespace GameCore::Player {

class GreatPeoplePoints {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Player::GreatPeoplePoints &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Player::GreatPeoplePoints &);
    friend class GameCore::Cache::Player::GreatPeoplePoints;
    FAutoArchiveClassContainer<GameCore::Player::GreatPeoplePoints> m_syncArchive;
    FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::GreatPeoplePoints> m_axPointsTotal;
    FAutoVariable<::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> >, GameCore::Player::GreatPeoplePoints> m_axPointsEarnedThisTurn;
    FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::GreatPeoplePoints> m_axBonusPointsPerTurn;
    FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::GreatPeoplePoints> m_aiBonusPointsPerTurnPercent;
    FAutoVariable<int, GameCore::Player::GreatPeoplePoints> m_iFreeGreatPersonPoints;
    FAutoVariable<int, GameCore::Player::GreatPeoplePoints> m_iPointsRefundPercent;
    FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::GreatPeoplePoints> m_aiPatronageDiscountPercent;
    FAutoVariable<eastl::vector<FixedPointT<8>, eastl::allocator>, GameCore::Player::GreatPeoplePoints> m_axYieldModifierPerEarnedGreatPerson;
    FAutoVariable<eastl::vector<GameCore::Player::YieldChangePerEarnedGreatPersonClassOnResourceType, eastl::allocator>, GameCore::Player::GreatPeoplePoints> m_aYieldChangePerEarnedGreatPersonClass;
    FAutoVariable<bool, GameCore::Player::GreatPeoplePoints> m_bNoPatronageFaith;
    FAutoVariable<bool, GameCore::Player::GreatPeoplePoints> m_bNoPatronageGold;
    FAutoVariable<eastl::vector<GameCore::Player::GreatPersonEarnedBoost, eastl::allocator>, GameCore::Player::GreatPeoplePoints> m_aGreatPersonBoostList;
    FAutoVariable<eastl::vector<GameCore::GreatPersonClassTypes, eastl::allocator>, GameCore::Player::GreatPeoplePoints> m_aGreatPersonClassNoPoints;
    GameCore::ParentPtr<GameCore::Player::Instance> m_pPlayer;
public:
    // XP2 declaration 0x2b11300
    GreatPeoplePoints();
    // XP2 declaration 0x2b11290
    void Initialize(GameCore::Player::Instance * pPlayer);
    // XP2 declaration 0x2b11a80
    void Uninitialize();
    // XP2 declaration 0x2b11850
    void Reset();
    // XP2 declaration 0x2b13940
    const GameCore::Player::Instance & GetPlayer() const;
    // XP2 declaration 0x2b145d0
    GameCore::Player::Instance & EditPlayer();
    // XP2 declaration 0x2b11b20
    void DoTurn();
    // XP2 declaration 0x2b11c10
    bool CanEarnPoints() const;
    // XP2 declaration 0x2b123f0
    GameCore::FixedPoint GetPointsTotal(GameCore::GreatPersonClassTypes eClass) const;
    // XP2 declaration 0x2b12460
    void SetPointsTotal(GameCore::GreatPersonClassTypes eClass, GameCore::FixedPoint xValue);
    // XP2 declaration 0x2b12350
    void ChangePointsTotal(GameCore::GreatPersonClassTypes eClass, GameCore::FixedPoint xChange);
    // XP2 declaration 0x20a10a0
    GameCore::FixedPoint GetPointsEarnedThisTurn(GameCore::GreatPersonClassTypes eClass) const;
    // XP2 declaration 0x2b125d0
    GameCore::FixedPoint GetBonusPointsPerTurn(GameCore::GreatPersonClassTypes eClass) const;
    // XP2 declaration 0x2b12620
    void SetBonusPointsPerTurn(GameCore::GreatPersonClassTypes eClass, GameCore::FixedPoint xValue);
    // XP2 declaration 0x2b12680
    void ChangeBonusPointsPerTurn(GameCore::GreatPersonClassTypes eClass, GameCore::FixedPoint xChange);
    // XP2 declaration 0x2b126f0
    int GetBonusPointsPerTurnPercent(GameCore::GreatPersonClassTypes eClass) const;
    // XP2 declaration 0x2b12750
    void ChangeBonusPointsPerTurnPercent(GameCore::GreatPersonClassTypes eClass, int iChange);
    // XP2 declaration 0x29d3be0
    int GetFreeGreatPersonPoints() const;
    // XP2 declaration 0x2b127d0
    void ChangeFreeGreatPersonPoints(int iChange);
    // XP2 declaration 0x2b12830
    int GetPointsRefundPercent() const;
    // XP2 declaration 0x2b12840
    void ChangePointsRefundPercent(int iChange);
    // XP2 declaration 0x2b128b0
    int GetPatronageDiscountPercent(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2b128f0
    void ChangePatronageDiscountPercent(GameCore::YieldTypes eYield, int iChange);
    // XP2 declaration 0x2b12990
    bool IsNoPatronageWith(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2b129c0
    void SetNoPatronageWith(GameCore::YieldTypes eYield, bool bNewValue);
    // XP2 declaration 0x2b11cb0
    GameCore::FixedPoint CalculatePointsPerTurn(GameCore::GreatPersonClassTypes eClass);
    // XP2 declaration 0x2b12a50
    GameCore::FixedPoint GetCachedPointsPerTurn(GameCore::GreatPersonClassTypes eClass) const;
    // XP2 declaration 0x2b12c20
    GameCore::FixedPoint GetFaithFromUnusedGreatPeoplePoints() const;
    // XP2 declaration 0x2b12d50
    GameCore::FixedPoint GetYieldModifierFromEarnedGreatPeople(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2b12e50
    GameCore::FixedPoint GetYieldModifierPerEarnedGreatPerson(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2b12ea0
    void SetYieldModifierPerEarnedGreatPerson(GameCore::YieldTypes eYield, GameCore::FixedPoint xValue);
    // XP2 declaration 0x24220a0
    void ChangeYieldModifierPerEarnedGreatPerson(GameCore::YieldTypes eYield, GameCore::FixedPoint xChange);
    // XP2 declaration 0x2b12ef0
    void ChangeChangeYieldChangePerEarnedGreatPersonClassOnResource(GameCore::YieldTypes eYield, GameCore::GreatPersonClassTypes eClass, GameCore::ResourceTypes eResource, int iChange);
    // XP2 declaration 0x2b13060
    int GetYieldChangePerEarnedGreatPersonClassOnResource(GameCore::YieldTypes eYield, GameCore::GreatPersonClassTypes eClass, GameCore::ResourceTypes eResource) const;
    // XP2 declaration 0x2b130e0
    int CalculateYieldChangePerEarnedGreatPersonClassOnResource(GameCore::YieldTypes eYield, GameCore::ResourceTypes eResource) const;
    // XP2 declaration 0x2b13690
    void AddGreatPersonEarnedBoost(GameCore::GreatPersonClassTypes eGPClass, bool bTechBoost, bool bOtherPlayers);
    // XP2 declaration 0x2b136c0
    void RemoveGreatPersonEarnedBoost(GameCore::GreatPersonClassTypes eGPClass, bool bTechBoost, bool bOtherPlayers);
    // XP2 declaration 0x2b13610
    GameCore::Player::GreatPersonEarnedBoostList GetGreatPersonEarnedBoosts(GameCore::GreatPersonClassTypes eGPClass) const;
    // XP2 declaration 0x2b137e0
    void SetGreatPersonClassNoPoints(GameCore::GreatPersonClassTypes eGPClass, bool bNoPoints);
    // XP2 declaration 0x2b12a00
    bool IsGreatPersonClassNoPoints(GameCore::GreatPersonClassTypes eGPClass) const;
    // XP2 declaration 0x2b131b0
    void OnProjectAdvanced(GameCore::ProjectTypes eProject, GameCore::IDType cityID);
    // XP2 declaration 0x2b134e0
    void OnGreatPersonCreated(GameCore::Unit::Instance * greatPerson, GameCore::GreatPersonIndividualTypes individualType, GameCore::YieldTypes ePatronageYield, int iPatronagePercent);
};

inline YieldChangePerEarnedGreatPersonClassOnResourceType::YieldChangePerEarnedGreatPersonClassOnResourceType()
    : m_eYield(YieldTypes(-1)),
      m_eGreatPersonClass(GreatPersonClassTypes(-1)),
      m_eResource(ResourceTypes(-1)),
      m_iAmount(0) {}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Player {
inline AutoVariableString YieldChangePerEarnedGreatPersonClassOnResourceType::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eYield=%i, m_eGreatPersonClass=%i, m_eResource=%i, m_iAmount=%i",
        m_eYield, m_eGreatPersonClass, m_eResource, m_iAmount);
    return text;
}
}

namespace GameCore::Player {
inline AutoVariableString GreatPersonEarnedBoost::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eGreatPersonClass=%i, m_bTechBoost=%i, m_bOtherPlayers=%i",
        m_eGreatPersonClass, m_bTechBoost, m_bOtherPlayers);
    return text;
}
}

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::Player {
inline const GameCore::Player::Instance & GreatPeoplePoints::GetPlayer() const {
    return *m_pPlayer;
}
}
namespace GameCore::Player {
inline void GreatPeoplePoints::ChangeYieldModifierPerEarnedGreatPerson(GameCore::YieldTypes eYield, GameCore::FixedPoint xChange) {
    SetYieldModifierPerEarnedGreatPerson(eYield, GetYieldModifierPerEarnedGreatPerson(eYield) + xChange);
}
}
namespace GameCore::Player {
inline int GreatPeoplePoints::GetFreeGreatPersonPoints() const {
    return m_iFreeGreatPersonPoints.get();
}
}
namespace GameCore::Player {
inline GameCore::FixedPoint GreatPeoplePoints::GetPointsEarnedThisTurn(GameCore::GreatPersonClassTypes eClass) const {
    return m_axPointsEarnedThisTurn.get().at(static_cast<size_t>(eClass));
}
}
namespace GameCore::Player {
inline GameCore::Player::Instance & GreatPeoplePoints::EditPlayer() {
    return *m_pPlayer;
}
}
