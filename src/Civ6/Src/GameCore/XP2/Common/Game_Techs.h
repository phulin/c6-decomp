#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game {

using TechList = eastl::vector<GameCore::TechTypes, eastl::allocator>;

} // namespace GameCore::Game

class AutoVariableString;
namespace GameCore::Game { class Techs; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"

namespace GameCore::Game { class TechNode; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Game::TechNode &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Game::TechNode &);
}

namespace GameCore::Game {

class TechNode {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Game::TechNode &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Game::TechNode &);
    friend class Techs;
    GameCore::TechTypes m_eType;
    bool m_bActive;
    GameCore::FixedPoint m_xCost;
    GameCore::Game::TechList m_vPrereqs;
public:
    // XP2 declaration 0x2a2c520
    TechNode();
    // XP2 declaration 0x2a2c550
    TechNode(GameCore::TechTypes eType, bool bActive, GameCore::FixedPoint xCost);
    // XP2 declaration 0x276a270
    GameCore::TechTypes GetType() const;
    // XP2 declaration 0x2a2e460
    bool IsActive() const;
    // XP2 declaration 0x276a280
    GameCore::FixedPoint GetCost() const;
    // XP2 declaration 0x276a2a0
    const GameCore::Game::TechList & GetPrereqs() const;
    // XP2 declaration 0x2a2c580
    void AddPrereq(GameCore::TechTypes ePrereq);
    // XP2 declaration 0x2a2c630
    AutoVariableString toString() const;
};

} // namespace GameCore::Game

namespace GameCore::Cache::Game { class Techs; }
namespace GameCore::Game { class IInstance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Game_ComponentAccessor.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Game { class Techs; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Game::Techs &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Game::Techs &);
}

namespace GameCore::Game {

class Techs : public GameCore::Game::Component::IInstance {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Game::Techs &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Game::Techs &);
    friend class GameCore::Cache::Game::Techs;
protected:
    static uint ms_uiComponentIndex;
    static uint ms_uiComponentID;
private:
    FAutoArchiveClassContainer<GameCore::Game::Techs> m_syncArchive;
    FAutoVariable<eastl::vector<GameCore::Game::TechNode, eastl::allocator>, GameCore::Game::Techs> m_vTechNodes;
    FAutoVariable<eastl::vector<GameCore::TechTypes, eastl::allocator>, GameCore::Game::Techs> m_vActiveTechs;
    GameCore::Game::TechList m_vEmptyPrereqList;
public:
    // XP2 declaration 0x2a2c3f0
    static const GameCore::Game::Techs & Get();
    // XP2 declaration 0x2a2c410
    static GameCore::Game::Techs & Edit();
    // XP2 declaration 0x2a2c430
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x2a2c4b0
    static GameCore::Game::Techs * CreateComponent();
    // XP2 declaration 0x2a2c6c0
    Techs();
    // XP2 declaration 0x2a2c840
    // XP2 declaration 0x2a2c890
    virtual ~Techs();
    Techs(const GameCore::Game::Techs &);
    GameCore::Game::Techs & operator=(const GameCore::Game::Techs &);
    // XP2 declaration 0x2a2c8b0
    virtual void Initialize(GameCore::Game::IInstance * pkParent);
    // XP2 declaration 0x2a2c8c0
    virtual void Uninitialize();
    // XP2 declaration 0x2a2d110
    virtual void Reset();
    // XP2 declaration 0x2a2c8d0
    virtual void InitializeNewGame();
    // XP2 declaration 0x2a2d120
    void InitializePostLoad();
    // XP2 declaration 0x2a2d160
    bool HasTech(GameCore::TechTypes eTech) const;
    // XP2 declaration 0x2a2d150
    uint GetNumTechs() const;
    // XP2 declaration 0x2189530
    eastl::vector<GameCore::TechTypes, eastl::allocator>::const_iterator begin() const;
    // XP2 declaration 0x2189540
    eastl::vector<GameCore::TechTypes, eastl::allocator>::const_iterator end() const;
    // XP2 declaration 0x276a2e0
    const GameCore::Game::TechList & GetActiveTechs() const;
    // XP2 declaration 0x2a2d210
    int GetTechCost(GameCore::TechTypes eTech, bool bBaseCostOnly) const;
    // XP2 declaration 0x2a2d3e0
    const GameCore::Game::TechList & GetTechPrerequisites(GameCore::TechTypes eTech) const;
private:
    // XP2 declaration 0x2a2d180
    const GameCore::Game::TechNode * GetTechNode(GameCore::TechTypes eTech) const;
    // XP2 declaration 0x2a2d460
    GameCore::Game::TechNode * EditTechNode(GameCore::TechTypes eTech);
    // XP2 declaration 0x2a2c8e0
    void BuildTechs();
    // XP2 declaration 0x2a2c260
    void ClearTechs();
    // XP2 declaration 0x2a2c290
    void ValidateTechs();
};

} // namespace GameCore::Game
