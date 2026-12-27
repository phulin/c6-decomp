#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Player { class GreatPeoplePoints; }
namespace GameCore::Player { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FAutoArchiveClassContainer.hpp"
#include "FAutoVariable.hpp"
#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/GreatPersonClassTypes.hpp"
#include "GameCore/GreatPersonIndividualTypes.hpp"
#include "GameCore/IDType.hpp"
#include "GameCore/ParentPtr.hpp"
#include "GameCore/Player/GreatPersonEarnedBoost.hpp"
#include "GameCore/Player/GreatPersonEarnedBoostList.hpp"
#include "GameCore/Player/YieldChangePerEarnedGreatPersonClassOnResourceType.hpp"
#include "GameCore/ProjectTypes.hpp"
#include "GameCore/ResourceTypes.hpp"
#include "GameCore/YieldTypes.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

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

} // namespace GameCore::Player
