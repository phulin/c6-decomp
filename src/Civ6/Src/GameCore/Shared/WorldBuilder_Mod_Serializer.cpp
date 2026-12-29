#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Serializer.h"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "Reconstruction/inc/GameCore/WorldBuilder/Mod/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Command_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.parts/Manager.inl"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ChangedObjectEntry.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangeHandler.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangedEntry.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueEntry.inl"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/CommonData.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/MapSettings.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/MetaData.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/Manager.auto.inl"

namespace Platform {
int _stricmp(const char*, const char*);
long strtol(const char*, char**, int);
bool StringToGUID(::Types::GUID*, const char*);
bool IsEmptyGUID(const ::Types::GUID&);
} // namespace Platform

namespace GameCore::WorldBuilder::Mod {

// Linux XP2 RVA 0x2d68640
int StringToInt(const char* pszString) {
    return pszString ? static_cast<int>(Platform::strtol(pszString, nullptr, 10)) : 0;
}

// Linux XP2 RVA 0x2d690b0
static void ApplyModMetaData(MetaData& kMetaData, const char* name, const char* value) {
    if (Platform::_stricmp(name, "ID") == 0) {
        ::Types::GUID id;
        if (Platform::StringToGUID(&id, value)) {
            kMetaData.SetID(id);
            WorldBuilder::Manager::GetInstance().SetMod(true);
            if (Platform::IsEmptyGUID(WorldBuilder::Manager::GetInstance().GetID()))
                WorldBuilder::Manager::GetInstance().SetID(id);
        }
    } else if (Platform::_stricmp(name, "Version") == 0) {
        kMetaData.SetVersion(StringToInt(value));
    } else if (Platform::_stricmp(name, "Name") == 0) {
        kMetaData.SetTitle(value);
    } else if (Platform::_stricmp(name, "Type") == 0) {
        kMetaData.SetType(value);
    } else if (Platform::_stricmp(name, "Teaser") == 0) {
        kMetaData.SetTeaser(value);
    } else if (Platform::_stricmp(name, "Description") == 0) {
        kMetaData.SetDescription(value);
    } else if (Platform::_stricmp(name, "Authors") == 0) {
        kMetaData.SetAuthors(value);
    } else if (Platform::_stricmp(name, "SpecialThanks") == 0) {
        kMetaData.SetSpecialThanks(value);
    }
    kMetaData.SetDirty(false);
}

// Linux XP2 RVA 0x2d68ff0
bool ReadModMetaData(IDatabasePtr pkDatabase, MetaData& kMetaData) {
    {
        Database::QueryPtr pQuery(pkDatabase->Query("SELECT Name, Value from ModProperties", -1));
        if (pQuery) {
            bool cleared = false;
            while (pQuery->Step()) {
                if (!cleared) {
                    kMetaData.Clear();
                    cleared = true;
                }
                ApplyModMetaData(kMetaData, pQuery->GetText(0), pQuery->GetText(1));
            }
        }
    }
    kMetaData.SetDirty(false);
    return true;
}

// Linux XP2 RVA 0x2d693f0
static void ApplyModSettings(MapSettings& kMapSettings, const char* name, const char* value) {
    if (Platform::_stricmp(name, "Name") == 0)
        kMapSettings.SetName(value);
    else if (Platform::_stricmp(name, "Description") == 0)
        kMapSettings.SetDescription(value);
    kMapSettings.SetDirty(false);
}

// Linux XP2 RVA 0x2d69250
bool ReadModSettings(IDatabasePtr pkDatabase, MapSettings& kMapSettings) {
    bool cleared = false;
    {
        Database::QueryPtr pQuery(pkDatabase->Query("SELECT ID from ModSettings Where Type = ? LIMIT 1", -1));
        if (pQuery) {
            pQuery->BindText(1, "WorldBuilder", -1);
            if (pQuery->Step()) {
                kMapSettings.Clear();
                cleared = true;
                kMapSettings.SetID(pQuery->GetText(0));
            }
            pQuery->Reset();
        }
    }
    {
        Database::QueryPtr pQuery(
            pkDatabase->Query("SELECT Name, Value from ModSettings_Properties Where Type = ? and ID = ?", -1));
        if (pQuery) {
            pQuery->BindText(1, "WorldBuilder", -1);
            pQuery->BindText(2, kMapSettings.GetID().c_str(), -1);
            while (pQuery->Step()) {
                if (!cleared) {
                    kMapSettings.Clear();
                    cleared = true;
                }
                ApplyModSettings(kMapSettings, pQuery->GetText(0), pQuery->GetText(1));
            }
            pQuery->Reset();
        }
    }
    kMapSettings.SetDirty(false);
    return true;
}

// Linux XP2 RVA 0x2d69450
bool ReadModText(IDatabasePtr pkDatabase, LocalizationStringTable& kLanguageTable) {
    {
        Database::QueryPtr pQuery(pkDatabase->Query("SELECT Language, ID, Value from ModText", -1));
        if (pQuery) {
            bool cleared = false;
            while (pQuery->Step()) {
                if (!cleared) {
                    kLanguageTable.Clear();
                    cleared = true;
                }
                const char* language = pQuery->GetText(0);
                const char* id = pQuery->GetText(1);
                const char* value = pQuery->GetText(2);
                kLanguageTable.Add(language, id, value);
            }
        }
    }
    return true;
}

// Linux XP2 RVA 0x2d69a40
bool Serializer::Read(IDatabasePtr pkDatabase) {
    auto& manager = Manager::GetInstance();
    ReadModMetaData(pkDatabase, manager.EditMetaData());
    ReadModSettings(pkDatabase, manager.EditMapSettings());
    ReadModText(pkDatabase, manager.EditLocalizationStrings());
    return true;
}

} // namespace GameCore::WorldBuilder::Mod
