#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Rules::Players {

enum InstanceKind { PLAYERS = -420199869, };

} // namespace GameCore::Rules::Players

namespace GameCore::City { class Instance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Player { class ComponentID; }
namespace GameCore::Player { class Instance; }
namespace Localization { class String; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Core/Common/Rules_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Rules::Players {

class Instance : public GameCore::Rules::Players::Shared::Instance, public GameCore::Rules::IInstance {
protected:
    uint m_uiLastReadVersion;
public:
    // XP2 declaration 0x2bf13b0
    Instance();
    // XP2 declaration 0x2bf1380
    virtual bool IsKindOf(uint uiType) const;
    // XP2 declaration 0x2bf13a0
    virtual bool IsFinalKindOf(uint uiType) const;
    // XP2 declaration 0x2bf2020
    virtual uint GetID() const;
    // XP2 declaration 0x2bf1400
    virtual void Initialize();
    // XP2 declaration 0x2bf1410
    virtual void InitializePostLoad();
    // XP2 declaration 0x2bf1420
    virtual void Uninitialize();
    // XP2 declaration 0x2bf13e0
    virtual void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x2bf13f0
    virtual void Write(::Serialization::OStream & stream);
    // XP2 declaration 0x2bf1450
    void CityDestroyed(GameCore::Player::Instance * pkPlayer, const GameCore::City::Instance * pkCity);
    // XP2 declaration 0x2bf1460
    void CityLiberated(GameCore::Player::Instance * pkPlayer, const GameCore::City::Instance * pkCity, int iReason);
    // XP2 declaration 0x2bf1580
    bool CanSetOriginalCapital(const GameCore::Player::Instance * pkPlayer, const GameCore::City::Instance * pkToCity);
    // XP2 declaration 0x2bf15b0
    void PlayerDefeated(GameCore::Player::Instance * pkPlayer, GameCore::PlayerTypes player, GameCore::DefeatTypes defeatType);
    // XP2 declaration 0x2bf1820
    bool CanRaze(const GameCore::City::Instance * pkCity, GameCore::PlayerTypes conqueror);
    // XP2 declaration 0x2bf18f0
    Localization::String GetWarmongerLevel(int iWarmongerPoints);
    // XP2 declaration 0x2bf19d0
    bool IsAllowedToWorkFallout(GameCore::PlayerTypes ePlayer, int iPlotIndex);
    // XP2 declaration 0x2bf1a80
    void OnPlotVisibilityChanged(const GameCore::Map::Plot::Instance * pkPlot, const GameCore::Player::Instance * pkPlayer, GameCore::Player::ComponentID kRevealedBy, GameCore::PlayerTypes eGrantedBy, bool bFirstReveal);
    // XP2 declaration 0x2bf1de0
    void PlayerIntroduced(GameCore::PlayerTypes ePlayer, GameCore::PlayerIntroductionTypes eReason);
};

inline uint Instance::GetID() const { return 0xe6f44243; }
}

namespace GameCore::Rules { class IInstance; }
namespace GameCore::Rules::Players { class Instance; }

namespace GameCore::Rules::Players {

// XP2 declaration 0x2bf12f0
GameCore::Rules::IInstance * Create();
// XP2 declaration 0x2bf1370
GameCore::Rules::Players::Instance & Get();

} // namespace GameCore::Rules::Players
