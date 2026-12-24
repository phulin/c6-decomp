#include "GameCore/WorldBuilder/Mod/MetaData.hpp"
#include "GameCore/WorldBuilder/ChangedObjectEntry.hpp"
#include "GameCore/WorldBuilder/ValueChangedEntry.hpp"
#include "Types/guid_t.hpp"

namespace Platform {
void ClearGUID(::Types::GUID &);
}

// Linux XP2 RVA 0x2d69ac0
uint GameCore::WorldBuilder::Mod::MetaData::GetVersion() const {
    return m_uiVersion;
}

namespace GameCore::WorldBuilder::Mod {

// Linux XP2 RVA 0x2d67390
MetaData::MetaData()
    : m_uiVersion(1) {
    Clear();
}

// Linux XP2 RVA 0x2d67460
void MetaData::Clear() {
    m_uiVersion = 1;
    Platform::ClearGUID(m_id);
    m_szType = "WorldBuilderMap";
    m_szTitle.Empty();
    m_szTeaser.Empty();
    m_szDescription.Empty();
    m_szAuthors.Empty();
    m_szSpecialThanks.Empty();
}

// Linux XP2 RVA 0x2d69ab0
::Types::GUID MetaData::GetID() const {
    return m_id;
}

// Linux XP2 RVA 0x2d69ad0
const ::String::BasicU8 & MetaData::GetTitle() const {
    return m_szTitle;
}

// Linux XP2 RVA 0x2d69ae0
const ::String::BasicU8 & MetaData::GetType() const {
    return m_szType;
}

// Linux XP2 RVA 0x2d69af0
const ::String::BasicU8 & MetaData::GetTeaser() const {
    return m_szTeaser;
}

// Linux XP2 RVA 0x2d69b00
const ::String::BasicU8 & MetaData::GetDescription() const {
    return m_szDescription;
}

// Linux XP2 RVA 0x2d69b10
const ::String::BasicU8 & MetaData::GetAuthors() const {
    return m_szAuthors;
}

// Linux XP2 RVA 0x2d69b20
const ::String::BasicU8 & MetaData::GetSpecialThanks() const {
    return m_szSpecialThanks;
}

} // namespace GameCore::WorldBuilder::Mod
