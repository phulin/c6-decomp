#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Diplomacy::Deal { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }
struct lua_State;

#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_DealTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Diplomacy::Deal::Item {

class Captive : public GameCore::Diplomacy::Deal::Item::Instance {
    static uint ms_uiTypeHash;
public:
    // XP2 declaration 0x2c6dba0
    Captive();
    // XP2 declaration 0x2c6dc50
    // XP2 declaration 0x2c6dc60
    virtual ~Captive();
    // XP2 declaration 0x2c6e4c0
    virtual uint GetType() const;
    // XP2 declaration 0x2c6dc80
    virtual void DoTurn(uint dealId);
    // XP2 declaration 0x2c6dc90
    virtual void Enact(uint dealId);
    // XP2 declaration 0x2c6e460
    virtual const char * ItemDescription(char * pszBuffer, size_t uiBufferSize) const;
    // XP2 declaration 0x2c6de20
    virtual GameCore::Diplomacy::Deal::ValidationResult IsValid(const GameCore::Diplomacy::Deal::Instance * deal, GameCore::Diplomacy::Deal::ResultsType * pkResults) const;
    // XP2 declaration 0x2c6e350
    virtual void SetValueType(const GameCore::Diplomacy::Deal::Item::Instance::ValueType & kValue);
    // XP2 declaration 0x2c6e390
    virtual const char * GetValueTypeID(char * pszBuffer, size_t uiBufferSize);
    // XP2 declaration 0x2c6e450
    virtual const char * GetValueTypeNameID(char * pszBuffer, size_t uiBufferSize);
    // XP2 declaration 0x2c6e340
    virtual GameCore::Diplomacy::Deal::Item::Types GetValueCategory() const;
    // XP2 declaration 0x2c6e4e0
    virtual bool HasPossibleValues() const;
    // XP2 declaration 0x2c6e4f0
    virtual bool HasPossibleDurations() const;
    // XP2 declaration 0x2c6e500
    virtual bool HasPossibleAmounts() const;
    // XP2 declaration 0x2c6df90
    virtual bool IsEquivalent(const GameCore::Diplomacy::Deal::Item::Instance & kItem) const;
    // XP2 declaration 0x2c6dfd0
    virtual bool IsMutuallyExclusiveWith(const GameCore::Diplomacy::Deal::Item::Instance & kItem) const;
    // XP2 declaration 0x2c6df50
    virtual GameCore::Diplomacy::Deal::Item::Instance & operator=(const GameCore::Diplomacy::Deal::Item::Instance & rhs);
    // XP2 declaration 0x2c6dfe0
    virtual void Read(::Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x2c6e070
    virtual void Write(::Serialization::OStream & kSaveTo);
    // XP2 declaration 0x2c6e250
    virtual void SetPossibleTableItems(lua_State * L, GameCore::PlayerTypes aiPlayer);
    // XP2 declaration 0x2c6e490
    int GetCapturedSpyIndex() const;
    // XP2 declaration 0x2c6dbf0
    void SetCapturedSpyIndex(int iIndex);
    // XP2 declaration 0x2c6e090
    static GameCore::Diplomacy::Deal::Item::Captive * Create();
    // XP2 declaration 0x2c6e100
    static void CreatePossible(const GameCore::Diplomacy::Deal::Instance * pkForDeal, GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, uint uiSubType, GameCore::Diplomacy::Deal::ItemArray & kItems);
    // XP2 declaration 0x2c6e4b0
    static uint TranslateValueType(uint uiForSubType, uint eValueType);
};

inline int Captive::GetCapturedSpyIndex() const { return static_cast<int>(GetValueType()); }
}
namespace GameCore::Diplomacy::Deal::Item {
inline uint Captive::GetType() const { return ms_uiTypeHash; }
}

namespace GameCore::Diplomacy::Deal::Item {
inline uint Captive::TranslateValueType(uint uiForSubType, uint eValueType) { return eValueType; }
}

// Linux XP2 RVA 0x2c6e4e0
inline bool GameCore::Diplomacy::Deal::Item::Captive::HasPossibleValues() const {
    return true;
}

// Linux XP2 RVA 0x2c6e4f0
inline bool GameCore::Diplomacy::Deal::Item::Captive::HasPossibleDurations() const {
    return false;
}

// Linux XP2 RVA 0x2c6e500
inline bool GameCore::Diplomacy::Deal::Item::Captive::HasPossibleAmounts() const {
    return false;
}
