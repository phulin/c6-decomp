#pragma once

#include <cstddef>
#include <memory>
#include <EASTL/vector.h>

namespace Data { class TypedVariantMap; }

namespace GameCore::Diplomacy::Deal {

using ResultsType = ::Data::TypedVariantMap;

} // namespace GameCore::Diplomacy::Deal

namespace GameCore::Diplomacy::Deal::Item { class Instance; }

namespace GameCore::Diplomacy::Deal {

using ItemRef = std::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >;

} // namespace GameCore::Diplomacy::Deal

namespace GameCore::Diplomacy::Deal::Item { class Instance; }

namespace GameCore::Diplomacy::Deal {

using ItemArray = eastl::vector<std::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>;

} // namespace GameCore::Diplomacy::Deal

namespace GameCore::Diplomacy::Deal::Item { class Instance; }

namespace GameCore::Diplomacy::Deal {

using ItemPtrArray = eastl::vector<GameCore::Diplomacy::Deal::Item::Instance *, eastl::allocator>;

} // namespace GameCore::Diplomacy::Deal

namespace GameCore::Diplomacy::Deal::Item { class Instance; }

namespace GameCore::Diplomacy::Deal {

using ConstItemPtrArray = eastl::vector<const GameCore::Diplomacy::Deal::Item::Instance *, eastl::allocator>;

using ItemIDArray = eastl::vector<unsigned int, eastl::allocator>;

} // namespace GameCore::Diplomacy::Deal

namespace Data { class TypedVariant; }
namespace GameCore::Diplomacy::Deal { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }
struct lua_State;

#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_DealTypes.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Diplomacy::Deal::Item {

