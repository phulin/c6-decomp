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

class Gold : public GameCore::Diplomacy::Deal::Item::Instance {
    int m_iAmount;
    static uint ms_uiTypeHash;
public:
    // XP2 declaration 0x2c704a0
    Gold();
    // XP2 declaration 0x2c70ee0
    virtual uint GetType() const;
    // XP2 declaration 0x2c704d0
    virtual void DoTurn(uint dealId);
    // XP2 declaration 0x2c705c0
    virtual void Enact(uint dealId);
    // XP2 declaration 0x2c70e10
    virtual const char * ItemDescription(char * pszBuffer, size_t uiBufferSize) const;
    // XP2 declaration 0x2c707d0
    virtual GameCore::Diplomacy::Deal::ValidationResult IsValid(const GameCore::Diplomacy::Deal::Instance * deal, GameCore::Diplomacy::Deal::ResultsType * pkResults) const;
    // XP2 declaration 0x2c70bf0
    virtual const char * GetValueTypeID(char * pszBuffer, size_t uiBufferSize);
    // XP2 declaration 0x2c70c20
    virtual const char * GetValueTypeNameID(char * pszBuffer, size_t uiBufferSize);
    // XP2 declaration 0x2c70d30
    virtual int GetAmount() const;
    // XP2 declaration 0x2c70d40
    virtual void SetAmount(int iAmount);
    // XP2 declaration 0x2c70d50
    virtual int GetMaxAmount() const;
    // XP2 declaration 0x2c70be0
    virtual GameCore::Diplomacy::Deal::Item::Types GetValueCategory() const;
    // XP2 declaration 0x2c708b0
    virtual GameCore::Diplomacy::Deal::Item::Instance & operator=(const GameCore::Diplomacy::Deal::Item::Instance & rhs);
    // XP2 declaration 0x2c70c70
    virtual bool IsEquivalent(const GameCore::Diplomacy::Deal::Item::Instance & kItem) const;
    // XP2 declaration 0x2c70ca0
    virtual bool IsMutuallyExclusiveWith(const GameCore::Diplomacy::Deal::Item::Instance & kItem) const;
    // XP2 declaration 0x2c70ef0
    virtual bool HasPossibleValues() const;
    // XP2 declaration 0x2c70c50
    virtual bool HasPossibleDurations() const;
    // XP2 declaration 0x2c70c60
    virtual bool HasPossibleAmounts() const;
    // XP2 declaration 0x2c70900
    virtual void Read(::Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x2c70940
    virtual void Write(::Serialization::OStream & kSaveTo);
    // XP2 declaration 0x2c70980
    static GameCore::Diplomacy::Deal::Item::Gold * Create();
    // XP2 declaration 0x2c709f0
    static void CreatePossible(const GameCore::Diplomacy::Deal::Instance * pkForDeal, GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, uint uiSubType, GameCore::Diplomacy::Deal::ItemArray & kItems);
    // XP2 declaration 0x2c75f30
    static uint TranslateValueType(uint uiForSubType, uint eValueType);
private:
    // XP2 declaration 0x2c706c0
    void DoTransfer();
};

inline uint Gold::GetType() const { return ms_uiTypeHash; }
}
namespace GameCore::Diplomacy::Deal::Item {
inline uint Gold::TranslateValueType(uint uiForSubType, uint eValueType) { return eValueType; }
}

// Linux XP2 RVA 0x2c70ef0
inline bool GameCore::Diplomacy::Deal::Item::Gold::HasPossibleValues() const {
    return false;
}
