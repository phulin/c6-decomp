#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantManager; }
namespace Data { class TypedVariantMap; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Diplomacy::Action {

class Instance {
    GameCore::Diplomacy::Action::Types::Type m_eType;
    uint m_eSubType;
    GameCore::PlayerTypes m_eFromPlayer;
    GameCore::PlayerTypes m_eToPlayer;
    uint m_uiOptionFlags;
    GameCore::Diplomacy::AI::AiStateInformation m_xAiState;
public:
    // XP2 declaration 0x290e1b0
    // XP2 declaration 0x290e1c0
    virtual ~Instance();
    // XP2 declaration 0x206f8f0
    GameCore::Diplomacy::Action::Types::Type GetType() const;
    void SetType(GameCore::Diplomacy::Action::Types::Type);
    // XP2 declaration 0x206f920
    uint GetSubType() const;
    // XP2 declaration 0x2910570
    void SetSubType(uint eSubType);
    // XP2 declaration 0x206f930
    GameCore::PlayerTypes GetFromPlayer() const;
    // XP2 declaration 0x290e8c0
    void SetFromPlayer(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x290e8a0
    GameCore::PlayerTypes GetToPlayer() const;
    // XP2 declaration 0x290e8d0
    void SetToPlayer(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29155a0
    uint GetFlags() const;
    // XP2 declaration 0x29155e0
    void SetFlags(uint uiFlags);
    // XP2 declaration 0x290f370
    const GameCore::Diplomacy::AI::AiStateInformation & GetAiState() const;
    // XP2 declaration 0x290f380
    void SetAiState(const GameCore::Diplomacy::AI::AiStateInformation & info);
    // XP2 declaration 0x290e8b0
    bool ShowUI() const;
    void ShowUI(bool);
    virtual bool IsValid() const = 0;
    // XP2 declaration 0x290e1d0
    virtual void Process() = 0;
    // XP2 declaration 0x290e1e0
    virtual bool TestProcess(::Data::TypedVariantMap * pkResults) const;
    // XP2 declaration 0x290e1f0
    virtual void ToVariants(::Data::TypedVariantMap & kMap) const;
    // XP2 declaration 0x290e2a0
    virtual void FromVariants(const ::Data::TypedVariantMap & kMap);
    // XP2 declaration 0x290e390
    static void Register();
    // XP2 declaration 0x290e440
    static ::Data::TypedVariantManager & GetVariantManager();
protected:
    // XP2 declaration 0x290e120
    Instance();
    // XP2 declaration 0x290e150
    Instance(GameCore::Diplomacy::Action::Types::Type eType);
    // XP2 declaration 0x290e180
    Instance(GameCore::Diplomacy::Action::Types::Type eType, uint eSubType);
};

} // namespace GameCore::Diplomacy::Action
