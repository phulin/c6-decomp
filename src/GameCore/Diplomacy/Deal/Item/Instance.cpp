#include "GameCore/Diplomacy/Deal/Item/Instance.hpp"
#include "Data/TypedVariant.inl"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Congress/TargetStreams.inl"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Messages/DiplomacyDeal.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "Localization/Functions.hpp"
#include "Platform/String.hpp"
#include "Serialization/Enum.inl"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "String/Buffer.inl"
#include "lua_State.hpp"
#include "au/GameCore/Diplomacy/Deal/Item/Instance.cpp.h"

namespace Data {
Serialization::IStream & operator>>(Serialization::IStream &, TypedVariantMap &);
Serialization::OStream & operator<<(Serialization::OStream &, const TypedVariantMap &);
}

namespace GameCore::Diplomacy::Deal::Item {
const int CurrentVersion_GameCore_Diplomacy_Deal_Item_Instance = 5;
const int CurrentParameterVersion = 1;
}

// Linux XP2 RVA 0x2c6e4d0
bool GameCore::Diplomacy::Deal::Item::Instance::IsBidirectional() const {
    return false;
}

namespace GameCore::Diplomacy::Deal::Item {

// Linux XP2 RVA 0x2c71e20
GameCore::Diplomacy::Deal::ValidationResult Instance::IsValid(
    const GameCore::Diplomacy::Deal::Instance *,
    GameCore::Diplomacy::Deal::ResultsType * pkResults) const {
    if (Player::Manager::GetInstance().IsAlive(m_eFromPlayer) &&
        Player::Manager::GetInstance().IsAlive(m_eToPlayer) &&
        m_eToPlayer != m_eFromPlayer)
        return GameCore::Diplomacy::Deal::ValidationResult::VALID;
    if (pkResults)
        Reporting::AddString(*pkResults, 0x87150719u,
                             Localization::Lookup("LOC_DEAL_INVALID_PLAYER"));
    return GameCore::Diplomacy::Deal::ValidationResult::INVALID;
}

// Linux XP2 RVA 0x2c72030
void Instance::Read(Serialization::IStream & kLoadFrom) {
    int version;
    kLoadFrom >> version;
    kLoadFrom >> m_id;
    Serialization::ReadVersioned(kLoadFrom, m_uiParentID, version, 5, 0);
    Serialization::EnumFromStream(kLoadFrom, m_eType);
    if (version >= 2) kLoadFrom >> m_uiSubType;
    kLoadFrom >> m_iEnactTurn;
    kLoadFrom >> m_iDuration;
    kLoadFrom >> m_eFromPlayer;
    kLoadFrom >> m_eToPlayer;
    kLoadFrom >> m_bFromRenewed;
    kLoadFrom >> m_bToRenewed;
    if (version >= 3) kLoadFrom >> m_bIsLocked;
    Serialization::ReadVersioned(kLoadFrom, m_bIsUnacceptable, version, 4, false);
    if (version >= 2) ReadParameters(kLoadFrom);
}

// Linux XP2 RVA 0x2c72150
void Instance::Write(Serialization::OStream & kSaveTo) {
    kSaveTo << CurrentVersion_GameCore_Diplomacy_Deal_Item_Instance;
    kSaveTo << m_id;
    kSaveTo << m_uiParentID;
    Serialization::EnumToStream(kSaveTo, m_eType);
    kSaveTo << m_uiSubType;
    kSaveTo << m_iEnactTurn;
    kSaveTo << m_iDuration;
    kSaveTo << m_eFromPlayer;
    kSaveTo << m_eToPlayer;
    kSaveTo << m_bFromRenewed;
    kSaveTo << m_bToRenewed;
    kSaveTo << m_bIsLocked;
    kSaveTo << m_bIsUnacceptable;
    WriteParameters(kSaveTo);
}

// Linux XP2 RVA 0x2c72220
void Instance::ReadParameters(Serialization::IStream & kLoadFrom) {
    int version;
    kLoadFrom >> version;
    Data::operator>>(kLoadFrom, m_kParameters);
}

// Linux XP2 RVA 0x2c72250
void Instance::WriteParameters(Serialization::OStream & kSaveTo) {
    kSaveTo << CurrentParameterVersion;
    Data::operator<<(kSaveTo, m_kParameters);
}

// Linux XP2 RVA 0x2c72280
void Instance::SetPossibleTableItems(lua_State * L, GameCore::PlayerTypes aiPlayer) {
    lua_pushinteger(L, GetType());
    lua_setfield(L, -2, "Type");

    lua_pushinteger(L, GetSubType());
    lua_setfield(L, -2, "SubType");

    lua_pushinteger(L, GetDuration());
    lua_setfield(L, -2, "Duration");

    lua_pushinteger(L, GetAmount());
    lua_setfield(L, -2, "MaxAmount");

    Data::TypedVariantMap results;
    const auto validationResult = IsValid(nullptr, &results);
    lua_pushboolean(L, validationResult == GameCore::Diplomacy::Deal::ValidationResult::VALID);
    lua_setfield(L, -2, "IsValid");

    lua_pushinteger(L, static_cast<int>(validationResult));
    lua_setfield(L, -2, "ValidationResult");

    auto * reason = results.FindVariant(0x87150719u);
    if (reason)
        lua_pushstring(L, static_cast<const char *>(*reason));
    else
        lua_pushnil(L);
    lua_setfield(L, -2, "ValidationReason");

    if (aiPlayer != GameCore::PlayerTypes(-1)) {
        lua_pushinteger(L, static_cast<int>(
            Player::Manager::GetInstance().GetPlayer(aiPlayer).GetDiplomaticAI()
                .EvaluateDealItemDesirability(*this)));
        lua_setfield(L, -2, "AiDesirability");
    }
}

// Linux XP2 RVA 0x2c72460
const Instance::ValueType & Instance::GetValueType() const {
    if (const auto * value = m_kParameters.FindVariant(0x234988cfu)) return *value;
    static const ValueType ms_kEmpty(-1);
    return ms_kEmpty;
}

// Linux XP2 RVA 0x2c724f0
void Instance::SetValueType(const ValueType & kValue) {
    m_kParameters.SetVariant(0x234988cfu, kValue);
}

// Linux XP2 RVA 0x2c725c0
bool Instance::IsMutuallyExclusiveWith(const GameCore::Diplomacy::Deal::Item::Instance &) const { return false; }

// Linux XP2 RVA 0x2c72620
bool Instance::ValidateAssociated(GameCore::Diplomacy::Deal::Item::Instance &) const { return true; }

// Linux XP2 RVA 0x2c72630
bool Instance::ValidateAssociated(GameCore::Diplomacy::Deal::ItemPtrArray & kList) const {
    bool valid = true;
    for (auto * item : kList)
        if (item) valid &= ValidateAssociated(*item);
    return valid;
}

// Linux XP2 RVA 0x2c726a0
void Instance::MakeLoggingDescription(char* pszBuffer, uint uiBufferSize) {
    if (!pszBuffer || !uiBufferSize) return;

    String::Buffer<128, String::ASCII> szSubTypeID;
    GetSubTypeID(szSubTypeID.GetBufferWriter(), szSubTypeID.GetBufferSize());
    String::Buffer<128, String::ASCII> szValueTypeID;
    GetValueTypeID(szValueTypeID.GetBufferWriter(), szValueTypeID.GetBufferSize());
    String::Buffer<256, String::ASCII> szDescription;
    ItemDescription(szDescription.GetBufferWriter(), szDescription.GetBufferSize());
    String::Buffer<512, String::ASCII> szCompose;
    szCompose.Format("ID %d, from player %d, to player %d, type %s, subType %d (%s), "
                     "value type %s, amount %d, duration %d",
                     static_cast<int>(GetID()), static_cast<int>(GetFromPlayer()),
                     static_cast<int>(GetToPlayer()), szDescription.c_str(),
                     static_cast<int>(GetSubType()), szSubTypeID.c_str(), szValueTypeID.c_str(),
                     GetAmount(), GetDuration());
    Platform::strncpy(pszBuffer, szCompose.c_str(), uiBufferSize);
    pszBuffer[uiBufferSize - 1] = '\0';
}

} // namespace GameCore::Diplomacy::Deal::Item
