#include "Civ6/Src/GameCore/XP2/Common/Player_Formations.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"

namespace Serialization {

static const int CurrentVersion = 1;

// Linux XP2 RVA 0x2b04d70
OStream& operator<<(OStream& stream, const GameCore::Player::Formations& value) {
    stream << CurrentVersion;
    stream << value.m_kFormations;
    return stream;
}

// Linux XP2 RVA 0x2b04da0
IStream& operator>>(IStream& stream, GameCore::Player::Formations& value) {
    int version;
    stream >> version;
    stream >> value.m_kFormations;
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b04e10
void Formations::Uninitialize() { Reset(); }

// Linux XP2 RVA 0x2b04dd0
Formations::Formations(GameCore::Player::Instance * pkParent)
    : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x2b04e00
void Formations::Initialize(GameCore::Player::Instance * pkParent) {
    m_pkParent = pkParent;
}

// Linux XP2 RVA 0x2b04e20
GameCore::Formation::Instance * Formations::Create(const uint iUnitID) {
    GameCore::Formation::Instance * formation;
    const GameCore::IDType id = m_kFormations.Add(&formation);
    if (formation) {
        formation->Initialize(m_pkParent);
        const GameCore::PlayerTypes ownerID = m_pkParent->GetID();
        CopyAssignment(formation->m_id, id);
        CopyAssignment(formation->m_eOwner, ownerID);
        formation->AddUnit(iUnitID);
        formation->GetAutoArchive().SetID(formation->GetComponentID().GetBits());
    }
    return formation;
}

// Linux XP2 RVA 0x2b04ed0
GameCore::Formation::Instance * Formations::CreateAt(GameCore::IDType listID) {
    return m_kFormations.AddAt(listID);
}

// Linux XP2 RVA 0x2b04f10
GameCore::Formation::Instance * Formations::Find(GameCore::IDType id) const {
    return m_kFormations.Find(id);
}

// Linux XP2 RVA 0x2b04ee0
void Formations::Destroy(Formation::Instance* formation) {
    if (formation) {
        const auto id = formation->GetID();
        m_kFormations.Remove(id);
    }
}

Formations::~Formations() = default;
}

namespace GameCore::Player {

// Linux XP2 RVA 0x2b04df0
void Formations::Reset() { m_kFormations.Clear(); }

} // namespace GameCore::Player
