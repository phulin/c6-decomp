#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"

#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"

#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

#include "Civ6/Src/GameCore/Shared/Optional.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "CivTech/Libs/String/Common/String_Base.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/String/Common/String_Buffer.h"

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "CivTech/Libs/Types/Types_Array.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "CivTech/Libs/Database/include/Database_Interfaces.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

// The legacy pillage migration uses the shared boolean vector subscript.
extern template bool& Types::Vector<bool, Types::LinearAlloc::Default<1, 0>>::operator[](size_t);

namespace Serialization {

static const int CurrentVersion = 4;

} // namespace Serialization

#include "CivTech/Libs/AutoVariable/ToString_CommonTypes.h"

#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"

#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"

#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"

#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"

#include "Civ6/Src/GameCore/Shared/Utilities.h"

#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"

#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_XP2.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"

#include "Civ6/Src/GameCore/Shared/Random.h"

#include "Civ6/Src/GameCore/Shared/SharedParameters.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCoreTypes_Conversion.h"

#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"

#include "CivTech/Libs/Types/Types_BlockAllocator.h"

#include "CivTech/Libs/Types/Types_HashTable.h"

#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"

#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"

#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"

#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"

#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"

#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Rules_Movement.h"

#include "Civ6/Src/GameCore/XP2/Common/Rules_Districts.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Rules_Appeal.h"

namespace Serialization {

// Linux XP2 RVA 0x2884a40
OStream& operator<<(OStream& stream, const GameCore::City::Districts& value) {
    GameCore::Definitions::GetDistrictDefinitions();
    stream << CurrentVersion;
    stream << value.m_kDistricts;
    stream << value.m_iExtraDistricts;
    return stream;
}

// Linux XP2 RVA 0x2884a90
IStream& operator>>(IStream& stream, GameCore::City::Districts& value) {
    const auto& definitions = GameCore::Definitions::GetDistrictDefinitions();
    value.InitializeLists();

    int version;
    stream >> version;
    stream >> value.m_kDistricts;
    ReadVersioned(stream, value.m_iExtraDistricts, version, 2, 0);

    if (version == 3) {
        Types::Vector<bool, Types::LinearAlloc::Default<1, 0>> pillaged;
        const int districtCount =
            GameCore::Definitions::GetDistrictDefinitions().GetCount();
        pillaged.clear();
        pillaged.resize(districtCount, false);
        ReadIndexHashArrayVersioned(stream, pillaged.begin(), definitions,
                                    version, 3, false);

        auto& districts = value.EditPlayer().EditDistricts();
        for (GameCore::City::Districts::DistrictIDList::const_iterator it = value.m_kDistricts.begin();
             it != value.m_kDistricts.end(); ++it) {
            auto* district = districts.Find(*it);
            if (district)
                district->SetPillaged(pillaged[static_cast<std::size_t>(district->GetType())]);
        }
    }
    return stream;
}

} // namespace Serialization

