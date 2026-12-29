#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Game {

enum class RelicCreatedtNotificationTypes : uint { CityX = static_cast<uint>(-1475000057), CityY = static_cast<uint>(-552437359), BuildingID = 2123378607, GreatWorkIndex = static_cast<uint>(-1891796241), };

} // namespace GameCore::Game

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game {

using CivicList = eastl::vector<GameCore::CivicTypes, eastl::allocator>;

} // namespace GameCore::Game

class AutoVariableString;
namespace GameCore::Game { class Culture; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"

namespace GameCore::Game { class CivicNode; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Game::CivicNode &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Game::CivicNode &);
}

namespace GameCore::Game {

class CivicNode {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Game::CivicNode &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Game::CivicNode &);
    friend class Culture;
    GameCore::CivicTypes m_eType;
    bool m_bActive;
    GameCore::FixedPoint m_xCost;
    GameCore::Game::CivicList m_vPrereqs;
public:
    // XP2 declaration 0x29773f0
    CivicNode();
    // XP2 declaration 0x2977420
    CivicNode(GameCore::CivicTypes eType, bool bActive, GameCore::FixedPoint xCost);
    // XP2 declaration 0x2746770
    GameCore::CivicTypes GetType() const;
    // XP2 declaration 0x297a950
    bool IsActive() const;
    // XP2 declaration 0x2746780
    GameCore::FixedPoint GetCost() const;
    // XP2 declaration 0x27467a0
    const GameCore::Game::CivicList & GetPrereqs() const;
    // XP2 declaration 0x2977450
    void AddPrereq(GameCore::CivicTypes ePrereq);
    // XP2 declaration 0x2977500
    AutoVariableString toString() const;
};

} // namespace GameCore::Game

class AutoVariableString;

#include "CivTech/Libs/String/Common/String_Basic.h"

namespace GameCore::Game {

class GreatWork {
public:
    GameCore::GreatWorkTypes m_eType;
    GameCore::PlayerTypes m_ePlayer;
    int m_iTurnCreated;
    ::String::Basic m_szGreatPersonName;
    // XP2 declaration 0x2977590
    GreatWork();
    // XP2 declaration 0x29775b0
    GreatWork(GameCore::GreatWorkTypes eType, GameCore::PlayerTypes ePlayer, ::String::Basic szGreatPersonName);
    // XP2 declaration 0x2977600
    AutoVariableString toString() const;
};

} // namespace GameCore::Game

namespace GameCore::Game { class GreatWork; }

namespace GameCore::Game {

using GreatWorkList = eastl::vector<GameCore::Game::GreatWork, eastl::allocator>;

} // namespace GameCore::Game

namespace GameCore::Cache::Game { class Culture; }
namespace GameCore::City { class Instance; }
namespace GameCore::Game { class IInstance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/Core/Common/Game_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Game_ComponentAccessor.h"

namespace GameCore::Game { class Culture; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Game::Culture &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Game::Culture &);
}

