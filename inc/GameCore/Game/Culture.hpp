#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Game { class Culture; }
namespace GameCore::City { class Instance; }
namespace GameCore::Game { class IInstance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FAutoArchiveClassContainer.hpp"
#include "FAutoVariable.hpp"
#include "GameCore/BuildingTypes.hpp"
#include "GameCore/CivicTypes.hpp"
#include "GameCore/Game/CivicList.hpp"
#include "GameCore/Game/CivicNode.hpp"
#include "GameCore/Game/Component/IInstance.hpp"
#include "GameCore/Game/CreateComponentFunc.hpp"
#include "GameCore/Game/GreatWork.hpp"
#include "GameCore/Game/GreatWorkList.hpp"
#include "GameCore/GreatPersonIndividualTypes.hpp"
#include "GameCore/GreatWorkObjectTypes.hpp"
#include "GameCore/GreatWorkSlotTypes.hpp"
#include "GameCore/GreatWorkTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/RelicSource.hpp"
#include "uint.hpp"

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
    virtual ~Culture() = default;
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