namespace GameCore::City {

// Linux XP2 RVA 0x2884c70
Districts::Districts() : m_pCity(nullptr) {}

// Linux XP2 RVA 0x2884cb0
Districts::~Districts() { DestroyAll(); }

// Linux XP2 RVA 0x2884d90
void Districts::Initialize(GameCore::City::Instance * pCity) {
    m_pCity = pCity;
    m_iExtraDistricts = 0;
    InitializeLists();
}

bool Districts::AreAnyPillaged(GameCore::DistrictTypes eDistrictType) const {
    auto& owner = GetOwnerDistricts();
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        auto* district = owner.Find(*it);
        if (district && district->GetCityID() == GetCity().GetID() &&
            district->GetType() == eDistrictType && district->IsPillaged()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2884c20
void Districts::InitializeLists() {
    Definitions::GetDistrictDefinitions().GetCount();
}

// Linux XP2 RVA 0x2884dd0
const GameCore::Player::Instance & Districts::GetPlayer() const {
    return Player::Manager::Get().GetPlayer(GetCity().GetOwner());
}

// Linux XP2 RVA 0x2884c30
GameCore::Player::Instance & Districts::EditPlayer() {
    return Player::Manager::Edit().EditPlayer(GetCity().GetOwner());
}

// Linux XP2 RVA 0x2884e10
GameCore::District::Instance * Districts::Create(GameCore::PlotCoord kLocation, GameCore::DistrictTypes eDistrictType, bool bComplete, bool bOriginalCompletion) {
    auto* district = EditOwnerDistricts().Create(kLocation, eDistrictType, m_pCity.edit());
    if (district) {
        m_kDistricts.push_back(district->GetID());
        CManager::EditAttributes(kLocation).SetDistrict(district->GetID());
        district->SetComplete(bComplete, bOriginalCompletion);
    }
    return district;
}

// Linux XP2 RVA 0x2884f30
void Districts::Destroy(GameCore::District::Instance * pkDistrict) {
    if (!pkDistrict) return;

    pkDistrict->MarkForDelete();
    Reporting::Event::Send(0xfdf12323u, pkDistrict->GetComponentID(),
        pkDistrict->GetLocation(), 0, 0);

    auto& player = EditPlayer();
    if (!Context::Globals::IsShuttingDown()) {
        player.GetSignals().OnDistrictDestroyed.Dispatch(pkDistrict);
        if (auto* game = Context::Globals::GetGame())
            game->GetSignals().OnDistrictDestroyed.Dispatch(pkDistrict);
    }

    CManager::EditAttributes(pkDistrict->GetLocation()).SetDistrict(0xffffffffu);
    const auto& definitions = Definitions::GetDistrict_XP2Definitions();
    const auto* districtXP2 = definitions.Find(pkDistrict->GetTypeHash());
    if (districtXP2 && districtXP2->IsCanal()) {
        auto* plot = Context::Globals::EditMap()->EditPlot(pkDistrict->GetLocation());
        if (plot->HasCityAttributes())
            plot->EditCityAttributes().SetDomainValid(GameCore::DomainMask::DOMAIN_MASK_SEA, false);
    }

    const auto id = pkDistrict->GetID();
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        if (*it == id) {
            m_kDistricts.erase(it);
            break;
        }
    }

    pkDistrict->GetType();
    player.EditDistricts().Destroy(pkDistrict);
}

// Linux XP2 RVA 0x28850e0
void Districts::RemoveDistrict(GameCore::DistrictTypes eDistrictType) {
    RemoveDistrict(EditDistrict(eDistrictType));
}

// Linux XP2 RVA 0x2885100
void Districts::RemoveDistrict(GameCore::District::Instance * pkDistrict) {
    if (!pkDistrict) return;
    if (pkDistrict->IsComplete()) {
        BuildingTypeArray buildings;
        GetCity().GetBuildings().GetBuildingsAtLocation(pkDistrict->GetPlot()->GetIndex(), buildings);
        for (auto building : buildings) EditCity().EditBuildings().RemoveBuilding(building);
        EditCity().EditBuildQueue().OnDistrictRemoved(pkDistrict);
        Destroy(pkDistrict);
    } else {
        EditCity().EditBuildQueue().OnDistrictRemoved(pkDistrict);
    }
}

// Linux XP2 RVA 0x2884cf0
void Districts::DestroyAll() {
    if (m_pCity != nullptr) {
        auto& owner = EditOwnerDistricts();
        while (m_kDistricts.size()) {
            if (auto* district = owner.Find(m_kDistricts.back())) Destroy(district);
            else m_kDistricts.pop_back();
        }
    }
}

// Linux XP2 RVA 0x28852c0
GameCore::District::Instance * Districts::Find(GameCore::IDType id) const {
    return GetOwnerDistricts().Find(id);
}

// Linux XP2 RVA 0x28852f0
const GameCore::District::Instance * Districts::GetDistrict(GameCore::DistrictTypes eDistrictType, bool bAllowReplacements) const {
    eDistrictType = Types::GetIndex(eDistrictType);
    if (eDistrictType != DistrictTypes::NO_DISTRICT) {
        const auto & kPlayerDistricts = GetOwnerDistricts();
        for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
            const auto * pkDistrict = kPlayerDistricts.Find(*it);
            if (!pkDistrict) {
                return nullptr;
            } else if (pkDistrict->GetType() == eDistrictType) {
                return pkDistrict;
            } else if (bAllowReplacements && Rules::Districts::Get().AreSameOrReplacement(pkDistrict->GetType(), eDistrictType)) {
                return pkDistrict;
            }
        }
    }
    return nullptr;
}

// Linux XP2 RVA 0x2885230
GameCore::District::Instance * Districts::EditDistrict(GameCore::DistrictTypes eDistrictType) {
    eDistrictType = Types::GetIndex(eDistrictType);
    if (eDistrictType != DistrictTypes::NO_DISTRICT) {
        auto & kPlayerDistricts = EditOwnerDistricts();
        for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
            auto * pkDistrict = kPlayerDistricts.Find(*it);
            if (pkDistrict && pkDistrict->GetType() == eDistrictType) {
                return pkDistrict;
            }
        }
    }
    return nullptr;
}

