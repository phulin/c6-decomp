#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Diplomacy::Deal { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }
struct lua_State;

#include "Civ6/Src/GameCore/Interfaces/GameCore_DealTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_DealTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_DealTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Diplomacy::Deal::Item {

class Agreements : public GameCore::Diplomacy::Deal::Item::Instance {
    static uint ms_uiTypeHash;
public:
    // XP2 declaration 0x2c6b0a0
    Agreements();
    // XP2 declaration 0x2c6b0c0
    // XP2 declaration 0x2c6b260
    virtual ~Agreements();
    // XP2 declaration 0x2c6db20
    virtual uint GetType() const;
    // XP2 declaration 0x2c6d1b0
    virtual const char * GetSubTypeID(char * pszBuffer, size_t uiBufferSize) const;
    // XP2 declaration 0x2c6d1f0
    virtual const char * GetSubTypeNameID(char * pszBuffer, size_t uiBufferSize) const;
    // XP2 declaration 0x2c6b280
    virtual void DoTurn(uint dealId);
    // XP2 declaration 0x2c6b380
    virtual void Enact(uint dealId);
    // XP2 declaration 0x2c6b6e0
    virtual const char * ItemDescription(char * pszBuffer, size_t uiBufferSize) const;
    // XP2 declaration 0x2c6b7c0
    virtual GameCore::Diplomacy::Deal::ValidationResult IsValid(const GameCore::Diplomacy::Deal::Instance * deal, GameCore::Diplomacy::Deal::ResultsType * pkResults) const;
    // XP2 declaration 0x2c6bad0
    virtual bool IsStillValid() const;
    // XP2 declaration 0x2c6bc90
    virtual bool IsBidirectional() const;
    // XP2 declaration 0x2c6bcc0
    virtual bool IsEquivalent(const GameCore::Diplomacy::Deal::Item::Instance & kItem) const;
    // XP2 declaration 0x2c6bd30
    virtual bool IsMutuallyExclusiveWith(const GameCore::Diplomacy::Deal::Item::Instance & kItem) const;
    // XP2 declaration 0x2c6d230
    virtual const char * GetValueTypeID(char * pszBuffer, size_t uiBufferSize);
    // XP2 declaration 0x2c6d2d0
    virtual const char * GetValueTypeNameID(char * pszBuffer, size_t uiBufferSize);
    // XP2 declaration 0x2c6d190
    virtual GameCore::Diplomacy::Deal::Item::Types GetValueCategory() const;
    // XP2 declaration 0x2c6d3f0
    virtual bool HasPossibleValues() const;
    // XP2 declaration 0x2c6d440
    virtual bool HasPossibleDurations() const;
    // XP2 declaration 0x2c6d450
    virtual bool HasPossibleAmounts() const;
    // XP2 declaration 0x2c6d460
    virtual void MakeAssociated(GameCore::Diplomacy::Deal::ItemArray & kList) const;
    // XP2 declaration 0x2c6d840
    virtual bool IsAssociatedWith(const GameCore::Diplomacy::Deal::Item::Instance & kItem) const;
    // XP2 declaration 0x2c6d900
    virtual bool ValidateAssociated(GameCore::Diplomacy::Deal::Item::Instance & kItem) const;
    // XP2 declaration 0x2c6bf20
    virtual GameCore::Diplomacy::Deal::Item::Instance & operator=(const GameCore::Diplomacy::Deal::Item::Instance & rhs);
    // XP2 declaration 0x2c6bd80
    virtual void Read(::Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x2c6bdc0
    virtual void Write(::Serialization::OStream & kSaveTo);
    // XP2 declaration 0x2c6cf40
    virtual void SetPossibleTableItems(lua_State * L, GameCore::PlayerTypes aiPlayer);
    // XP2 declaration 0x206f6f0
    GameCore::Diplomacy::Deal::Item::AgreementTypes GetAgreementType() const;
    // XP2 declaration 0x2c6bf10
    void SetAgreementType(GameCore::Diplomacy::Deal::Item::AgreementTypes eAgreementType);
    // XP2 declaration 0x2c6bf60
    static GameCore::Diplomacy::Deal::Item::Agreements * Create();
    // XP2 declaration 0x2c6c0f0
    static void CreatePossible(const GameCore::Diplomacy::Deal::Instance * pkForDeal, GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, uint uiSubType, GameCore::Diplomacy::Deal::ItemArray & kItems);
    // XP2 declaration 0x2c6bfd0
    static const GameCore::Diplomacy::Deal::Item::Agreements * Find(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::Deal::Item::AgreementTypes eType);
    // XP2 declaration 0x2c6d170
    static uint TranslateValueType(uint uiForSubType, uint eValueType);
private:
    // XP2 declaration 0x2c6b100
    void Revoke();
    // XP2 declaration 0x2c6bde0
    virtual void ReadParameters(::Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x2c6be80
    virtual void WriteParameters(::Serialization::OStream & kSaveTo);
};

} // namespace GameCore::Diplomacy::Deal::Item
