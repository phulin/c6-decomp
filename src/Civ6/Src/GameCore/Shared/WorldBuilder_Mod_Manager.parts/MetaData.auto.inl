#pragma once
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
namespace GameCore::WorldBuilder::Mod {
inline MetaData::MetaData()
    : m_uiVersion(1) {
    Clear();
}
}
#include "Reconstruction/inc/Localization/String.hpp"
inline uint GameCore::WorldBuilder::Mod::MetaData::GetVersion() const {
    return m_uiVersion;
}
namespace GameCore::WorldBuilder::Mod {
inline ::Types::GUID MetaData::GetID() const {
    return m_id;
}
}
namespace GameCore::WorldBuilder::Mod {
inline const ::String::BasicU8 & MetaData::GetTitle() const {
    return m_szTitle;
}
}
namespace GameCore::WorldBuilder::Mod {
inline const ::String::BasicU8 & MetaData::GetType() const {
    return m_szType;
}
}
namespace GameCore::WorldBuilder::Mod {
inline const ::String::BasicU8 & MetaData::GetTeaser() const {
    return m_szTeaser;
}
}
namespace GameCore::WorldBuilder::Mod {
inline const ::String::BasicU8 & MetaData::GetDescription() const {
    return m_szDescription;
}
}
namespace GameCore::WorldBuilder::Mod {
inline const ::String::BasicU8 & MetaData::GetAuthors() const {
    return m_szAuthors;
}
}
namespace GameCore::WorldBuilder::Mod {
inline const ::String::BasicU8 & MetaData::GetSpecialThanks() const {
    return m_szSpecialThanks;
}
}
