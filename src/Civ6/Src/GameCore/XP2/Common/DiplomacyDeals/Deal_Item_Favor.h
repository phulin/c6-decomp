#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Diplomacy::Deal { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_DealTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Diplomacy::Deal::Item {

class Favor : public GameCore::Diplomacy::Deal::Item::Instance {
    int m_iAmount;
    static uint ms_uiTypeHash;
public:
    // XP2 declaration 0x2c6feb0
    Favor();
    // XP2 declaration 0x2c70470
    virtual uint GetType() const;
    // XP2 declaration 0x2c6fee0
    virtual void DoTurn(uint dealId);
    // XP2 declaration 0x2c6fef0
    virtual void Enact(uint dealId);
    // XP2 declaration 0x2c70400
    virtual const char * ItemDescription(char * pszBuffer, size_t uiBufferSize) const;
    // XP2 declaration 0x2c6fff0
    virtual GameCore::Diplomacy::Deal::ValidationResult IsValid(const GameCore::Diplomacy::Deal::Instance * deal, GameCore::Diplomacy::Deal::ResultsType * pkResults) const;
    // XP2 declaration 0x2c702b0
    virtual const char * GetValueTypeID(char * pszBuffer, size_t uiBufferSize);
    // XP2 declaration 0x2c702e0
    virtual const char * GetValueTypeNameID(char * pszBuffer, size_t uiBufferSize);
    // XP2 declaration 0x2c703a0
    virtual int GetAmount() const;
    // XP2 declaration 0x2c703b0
    virtual void SetAmount(int iAmount);
    // XP2 declaration 0x2c703c0
    virtual int GetMaxAmount() const;
    // XP2 declaration 0x2c702a0
    virtual GameCore::Diplomacy::Deal::Item::Types GetValueCategory() const;
    // XP2 declaration 0x2c70080
    virtual GameCore::Diplomacy::Deal::Item::Instance & operator=(const GameCore::Diplomacy::Deal::Item::Instance & rhs);
    // XP2 declaration 0x2c70320
    virtual bool IsEquivalent(const GameCore::Diplomacy::Deal::Item::Instance & kItem) const;
    // XP2 declaration 0x2c70350
    virtual bool IsMutuallyExclusiveWith(const GameCore::Diplomacy::Deal::Item::Instance & kItem) const;
    // XP2 declaration 0x2c70480
    virtual bool HasPossibleValues() const;
    // XP2 declaration 0x2c70490
    virtual bool HasPossibleDurations() const;
    // XP2 declaration 0x2c70310
    virtual bool HasPossibleAmounts() const;
    // XP2 declaration 0x2c700d0
    virtual void Read(::Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x2c70110
    virtual void Write(::Serialization::OStream & kSaveTo);
    // XP2 declaration 0x2c70150
    static GameCore::Diplomacy::Deal::Item::Favor * Create();
    // XP2 declaration 0x2c701c0
    static void CreatePossible(const GameCore::Diplomacy::Deal::Instance * pkForDeal, GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, uint uiSubType, GameCore::Diplomacy::Deal::ItemArray & kItems);
    // XP2 declaration 0x2c75f10
    static uint TranslateValueType(uint uiForSubType, uint eValueType);
private:
    // XP2 declaration 0x2c6ff10
    void DoTransfer();
};

inline uint Favor::GetType() const { return ms_uiTypeHash; }
}

namespace GameCore::Diplomacy::Deal::Item {
inline uint Favor::TranslateValueType(uint uiForSubType, uint eValueType) { return eValueType; }
}

// Linux XP2 RVA 0x2c70480
inline bool GameCore::Diplomacy::Deal::Item::Favor::HasPossibleValues() const {
    return false;
}

// Linux XP2 RVA 0x2c70490
inline bool GameCore::Diplomacy::Deal::Item::Favor::HasPossibleDurations() const {
    return false;
}
