#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_District_EventStream.h"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Cache/ReflectedIDContainer.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27d13d0
Districts::Districts(GameCore::Cache::Player::Instance * pkParent)
    : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x27d1490
void Districts::Uninitialize() {
    m_kDistricts.Clear();
}

// Linux XP2 RVA 0x27d15f0
GameCore::Cache::District::Instance * Districts::Find(GameCore::IDType id) const {
    return m_kDistricts.Find(id);
}

Districts::~Districts() = default;
}

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27d14a0
void Districts::Update(const GameCore::Player::Districts * pkPlayerDistricts, bool bUpdateChildObjects, bool bSyncCheck) {
    auto end = pkPlayerDistricts->End();
    auto begin = pkPlayerDistricts->Begin();
    while (begin != end) {
        auto& value = *begin;
        auto* addAt = m_kDistricts.AddAt(value.GetID());
        addAt->Update(&value, bUpdateChildObjects, bSyncCheck);
        ++begin;
    }
}

// Linux XP2 RVA 0x27d1560
void Districts::Update(const GameCore::Cache::District::EventStream::Entry & kEventEntry, bool bUpdateChildObjects) {
    if (kEventEntry.m_eCommand != static_cast<GameCore::Cache::District::EventStream::Command>(2)) {
        if (kEventEntry.m_eCommand != static_cast<GameCore::Cache::District::EventStream::Command>(1)) {
            if (kEventEntry.m_eCommand == static_cast<GameCore::Cache::District::EventStream::Command>(0)) {
                m_kDistricts.AddAt(kEventEntry.m_kConstants.m_id)->Update(kEventEntry, bUpdateChildObjects);
                GameCore::Cache::Context::EditMap().Update(kEventEntry);
                return;
            }
            return;
        }
        m_kDistricts.Remove(kEventEntry.m_kConstants.m_id);
        GameCore::Cache::Context::EditMap().Update(kEventEntry);
        return;
    }
    auto* value = m_kDistricts.Find(kEventEntry.m_kConstants.m_id);
    if (!value) {
        auto* addAt = m_kDistricts.AddAt(kEventEntry.m_kConstants.m_id);
        if (addAt) {
            addAt->Update(kEventEntry, bUpdateChildObjects);
            GameCore::Cache::Context::EditMap().Update(kEventEntry);
            return;
        }
        return;
    }
    value->Update(kEventEntry, bUpdateChildObjects);
    GameCore::Cache::Context::EditMap().Update(kEventEntry);
}

// Linux XP2 RVA 0x27d13f0
void Districts::Initialize(const GameCore::Player::Districts * pkPlayerDistricts, bool bInitailizeChildObjects) {
    auto end = pkPlayerDistricts->End();
    auto begin = pkPlayerDistricts->Begin();
    while (begin != end) {
        auto& value = *begin;
        auto* addAt = m_kDistricts.AddAt(value.GetID());
        addAt->Initialize(&value, bInitailizeChildObjects);
        ++begin;
    }
}

} // namespace GameCore::Cache::Player
