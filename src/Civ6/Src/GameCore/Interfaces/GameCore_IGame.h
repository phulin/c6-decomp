#pragma once

#include "CivTech/Libs/Types/Types_GUID.h"

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace GameCore::Game::Reflection { struct Constants1; }
namespace GameCore::Game::Reflection { struct Variants1; }
namespace GameCore::Interfaces { class IGameGreatPeople1; }
namespace GameCore::Interfaces { class IGameNationalParks1; }
namespace GameCore::Interfaces { class IGameReligion1; }
namespace GameCore::Interfaces { class IGameSummary1; }
namespace GameCore::Interfaces { class IMap1; }
namespace GameCore::Interfaces { class IPlayer1; }
namespace GameCore::Interfaces { class IQuestsManager1; }
namespace GameCore::Interfaces { class ITradeManager1; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Interfaces {

class IGame1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c86a90
    static ::Types::GUID GetInterfaceId();
    virtual void Initialize() = 0;
    virtual void Uninitialize() = 0;
    virtual GameCore::Interfaces::ICvUnknown * EditComponent(::Types::GUID) = 0;
    virtual const GameCore::Interfaces::ICvUnknown * GetComponent(::Types::GUID) const = 0;
    virtual void Update() = 0;
    virtual void InitializeCache(bool) = 0;
    virtual void UninitializeCache() = 0;
    virtual void UpdateCache(bool, bool) = 0;
    virtual bool NeedsUpdate() const = 0;
    virtual const GameCore::Interfaces::ITradeManager1 * GetTradeManager() const = 0;
    virtual const GameCore::Interfaces::IGameGreatPeople1 * GetGreatPeople() const = 0;
    virtual const GameCore::Interfaces::IGameNationalParks1 * GetNationalParks() const = 0;
    virtual const GameCore::Interfaces::IQuestsManager1 * GetQuestsManager() const = 0;
    virtual const GameCore::Interfaces::IGameReligion1 * GetReligion() const = 0;
    virtual GameCore::Interfaces::IMap1 * GetMap() = 0;
    virtual const GameCore::Interfaces::IMap1 * GetMap() const = 0;
    virtual GameCore::Interfaces::IPlayer1 * GetPlayer(GameCore::PlayerTypes) = 0;
    virtual const GameCore::Interfaces::IPlayer1 * GetPlayer(GameCore::PlayerTypes) const = 0;
    virtual GameCore::Interfaces::IGameSummary1 * GetGameSummary() = 0;
    virtual const GameCore::Interfaces::IGameSummary1 * GetGameSummary() const = 0;
    virtual bool IsAiProcessing() const = 0;
    virtual bool IsTurnProcessing() const = 0;
    virtual bool IsHumanFirstActivated() const = 0;
    virtual GameCore::PlayerTypes GetPlayerProcessingAutomation() const = 0;
    virtual int GetCurrentPhase() const = 0;
    virtual bool IsAllowStrategicCommands(GameCore::PlayerTypes) const = 0;
    virtual bool IsAllowTacticalCommands(GameCore::PlayerTypes) const = 0;
    virtual int GetCurrentTurn() const = 0;
    virtual bool NeedsTurnAdvance() const = 0;
    virtual int GetMaxTurns() const = 0;
    virtual void SetMaxTurns(int) = 0;
    virtual int GetEndTurn() const = 0;
    virtual const ::Data::TypedVariantMap & GetDynamicProperties() const = 0;
    virtual ::Data::TypedVariantMap & EditDynamicProperties() = 0;
    virtual uint32 GetPhaseTimeLimitForPlayer(GameCore::PlayerTypes, bool) const = 0;
    virtual GameCore::PlayerTypes GetLocalPlayer() const = 0;
    virtual bool ObserverCanSeePlayer(GameCore::PlayerTypes) const = 0;
    virtual void FillCache(GameCore::Game::Reflection::Constants1 *) const = 0;
    virtual void FillCache(GameCore::Game::Reflection::Variants1 *, bool) const = 0;
};

} // namespace GameCore::Interfaces

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c86a90
inline ::Types::GUID IGame1::GetInterfaceId() {
    static const ::Types::GUID id = {0xc20575a9, 0xda08, 0x4ec3, {0xaf, 0xb2, 0xf1, 0x6a, 0xe2, 0xbc, 0x34, 0xbd}};
    return id;
}

} // namespace GameCore::Interfaces