// Linux XP2 RVA 0x28853c0
int Districts::GetPrereqDistrictPlotID(GameCore::DistrictTypes eDistrictType) const {
    eDistrictType = Types::GetIndex(eDistrictType);
    if (eDistrictType != DistrictTypes::NO_DISTRICT) {
        const auto & kPlayerDistricts = GetOwnerDistricts();
        for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
            auto * pkDistrict = kPlayerDistricts.Find(*it);
            if (pkDistrict) {
                if (pkDistrict->IsComplete()) {
                    if (Rules::Districts::Get().AreSameOrReplacement(pkDistrict->GetType(), eDistrictType)) {
                        return pkDistrict->GetPlot()->GetIndex();
                    }
                }
            }
        }
    }
    return -1;
}

// Linux XP2 RVA 0x2885490
AutoVariableString Districts::toString() const {
    AutoVariableString text("m_kDistricts=");
    text << m_kDistricts;
    return text;
}

// Linux XP2 RVA 0x28854e0
int Districts::GetNumDistricts(bool bIgnoreInternal, bool bMustBeComplete, bool bMustHavePopulationRequirement, bool bMustBeSpecialty, bool bNotPillaged) const {
#ifndef _MSC_VER
    const auto & districts = Definitions::GetDistrictDefinitions();
#endif
    int iReturnValue = 0;
    auto & kPlayerDistricts = GetOwnerDistricts();
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        auto * pkDistrict = kPlayerDistricts.Find(*it);
        if (pkDistrict) {
#ifdef _MSC_VER
            const Definition::District* pkDefinition = pkDistrict->GetDefinition();
            if (!bIgnoreInternal || (pkDefinition && !pkDefinition->IsInternalOnly())) {
                if (!bMustBeComplete || pkDistrict->IsComplete()) {
                    if (!bMustHavePopulationRequirement || (pkDefinition && pkDefinition->IsRequiresPopulation())) {
#else
            if (!bIgnoreInternal || !districts.At(uint(pkDistrict->GetType()))->IsInternalOnly()) {
                if (!bMustBeComplete || pkDistrict->IsComplete()) {
                    if (!bMustHavePopulationRequirement || districts.At(uint(pkDistrict->GetType()))->IsRequiresPopulation()) {
#endif
                        if (!bMustBeSpecialty || pkDistrict->IsSpecialty()) {
                            if (!bNotPillaged || !pkDistrict->IsPillaged()) {
                                ++iReturnValue;
                            }
                        }
                    }
                }
            }
        }
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2885620
int Districts::GetNumAllowedDistricts() const {
    const int required = Context::Globals::GetParameters()->DISTRICT_POPULATION_REQUIRED_PER();
    if (required < 1) return 1;
    return (required + GetCity().GetPopulation() - 1) / required + m_iExtraDistricts;
}

// Linux XP2 RVA 0x2885670
int Districts::GetNumDistrictsOfType(GameCore::DistrictTypes eDistrictType, bool bMustBeComplete, bool bAllowReplacements) const {
    int iReturnValue = 0;
    eDistrictType = Types::GetIndex(eDistrictType);
    if (eDistrictType != DistrictTypes::NO_DISTRICT) {
        const auto & kPlayerDistricts = GetOwnerDistricts();
        for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
            const auto * pkDistrict = kPlayerDistricts.Find(*it);
            if (pkDistrict) {
                if (!bMustBeComplete || pkDistrict->IsComplete()) {
                    if (pkDistrict->GetType() == eDistrictType) {
                        ++iReturnValue;
                    } else if (bAllowReplacements && Rules::Districts::Get().AreSameOrReplacement(pkDistrict->GetType(), eDistrictType)) {
                        ++iReturnValue;
                    }
                }
            }
        }
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2885790
bool Districts::HasDistrict(GameCore::DistrictTypes eDistrictType, bool bMustBeComplete, bool bAllowReplacements) const {
    eDistrictType = Types::GetIndex(eDistrictType);
    if (eDistrictType != DistrictTypes::NO_DISTRICT) {
        const auto & kPlayerDistricts = GetOwnerDistricts();
        for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
            auto * pkDistrict = kPlayerDistricts.Find(*it);
            if (!pkDistrict) {
                return false;
            }
            if (pkDistrict->GetType() == eDistrictType) {
                if (!bMustBeComplete || pkDistrict->IsComplete()) {
                    return true;
                }
            } else if (bAllowReplacements && Rules::Districts::Get().AreSameOrReplacement(pkDistrict->GetType(), eDistrictType)) {
                if (!bMustBeComplete || pkDistrict->IsComplete()) {
                    return true;
                }
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2885870
bool Districts::IsComplete(GameCore::DistrictTypes eDistrictType, GameCore::PlotCoord kLocation) const {
    if (GameCore::Types::GetIndex(eDistrictType) == DistrictTypes::NO_DISTRICT) return false;
    const auto* district = GetDistrictAt(kLocation);
    if (district) return district->IsComplete();
    return false;
}

// Linux XP2 RVA 0x2885930
bool Districts::IsComplete(const GameCore::District::Instance * pkDistrict) const {
    if (pkDistrict) return pkDistrict->IsComplete();
    return false;
}

// Linux XP2 RVA 0x2885940
bool Districts::IsPillaged(GameCore::DistrictTypes eDistrictType, GameCore::PlotCoord kLocation) const {
    if (GameCore::Types::GetIndex(eDistrictType) == DistrictTypes::NO_DISTRICT) return false;
    const auto* district = GetDistrictAt(kLocation);
    if (district) return IsPillaged(district);
    return false;
}

// Linux XP2 RVA 0x2885980
bool Districts::IsPillaged(const GameCore::District::Instance * pkDistrict) const {
    if (pkDistrict) return pkDistrict->IsPillaged();
    return false;
}

// Linux XP2 RVA 0x2885990
bool Districts::AreAllPillaged(GameCore::DistrictTypes eDistrictType) const {
    bool found = false;
    auto& owner = GetOwnerDistricts();
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        auto* district = owner.Find(*it);
        if (district && district->GetCityID() == GetCity().GetID() && district->GetType() == eDistrictType) {
            if (!district->IsPillaged()) return false;
            found = true;
        }
    }
    return found;
}

// Linux XP2 RVA 0x2885b20
void Districts::SetPillaged(GameCore::DistrictTypes eDistrictType, GameCore::PlotCoord kLocation, bool bPillaged, GameCore::PlayerTypes ePillagingPlayerForNotification, GameCore::CityTransferTypes eByCityTransferType) {
    if (Types::GetIndex(eDistrictType) == DistrictTypes::NO_DISTRICT) return;
    if (auto* district = EditDistrictAt(kLocation))
        SetPillaged(district, bPillaged, ePillagingPlayerForNotification, eByCityTransferType);
}

// Linux XP2 RVA 0x2885c00
void Districts::SetPillaged(GameCore::District::Instance * pkDistrict, bool bPillaged,
    GameCore::PlayerTypes ePillagingPlayerForNotification, GameCore::CityTransferTypes eByCityTransferType) {
    if (!pkDistrict) return;

    const auto districtType = pkDistrict->GetType();
    pkDistrict->SetPillaged(bPillaged);

    bool bCanal = false;
    const auto& districts = Definitions::GetDistrictDefinitions();
    const auto* pkDef = districts.Find(static_cast<uint>(districtType));
    if (pkDef) {
        const auto& districtsXP2 = Definitions::GetDistrict_XP2Definitions();
        const auto* pkXP2Def = districtsXP2.Find(pkDef->GetDistrictTypeHash());
        if (pkXP2Def && pkXP2Def->IsCanal()) {
            bCanal = true;
        }
    }

    const int percent = EditCity().EditBuildQueue().OnDistrictPillagedStateChanged(pkDistrict);
    if (bPillaged) {
        if (bCanal) {
            auto* pkPlot = Context::Globals::EditMap()->EditPlot(pkDistrict->GetLocation());
            pkPlot->EditCityAttributes().SetDomainValid(GameCore::DomainMask::DOMAIN_MASK_SEA, false);
        }

        if (Context::Globals::GetGame() && eByCityTransferType == GameCore::CityTransferTypes(-1))
            Context::Globals::GetGame()->GetSignals().OnDistrictPillaged.Dispatch(pkDistrict);

        if (ePillagingPlayerForNotification != GameCore::PlayerTypes::NO_PLAYER) {
            auto& player = Context::Globals::GetPlayer(ePillagingPlayerForNotification);
            const auto* notificationDistrict = Definitions::GetDistrictDefinitions().At(static_cast<uint>(districtType));
            if (notificationDistrict) {
                auto message = Localization::Lookup("LOC_NOTIFICATION_DISTRICT_PILLAGED_MESSAGE");
                auto summary = Localization::Lookup("LOC_NOTIFICATION_DISTRICT_PILLAGED_SUMMARY");
                summary << notificationDistrict->GetName();
                summary << GetCity().GetName();
                summary << player.GetCivilizationDescription();
                Reporting::Notification::Send(GetCity().GetOwner(),
                    0xcfc1e1c, pkDistrict->GetLocation(), message, summary);
            }
        }
    } else {
        if (bCanal) {
            auto* pkPlot = Context::Globals::EditMap()->EditPlot(pkDistrict->GetLocation());
            pkPlot->EditCityAttributes().SetDomainValid(GameCore::DomainMask::DOMAIN_MASK_SEA, true);
        }

        Game::Fallout::Manager::GetInstance().RemoveFallout(pkDistrict->GetPlot()->GetIndex());

        if (Context::Globals::GetGame() && eByCityTransferType == GameCore::CityTransferTypes(-1))
            Context::Globals::GetGame()->GetSignals().OnDistrictRepaired.Dispatch(pkDistrict);
    }

    Reporting::Event::Send(Reporting::Event::Type(0x6d7163b0u, 0x51330671u), pkDistrict->GetComponentID(),
        pkDistrict->GetLocation(), static_cast<int>(districtType), percent);
    Rules::Appeal::Get().Update(pkDistrict->GetLocation());
}

// Linux XP2 RVA 0x2885f70
bool Districts::IsContaminated(GameCore::DistrictTypes eDistrictType) const {
    const auto index = Types::GetIndex(eDistrictType);
    if (index != DistrictTypes::NO_DISTRICT) {
        auto& owner = GetOwnerDistricts();
        for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
            auto* district = owner.Find(*it);
            if (district && district->GetType() == index && IsContaminated(district)) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2886000
bool Districts::IsContaminated(const GameCore::District::Instance * pkDistrict) const {
    if (pkDistrict) {
        const int turnsRemaining = Game::Fallout::Manager::Get().GetFalloutTurnsRemaining(
            pkDistrict->GetPlot()->GetIndex());
        if (turnsRemaining > 0) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2886040
bool Districts::IsOccupiedByEnemy(GameCore::DistrictTypes eDistrictType) const {
    const auto index = Types::GetIndex(eDistrictType);
    if (index != DistrictTypes::NO_DISTRICT) {
        const auto* pkDistrict = GetDistrict(index, false);
        if (pkDistrict != nullptr) {
            return Rules::Movement::Get().IsOccupiedByEnemy(pkDistrict->GetOwner(), pkDistrict->GetPlot()->GetIndex(), true);
        }
    }
    return false;
}

// Linux XP2 RVA 0x28860b0
bool Districts::IsOccupiedByEnemy(const GameCore::District::Instance * pkDistrict) const {
    if (pkDistrict)
        return Rules::Movement::Get().IsOccupiedByEnemy(
            pkDistrict->GetOwner(), pkDistrict->GetPlot()->GetIndex(), true);
    return false;
}

// Linux XP2 RVA 0x2886100
bool Districts::HasPrereqDistrict(GameCore::DistrictTypes eDistrictType) const {
    return GetPrereqDistrictPlotID(eDistrictType) != -1;
}

// Linux XP2 RVA 0x2886110
bool Districts::HasPrereqDistrictAt(GameCore::DistrictTypes eDistrictType, int iPlotIndex) const {
    const auto index = Types::GetIndex(eDistrictType);
    if (index != DistrictTypes::NO_DISTRICT) {
        auto& owner = GetOwnerDistricts();
        for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
            auto* district = owner.Find(*it);
            if (district && Rules::Districts::Get().AreSameOrReplacement(district->GetType(), index) &&
                district->GetPlot()->GetIndex() == iPlotIndex) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x28861c0
bool Districts::HasPrereqDistrictAt(GameCore::DistrictTypes eDistrictType, const GameCore::PlotCoord & kLocation) const {
    return HasPrereqDistrictAt(eDistrictType, Context::Globals::GetMap()->GetPlotIndex(kLocation));
}

// Linux XP2 RVA 0x28861f0
bool Districts::HasDistrictOfMilitaryDomain(GameCore::DomainTypes eDomain) const {
    const auto& definitions = Definitions::GetDistrictDefinitions();
    const auto& owner = GetOwnerDistricts();
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        const auto* district = owner.Find(*it);
        if (!district || !district->IsComplete()) continue;
        const auto hash = definitions.At(uint(district->GetType()))->GetMilitaryDomainHash();
        if (Definition::Utility::NameToDomainType(int(hash)) == eDomain) return true;
    }
    return false;
}

// Linux XP2 RVA 0x28862a0
const GameCore::District::Instance * Districts::GetDistrictAt(int iPlotIndex) const {
    auto& owner = GetOwnerDistricts();
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        auto* district = owner.Find(*it);
        if (district && Context::Globals::GetMap()->GetPlotIndex(district->GetLocation()) == iPlotIndex) return district;
    }
    return nullptr;
}

// Linux XP2 RVA 0x28858b0
const GameCore::District::Instance * Districts::GetDistrictAt(const GameCore::PlotCoord & kLocation) const {
    auto& owner = GetOwnerDistricts();
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        auto* district = owner.Find(*it);
        if (district && kLocation == district->GetLocation()) return district;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2886330
GameCore::District::Instance * Districts::EditDistrictAt(int iPlotIndex) {
    auto& owner = EditOwnerDistricts();
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        auto* district = owner.Find(*it);
        if (district && Context::Globals::GetMap()->GetPlotIndex(district->GetLocation()) == iPlotIndex) return district;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2885b80
GameCore::District::Instance * Districts::EditDistrictAt(const GameCore::PlotCoord & kLocation) {
    auto& owner = EditOwnerDistricts();
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        auto* district = owner.Find(*it);
        if (district && kLocation == district->GetLocation()) return district;
    }
    return nullptr;
}

// Linux XP2 RVA 0x28863c0
const GameCore::District::Instance * Districts::GetDistrictByID(GameCore::Player::ComponentID::IDType id) const {
    return GetOwnerDistricts().Find(id);
}

// Linux XP2 RVA 0x28863e0
GameCore::District::Instance * Districts::EditDistrictByID(GameCore::Player::ComponentID::IDType id) {
    return EditOwnerDistricts().Find(id);
}

// Linux XP2 RVA 0x2886400
const GameCore::District::Instance * Districts::GetDistrictByIndex(uint uiIndex) const {
    if (uiIndex < m_kDistricts.size()) return GetOwnerDistricts().Find(m_kDistricts.at(uiIndex));
    return nullptr;
}

// Linux XP2 RVA 0x2886450
GameCore::District::Instance * Districts::EditDistrictByIndex(uint uiIndex) {
    if (uiIndex < m_kDistricts.size()) {
        auto& ownerDistricts = EditOwnerDistricts();
        const auto districtType = m_kDistricts.at(uiIndex);
        return ownerDistricts.Find(districtType);
    }
    return nullptr;
}

// Linux XP2 RVA 0x28864a0
const GameCore::District::Instance * Districts::GetNext(GameCore::City::Districts::MatchNextFunction kFunc, uint uiWantIndex) const {
    const auto& owner = Player::Manager::GetInstance().GetPlayer(GetCity().GetOwner()).GetDistricts();
    const GameCore::District::Instance* result = nullptr;
    uint matched = 0;
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        auto* district = owner.Find(*it);
        if (district && kFunc(district)) {
            if (matched == uiWantIndex) {
                result = district;
                break;
            }
            ++matched;
        }
    }
    return result;
}

// Linux XP2 RVA 0x2886570
const GameCore::District::Instance * Districts::GetNext(GameCore::DistrictTypes eDistrictType, GameCore::City::Districts::MatchNextFunction kFunc, uint uiWantIndex) const {
    const auto& owner = Player::Manager::GetInstance().GetPlayer(GetCity().GetOwner()).GetDistricts();
    const GameCore::District::Instance* result = nullptr;
    uint matched = 0;
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        auto* district = owner.Find(*it);
        if (district && district->GetType() == eDistrictType && kFunc(district)) {
            if (matched == uiWantIndex) {
                result = district;
                break;
            }
            ++matched;
        }
    }
    return result;
}

// Linux XP2 RVA 0x2886660
const GameCore::District::Instance * Districts::GetNext(GameCore::DistrictTypes eDistrictType, uint uiWantIndex) const {
    const GameCore::District::Instance* result = nullptr;
    uint matched = 0;
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        auto* district = Player::Manager::GetInstance().GetPlayer(GetCity().GetOwner()).GetDistricts().Find(*it);
        if (district && district->GetType() == eDistrictType) {
            if (matched == uiWantIndex) {
                result = district;
                break;
            }
            ++matched;
        }
    }
    return result;
}

// Linux XP2 RVA 0x2886730
GameCore::District::Instance * Districts::EditNext(GameCore::City::Districts::MatchNextFunction kFunc, uint uiWantIndex) {
    const auto& owner = Player::Manager::GetInstance().GetPlayer(GetCity().GetOwner()).GetDistricts();
    GameCore::District::Instance* result = nullptr;
    uint matched = 0;
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        auto* district = owner.Find(*it);
        if (district && kFunc(district)) {
            if (matched == uiWantIndex) {
                result = district;
                break;
            }
            ++matched;
        }
    }
    return result;
}

// Linux XP2 RVA 0x2886800
GameCore::District::Instance * Districts::EditNext(GameCore::DistrictTypes eDistrictType, GameCore::City::Districts::MatchNextFunction kFunc, uint uiWantIndex) {
    const auto& owner = Player::Manager::GetInstance().GetPlayer(GetCity().GetOwner()).GetDistricts();
    GameCore::District::Instance* result = nullptr;
    uint matched = 0;
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        auto* district = owner.Find(*it);
        if (district && district->GetType() == eDistrictType && kFunc(district)) {
            if (matched == uiWantIndex) {
                result = district;
                break;
            }
            ++matched;
        }
    }
    return result;
}

// Linux XP2 RVA 0x28868f0
GameCore::District::Instance * Districts::EditNext(GameCore::DistrictTypes eDistrictType, uint uiWantIndex) {
    GameCore::District::Instance* result = nullptr;
    uint matched = 0;
    for (auto it = m_kDistricts.begin(); it != m_kDistricts.end(); ++it) {
        auto* district = Player::Manager::GetInstance().GetPlayer(GetCity().GetOwner()).GetDistricts().Find(*it);
        if (district && district->GetType() == eDistrictType) {
            if (matched == uiWantIndex) {
                result = district;
                break;
            }
            ++matched;
        }
    }
    return result;
}

// Linux XP2 RVA 0x28869c0
GameCore::City::Districts::MatchNextFunction Districts::GetMatchPillaged() const {
    return [this](const District::Instance* district) { return IsPillaged(district); };
}

// Linux XP2 RVA 0x28869f0
GameCore::City::Districts::MatchNextFunction Districts::GetMatchContaminated() const {
    return [this](const District::Instance* district) { return IsContaminated(district); };
}

// Linux XP2 RVA 0x2886a20
GameCore::City::Districts::MatchNextFunction Districts::GetMatchOccupiedByEnemy() const {
    return [this](const District::Instance* district) { return IsOccupiedByEnemy(district); };
}

// Linux XP2 RVA 0x28852e0
const GameCore::Player::Districts & Districts::GetOwnerDistricts() const {
    return GetPlayer().GetDistricts();
}

// Linux XP2 RVA 0x2884ed0
GameCore::Player::Districts & Districts::EditOwnerDistricts() {
    return EditPlayer().EditDistricts();
}

} // namespace GameCore::City

// Linux XP2 RVA 0x2886a50
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::Districts & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::City {

GameCore::District::Instance * Districts::Create(int iX, int iY, GameCore::DistrictTypes eDistrictType, bool bComplete, bool bOriginalCompletion) {
    return Create(PlotCoord(iX, iY), eDistrictType, bComplete, bOriginalCompletion);
}

} // namespace GameCore::City
