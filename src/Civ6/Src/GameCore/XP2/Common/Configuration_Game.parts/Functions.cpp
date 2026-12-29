#include "Reconstruction/inc/GameCore/Configuration/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Reconstruction/inc/GameCore/Configuration/Player/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "au/GameCore/Configuration/Game/Functions.cpp.h"

namespace Data {
::Serialization::IStream& operator>>(::Serialization::IStream&, TypedVariantMap&);
}

namespace GameCore::Configuration::Game {

// Linux XP2 RVA 0x28e5630
const Instance& GetInstance() {
    return *Context::Globals::GetConfiguration();
}

// Linux XP2 RVA 0x28e5640
Instance& EditInstance() {
    return *Context::Globals::EditConfiguration();
}

// Linux XP2 RVA 0x28e5a10
::Serialization::IStream& operator>>(
    ::Serialization::IStream& loadFrom, Instance& writeTo) {
    int iVersion;
    loadFrom >> iVersion;
    writeTo.AllocateMap();
    Data::operator>>(loadFrom, *writeTo.m_pkRootVariants);
    writeTo.Initialize();

    uint uiCount;
    loadFrom >> uiCount;
    if (uiCount > 0) {
        for (auto& kPlayerConfig : writeTo.m_aPlayerConfigurations) {
            loadFrom >> kPlayerConfig;
            if (--uiCount == 0) break;
        }
    }

    writeTo.UpdatePlayerLists();
    writeTo.UpdateMissingTeams();
    return loadFrom;
}

} // namespace GameCore::Configuration::Game