class Instance {
    using ParameterSet = ::Data::TypedVariantMap;
public:
    using ValueType = ::Data::TypedVariant;
protected:
    GameCore::Diplomacy::Deal::Instance * m_pkParentDeal;
    uint m_id;
    uint m_uiParentID;
    GameCore::Diplomacy::Deal::Item::Types m_eType;
    uint m_uiSubType;
    int m_iEnactTurn;
    int m_iDuration;
    GameCore::PlayerTypes m_eFromPlayer;
    GameCore::PlayerTypes m_eToPlayer;
    GameCore::Diplomacy::Deal::Item::Instance::ParameterSet m_kParameters;
    bool m_bFromRenewed;
    bool m_bToRenewed;
    bool m_bIsLocked;
    bool m_bIsUnacceptable;
public:
    // XP2 declaration 0x2c71d10
    Instance();
    // XP2 declaration 0x2c71d80
    // XP2 declaration 0x2c71da0
    virtual ~Instance();
    virtual uint GetType() const = 0;
    // XP2 declaration 0x2c6db30
    virtual uint GetSubType() const;
    // XP2 declaration 0x2c71db0
    virtual void SetSubType(uint uiSubType);
    // XP2 declaration 0x2c72520
    virtual const char * GetSubTypeID(char * pszBuffer, size_t uiBufferSize) const;
    // XP2 declaration 0x2c72530
    virtual const char * GetSubTypeNameID(char * pszBuffer, size_t uiBufferSize) const;
    // XP2 declaration 0x2c6a0d0
    uint GetID() const;
    // XP2 declaration 0x2c6a130
    void SetID(uint uiID);
    // XP2 declaration 0x2c6a220
    uint GetParentID() const;
    // XP2 declaration 0x2c6fe60
    void SetParentID(uint uiID);
    // XP2 declaration 0x2c71ec0
    void SetParent(const GameCore::Diplomacy::Deal::Item::Instance * pkParent);
    // XP2 declaration 0x2c71ee0
    const GameCore::Diplomacy::Deal::Item::Instance * GetParent() const;
    // XP2 declaration 0x2c71f00
    GameCore::Diplomacy::Deal::Item::Instance * EditParent();
    // XP2 declaration 0x2c71f20
    uint GetParentType() const;
    // XP2 declaration 0x2c6a210
    bool IsChild() const;
    // XP2 declaration 0x2c73a00
    const GameCore::Diplomacy::Deal::Instance * GetDeal() const;
    GameCore::Diplomacy::Deal::Instance * EditDeal();
    // XP2 declaration 0x2c6a110
    void SetDeal(GameCore::Diplomacy::Deal::Instance * pkParentDeal);
    // XP2 declaration 0x206f240
    GameCore::PlayerTypes GetFromPlayer() const;
    // XP2 declaration 0x206f250
    GameCore::PlayerTypes GetToPlayer() const;
    // XP2 declaration 0x2c71dc0
    GameCore::PlayerTypes GetOtherPlayer(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2ca9910
    void SetFromPlayer(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2ca9920
    void SetToPlayer(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2c6dab0
    void SetPlayers(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer);
    // XP2 declaration 0x2b9c950
    int GetEnactedTurn() const;
    // XP2 declaration 0x2c6a200
    bool IsEnacted() const;
    // XP2 declaration 0x2c72990
    int GetEndTurn() const;
    // XP2 declaration 0x206f330
    int GetDuration() const;
    // XP2 declaration 0x2c71ff0
    void SetDuration(int iDuration);
    // XP2 declaration 0x2c71fc0
    virtual int GetAmount() const;
    // XP2 declaration 0x2c72000
    virtual void SetAmount(int iAmount);
    // XP2 declaration 0x2c71fd0
    virtual int GetMaxAmount() const;
    // XP2 declaration 0x2c71fe0
    virtual int GetMinAmount() const;
    // XP2 declaration 0x2c72460
    virtual const GameCore::Diplomacy::Deal::Item::Instance::ValueType & GetValueType() const;
    // XP2 declaration 0x2c724f0
    virtual void SetValueType(const GameCore::Diplomacy::Deal::Item::Instance::ValueType & kValue);
    // XP2 declaration 0x2c72540
    virtual const char * GetValueTypeID(char * pszBuffer, size_t uiBufferSize);
    // XP2 declaration 0x2c72550
    virtual const char * GetValueTypeNameID(char * pszBuffer, size_t uiBufferSize);
    // XP2 declaration 0x2c72510
    virtual GameCore::Diplomacy::Deal::Item::Types GetValueCategory() const;
    // XP2 declaration 0x2c6e4d0
    virtual bool IsBidirectional() const;
    // XP2 declaration 0x2c71dd0
    virtual bool IsExpired() const;
    // XP2 declaration 0x2c71e20
    virtual GameCore::Diplomacy::Deal::ValidationResult IsValid(const GameCore::Diplomacy::Deal::Instance * deal, GameCore::Diplomacy::Deal::ResultsType * pkResults) const;
    virtual void DoTurn(uint) = 0;
    // XP2 declaration 0x2c72010
    virtual void Enact(uint dealId) = 0;
    // XP2 declaration 0x2c6db40
    virtual void PostEnact(uint dealId);
    virtual const char * ItemDescription(char *, size_t) const = 0;
    // XP2 declaration 0x2c726a0
    virtual void MakeLoggingDescription(char * pszBuffer, uint uiBufferSize);
    // XP2 declaration 0x2c6db50
    virtual bool IsLocked() const;
    // XP2 declaration 0x2c6db60
    virtual void SetLocked(bool bState);
    // XP2 declaration 0x2c6db70
    virtual void OnRemoveFromDeal(GameCore::Diplomacy::Deal::Instance * pkParentDeal);
    // XP2 declaration 0x2c6db80
    virtual bool IsUnacceptable() const;
    // XP2 declaration 0x2c6db90
    virtual void SetUnacceptable(bool bState);
    virtual bool HasPossibleValues() const = 0;
    virtual bool HasPossibleDurations() const = 0;
    virtual bool HasPossibleAmounts() const = 0;
    // XP2 declaration 0x2c72440
    virtual const GameCore::Diplomacy::Deal::Item::Instance::ParameterSet & GetParameters() const;
    // XP2 declaration 0x2c72450
    virtual GameCore::Diplomacy::Deal::Item::Instance::ParameterSet & EditParameters();
    // XP2 declaration 0x2c72560
    virtual bool IsEquivalent(const GameCore::Diplomacy::Deal::Item::Instance & kItem) const;
    // XP2 declaration 0x2c725c0
    virtual bool IsMutuallyExclusiveWith(const GameCore::Diplomacy::Deal::Item::Instance & kItem) const;
    // XP2 declaration 0x2c725d0
    virtual void MakeAssociated(GameCore::Diplomacy::Deal::ItemArray & kList) const;
    // XP2 declaration 0x2c725e0
    virtual bool IsAssociatedWith(const GameCore::Diplomacy::Deal::Item::Instance & kItem) const;
    // XP2 declaration 0x2c72620
    virtual bool ValidateAssociated(GameCore::Diplomacy::Deal::Item::Instance & kItem) const;
    // XP2 declaration 0x2c72630
    virtual bool ValidateAssociated(GameCore::Diplomacy::Deal::ItemPtrArray & kList) const;
    // XP2 declaration 0x2c71f40
    virtual GameCore::Diplomacy::Deal::Item::Instance & operator=(const GameCore::Diplomacy::Deal::Item::Instance & rhs) = 0;
    // XP2 declaration 0x2c72030
    virtual void Read(::Serialization::IStream & kLoadFrom) = 0;
    // XP2 declaration 0x2c72150
    virtual void Write(::Serialization::OStream & kSaveTo) = 0;
    // XP2 declaration 0x2c72280
    virtual void SetPossibleTableItems(lua_State * L, GameCore::PlayerTypes aiPlayer);
protected:
    // XP2 declaration 0x2c72220
    virtual void ReadParameters(::Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x2c72250
    virtual void WriteParameters(::Serialization::OStream & kSaveTo);
};

} // namespace GameCore::Diplomacy::Deal::Item

namespace GameCore::Diplomacy::Deal::Item { class Instance; }

namespace GameCore::Diplomacy::Deal::Item {

using CreateFunc = GameCore::Diplomacy::Deal::Item::Instance *();

} // namespace GameCore::Diplomacy::Deal::Item

namespace GameCore::Diplomacy::Deal { class Instance; }

namespace GameCore::Diplomacy::Deal::Item {

using CreatePossibleFunc = void (const GameCore::Diplomacy::Deal::Instance *, GameCore::PlayerTypes, GameCore::PlayerTypes, uint, ItemArray &);

using TranslateValueTypeFunc = uint (uint, uint);

// Linux XP2 RVA 0x2ca9910
inline void Instance::SetFromPlayer(PlayerTypes ePlayer) {
    m_eFromPlayer = ePlayer;
}

// Linux XP2 RVA 0x2ca9920
inline void Instance::SetToPlayer(PlayerTypes ePlayer) {
    m_eToPlayer = ePlayer;
}

// Linux XP2 RVA 0x206f330
inline int Instance::GetDuration() const { return m_iDuration; }

// Linux XP2 RVA 0x206f240
inline PlayerTypes Instance::GetFromPlayer() const { return m_eFromPlayer; }

// Linux XP2 RVA 0x206f250
inline PlayerTypes Instance::GetToPlayer() const { return m_eToPlayer; }

// Linux XP2 RVA 0x2c6dab0
inline void Instance::SetPlayers(PlayerTypes eFromPlayer, PlayerTypes eToPlayer) {
    m_eFromPlayer = eFromPlayer;
    m_eToPlayer = eToPlayer;
}

// Linux XP2 RVA 0x2c6a0d0
inline uint Instance::GetID() const { return m_id; }

// Linux XP2 RVA 0x2c6fe60
inline void Instance::SetParentID(uint uiID) { m_uiParentID = uiID; }

} // namespace GameCore::Diplomacy::Deal::Item

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
namespace GameCore::Diplomacy::Deal::Item {
inline void Instance::SetID(uint uiID) { m_id = uiID; }
}
namespace GameCore::Diplomacy::Deal::Item {
inline uint Instance::GetParentID() const { return m_uiParentID; }
}
namespace GameCore::Diplomacy::Deal::Item {
inline const Deal::Instance* Instance::GetDeal() const { return m_pkParentDeal; }
}
namespace GameCore::Diplomacy::Deal::Item {
inline void Instance::SetDeal(Deal::Instance* pkParentDeal) { m_pkParentDeal = pkParentDeal; }
}
namespace GameCore::Diplomacy::Deal::Item {
inline int Instance::GetEnactedTurn() const { return m_iEnactTurn; }
}
namespace GameCore::Diplomacy::Deal::Item {
inline bool Instance::IsChild() const { return m_uiParentID != 0; }
}
namespace GameCore::Diplomacy::Deal::Item {
inline bool Instance::IsEnacted() const { return m_iEnactTurn >= 0; }
}
namespace GameCore::Diplomacy::Deal::Item {
inline int Instance::GetEndTurn() const { return m_iEnactTurn + m_iDuration; }
}

namespace GameCore::Diplomacy::Deal::Item {
inline void Instance::PostEnact(uint dealId) {}
}
namespace GameCore::Diplomacy::Deal::Item {
inline bool Instance::IsLocked() const { return m_bIsLocked; }
}
namespace GameCore::Diplomacy::Deal::Item {
inline void Instance::SetLocked(bool bState) { m_bIsLocked = bState; }
}
namespace GameCore::Diplomacy::Deal::Item {
inline void Instance::OnRemoveFromDeal(Deal::Instance* pkParentDeal) {}
}
namespace GameCore::Diplomacy::Deal::Item {
inline bool Instance::IsUnacceptable() const { return m_bIsUnacceptable; }
}
namespace GameCore::Diplomacy::Deal::Item {
inline void Instance::SetUnacceptable(bool bState) { m_bIsUnacceptable = bState; }
}

namespace GameCore::Diplomacy::Deal::Item {

// Linux XP2 RVA 0x2c6db30
inline uint Instance::GetSubType() const { return m_uiSubType; }

} // namespace GameCore::Diplomacy::Deal::Item

// Linux XP2 RVA 0x2c6e4d0
inline bool GameCore::Diplomacy::Deal::Item::Instance::IsBidirectional() const {
    return false;
}