namespace GameCore::Game {

class Culture : public GameCore::Game::Component::IInstance {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Game::Culture &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Game::Culture &);
    friend class GameCore::Cache::Game::Culture;
protected:
    static uint ms_uiComponentIndex;
    static uint ms_uiComponentID;
private:
    FAutoArchiveClassContainer<GameCore::Game::Culture> m_syncArchive;
    FAutoVariable<eastl::vector<GameCore::Game::CivicNode, eastl::allocator>, GameCore::Game::Culture> m_vCivicNodes;
    FAutoVariable<eastl::vector<GameCore::CivicTypes, eastl::allocator>, GameCore::Game::Culture> m_vActiveCivics;
    FAutoVariable<eastl::vector<GameCore::Game::GreatWork, eastl::allocator>, GameCore::Game::Culture> m_kGreatWorks;
    GameCore::Game::CivicList m_vEmptyPrereqList;
public:
    // XP2 declaration 0x29772c0
    static const GameCore::Game::Culture & Get();
    // XP2 declaration 0x29772e0
    static GameCore::Game::Culture & Edit();
    // XP2 declaration 0x2977300
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x2977380
    static GameCore::Game::Culture * CreateComponent();
    // XP2 declaration 0x2977680
    Culture();
    // XP2 declaration 0x2977850
    // XP2 declaration 0x29778b0
    virtual ~Culture();
    Culture(const GameCore::Game::Culture &);
    GameCore::Game::Culture & operator=(const GameCore::Game::Culture &);
    // XP2 declaration 0x29778d0
    virtual void Initialize(GameCore::Game::IInstance * pkParent);
    // XP2 declaration 0x2977a60
    virtual void Uninitialize();
    // XP2 declaration 0x2977a90
    virtual void Reset();
    // XP2 declaration 0x2977aa0
    virtual void InitializeNewGame();
    // XP2 declaration 0x29782e0
    void InitializePostLoad();
    // XP2 declaration 0x2978310
    bool HasCivic(GameCore::CivicTypes eCivic) const;
    // XP2 declaration 0x29783c0
    uint GetNumCivics() const;
    // XP2 declaration 0x21dffe0
    eastl::vector<GameCore::CivicTypes, eastl::allocator>::const_iterator begin() const;
    // XP2 declaration 0x21dfff0
    eastl::vector<GameCore::CivicTypes, eastl::allocator>::const_iterator end() const;
    // XP2 declaration 0x27467b0
    const GameCore::Game::CivicList & GetActiveCivics() const;
    // XP2 declaration 0x29783d0
    int GetCivicCost(GameCore::CivicTypes eCivic, bool bBaseCostOnly) const;
    // XP2 declaration 0x29785a0
    const GameCore::Game::CivicList & GetCivicPrerequisites(GameCore::CivicTypes eCivic) const;
    // XP2 declaration 0x29785d0
    bool CanAddGreatWork(GameCore::GreatPersonIndividualTypes eGreatPerson) const;
    // XP2 declaration 0x29786b0
    bool CanAddGreatWorkToTile(GameCore::PlayerTypes eOwningPlayer, GameCore::GreatPersonIndividualTypes eGreatPerson, GameCore::PlotCoord kCoord) const;
    // XP2 declaration 0x2978660
    bool HasGreatWorkBeenCreated(GameCore::GreatWorkTypes eWork) const;
    // XP2 declaration 0x2978790
    int FindOrAddGreatWork(GameCore::GreatWorkTypes eGreatWorkType);
    // XP2 declaration 0x2978860
    void AddGreatWorkToTile(const GameCore::Unit::Instance * pkUnit, GameCore::GreatPersonIndividualTypes eGreatPerson, GameCore::PlotCoord kCoord);
    // XP2 declaration 0x2978a70
    GameCore::GreatWorkTypes AddRelic(GameCore::City::Instance * pkCity, GameCore::BuildingTypes eBuilding, int iSlot, GameCore::RelicSource eRelicSource);
    // XP2 declaration 0x29790f0
    int AddArtifactToArchaeologist(GameCore::Unit::Instance * pkUnit, bool bActingPlayer, GameCore::GreatWorkTypes eGreatWorkType);
    // XP2 declaration 0x2979270
    void AddArtifactToBuilding(GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x29793c0
    GameCore::GreatWorkTypes GetFreeGreatWorkForSlot(GameCore::GreatPersonIndividualTypes eGreatPerson, GameCore::GreatWorkSlotTypes eSlot, GameCore::GreatWorkObjectTypes eObject) const;
    // XP2 declaration 0x29794b0
    bool IsValidObjectForSlot(GameCore::GreatWorkSlotTypes eSlot, GameCore::GreatWorkObjectTypes eObject) const;
    // XP2 declaration 0x2979530
    void SetGreatWorkPlayer(int iIndex, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x203b910
    const GameCore::Game::GreatWorkList & GetGreatWorks() const;
private:
    // XP2 declaration 0x2978330
    const GameCore::Game::CivicNode * GetCivicNode(GameCore::CivicTypes eCivic) const;
    // XP2 declaration 0x29795b0
    GameCore::Game::CivicNode * EditCivicNode(GameCore::CivicTypes eCivic);
    // XP2 declaration 0x2977ab0
    void BuildCivics();
    // XP2 declaration 0x2977130
    void ClearCivics();
    // XP2 declaration 0x2977160
    void ValidateCivics();
};

} // namespace GameCore::Game
