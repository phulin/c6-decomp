#include "GameCore/City/Operations/Build.hpp"
#include "AutoVariableString.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Operations/Manager.hpp"
#include "GameCore/City/Operations/Operation.hpp"
#include "GameCore/City/Operations/Request.hpp"
#include "GameCore/City/Operations/XP2/Build.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Messages/CityOperation.hpp"
#include "GameCore/Player/OldPromiseData_Do_Not_Use.hpp"
#include "GameCore/Player/PromiseData.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "Platform/Memory.hpp"
#include "Serialization/Functions.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::City::Operations {

static const uint BuildClassParameters_CurrentVersion = 1;
static const int CurrentVersion = 2;

// Linux XP2 RVA 0x28219d0
GameCore::City::Operations::Build * Build::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.cpp",
        103, 51, 0) Build();
}

// Linux XP2 RVA 0x1fe4b40
const GameCore::City::Operations::Build::ClassParameters * Build::GetParameters(
    const GameCore::City::Operations::Operation & kOperation) {
    return static_cast<const ClassParameters *>(kOperation.pkParameters.get());
}

// Linux XP2 RVA 0x1fe57b0
GameCore::City::Operations::Build::ClassParameters * Build::EditParameters(
    GameCore::City::Operations::Operation & kOperation) {
    return static_cast<ClassParameters *>(kOperation.pkParameters.get());
}

// Linux XP2 RVA 0x1fe57c0
void Build::ClassParameters::SetLocation(const GameCore::PlotCoord & kTheLocation) {
    kLocation = kTheLocation;
}

// Linux XP2 RVA 0x1fe4b50
GameCore::UnitTypes Build::ClassParameters::GetUnitType() const { return eUnitType; }

// Linux XP2 RVA 0x2822970
void Build::ClassParameters::SetUnitType(GameCore::UnitTypes value) { eUnitType = value; }

// Linux XP2 RVA 0x270bb70
GameCore::BuildingTypes Build::ClassParameters::GetBuildingType() const { return eBuildingType; }

// Linux XP2 RVA 0x2822960
void Build::ClassParameters::SetBuildingType(GameCore::BuildingTypes value) { eBuildingType = value; }

// Linux XP2 RVA 0x270bb80
GameCore::DistrictTypes Build::ClassParameters::GetDistrictType() const { return eDistrictType; }

// Linux XP2 RVA 0x2822990
void Build::ClassParameters::SetDistrictType(GameCore::DistrictTypes value) { eDistrictType = value; }

// Linux XP2 RVA 0x2424f00
GameCore::ProjectTypes Build::ClassParameters::GetProjectType() const { return eProjectType; }

// Linux XP2 RVA 0x28229a0
void Build::ClassParameters::SetProjectType(GameCore::ProjectTypes value) { eProjectType = value; }

// Linux XP2 RVA 0x2822950
void Build::ClassParameters::SetModifiers(uint value) { uiModifiers = value; }

// Linux XP2 RVA 0x2775520
const GameCore::PlotCoord & Build::ClassParameters::GetLocation() const { return kLocation; }

// Linux XP2 RVA 0x2775510
GameCore::MilitaryFormationTypes Build::ClassParameters::GetMilitaryFormationType() const {
    return eMilitaryFormationType;
}

// Linux XP2 RVA 0x2822980
void Build::ClassParameters::SetMilitaryFormationType(GameCore::MilitaryFormationTypes value) {
    eMilitaryFormationType = value;
}

// Linux XP2 RVA 0x28216f0
bool Build::ClassParameters::Read(::Serialization::IStream & loadFrom) {
    uint uiVersion;
    loadFrom >> uiVersion;
    loadFrom >> eBuildingType;
    loadFrom >> eUnitType;
    loadFrom >> eMilitaryFormationType;
    loadFrom >> eDistrictType;
    loadFrom >> eProjectType;
    loadFrom >> uiModifiers;
    loadFrom >> kLocation;
    return true;
}

// Linux XP2 RVA 0x2821770
bool Build::ClassParameters::Write(::Serialization::OStream & saveTo) const {
    saveTo << BuildClassParameters_CurrentVersion;
    saveTo << eBuildingType;
    saveTo << eUnitType;
    saveTo << eMilitaryFormationType;
    saveTo << eDistrictType;
    saveTo << eProjectType;
    saveTo << uiModifiers;
    saveTo << kLocation;
    return true;
}

// Linux XP2 RVA 0x28218c0
bool Build::ClassParameters::Write(::Data::TypedVariantMap &) const { return false; }

// Linux XP2 RVA 0x28217f0
bool Build::ClassParameters::Read(const ::Data::TypedVariantMap & kParameters) {
    if (const auto *pkVariant = GameCore::Utilities::FindVariant(kParameters, 0x8ec26d13u))
        eUnitType = GameCore::Types::GetIndex(static_cast<GameCore::UnitTypes>(static_cast<int>(*pkVariant)));
    if (const auto *pkVariant = GameCore::Utilities::FindVariant(kParameters, 0x5fae19efu))
        eDistrictType = GameCore::Types::GetIndex(static_cast<GameCore::DistrictTypes>(static_cast<int>(*pkVariant)));
    if (const auto *pkVariant = GameCore::Utilities::FindVariant(kParameters, 0xb5361112u))
        eBuildingType = GameCore::Types::GetIndex(static_cast<GameCore::BuildingTypes>(static_cast<int>(*pkVariant)));
    if (const auto *pkVariant = GameCore::Utilities::FindVariant(kParameters, 0xa803a54bu))
        eProjectType = GameCore::Types::GetIndex(static_cast<GameCore::ProjectTypes>(static_cast<int>(*pkVariant)));
    if (const auto *pkVariant = GameCore::Utilities::FindVariant(kParameters, 0x7ec3eadfu))
        eMilitaryFormationType = static_cast<GameCore::MilitaryFormationTypes>(static_cast<int>(*pkVariant));
    return true;
}

// Linux XP2 RVA 0x28218d0
AutoVariableString Build::ClassParameters::toString() const {
    AutoVariableString retValue;
    retValue.reserve(0x100);
    retValue.sprintf("unit type: %d (%s), district type: %d (%s), building type: %d (%s), project type: %d (%s), mil-formation type: %d, uiModifiers: %u",
        static_cast<int>(eUnitType), GameCore::Types::GetName(eUnitType),
        static_cast<int>(eDistrictType), GameCore::Types::GetName(eDistrictType),
        static_cast<int>(eBuildingType), GameCore::Types::GetName(eBuildingType),
        static_cast<int>(eProjectType), GameCore::Types::GetName(eProjectType),
        static_cast<int>(eMilitaryFormationType), uiModifiers);
    return retValue;
}

// Linux XP2 RVA 0x28219a0
void Build::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2821a10
Build::Build() {
    m_uiOperationTypeHash = 0x2c0f4a46u;
}

// Linux XP2 RVA 0x2821a30
void Build::Start(GameCore::City::Instance * pkCity, const Request & kOperation) {
    const auto *pkParameters = GetParameters(kOperation);
    if (!pkParameters) return;

    auto & kQueue = pkCity->EditBuildQueue();
    bool bCanStart = false;
    switch (kOperation.eDirective) {
    case 0:
        bCanStart = kQueue.CanTrain(pkParameters->GetUnitType(), false, nullptr,
            GameCore::MilitaryFormationTypes(0), false, false);
        break;
    case 1:
        bCanStart = kQueue.CanConstruct(pkParameters->GetBuildingType(), false,
            pkParameters->GetLocation(), nullptr, false, false, false, false, false);
        break;
    case 2:
        bCanStart = kQueue.CanZone(pkParameters->GetDistrictType(), false,
            pkParameters->GetLocation(), nullptr);
        break;
    case 3:
        bCanStart = kQueue.CanAdvance(pkParameters->GetProjectType(), false, nullptr, false);
        break;
    case 7:
    case 8:
    case 9:
        bCanStart = true;
        break;
    default:
        return;
    }
    if (bCanStart)
        kQueue.Add(kOperation, kOperation.eInsertMode,
            kOperation.iQueueDestinationLocation, kOperation.iQueueSourceLocation);
}

// Linux XP2 RVA 0x2821b60
bool Build::CanStart(const GameCore::City::Instance * pkCity, const Operation & kRequest,
    bool bIsExclusionTest, ResultsType * pkResults) const {
    const auto *pkParameters = GetParameters(kRequest);
    if (!pkParameters) return false;

    const auto & kQueue = pkCity->GetBuildQueue();
    bool bCanStart = false;
    switch (kRequest.eDirective) {
    case 0:
        bCanStart = kQueue.CanTrain(pkParameters->GetUnitType(), bIsExclusionTest, pkResults,
            GameCore::MilitaryFormationTypes(0), false, false);
        break;
    case 1:
        bCanStart = kQueue.CanConstruct(pkParameters->GetBuildingType(), bIsExclusionTest,
            pkParameters->GetLocation(), pkResults, false, false, false, false, false);
        break;
    case 2:
        bCanStart = kQueue.CanZone(pkParameters->GetDistrictType(), bIsExclusionTest,
            pkParameters->GetLocation(), pkResults);
        break;
    case 3:
        bCanStart = kQueue.CanAdvance(pkParameters->GetProjectType(), bIsExclusionTest, pkResults, false);
        break;
    case 7:
    case 8:
    case 9:
        bCanStart = true;
        break;
    default:
        return false;
    }
    return bCanStart;
}

// Linux XP2 RVA 0x2821c80
GameCore::CityOperationTypes Build::GetOperationType() {
    const auto *pkHandler = Manager::Get().GetHandlerFromHash(static_cast<Types::TypeHash>(0x2c0f4a46u));
    return pkHandler ? pkHandler->GetType() : static_cast<GameCore::CityOperationTypes>(-1);
}

// Linux XP2 RVA 0x2821cb0
bool Build::MakeRequest(const ::Data::TypedVariantMap & kParameters, Request * pkRequest) const {
    bool bSuccess;
    BaseHandler::MakeRequest(kParameters, pkRequest);
    pkRequest->pkParameters = MakeParameters();
    ClassParameters & kRequestParameters = *Build::EditParameters(*pkRequest);
    const Data::TypedVariant *pkVariant = GameCore::Utilities::FindVariant(kParameters, 0x97b20a17u);
    if (pkVariant)
        kRequestParameters.SetModifiers(static_cast<uint>(*pkVariant));

    pkVariant = GameCore::Utilities::FindVariant(kParameters, 0xac2fdc09u);
    if (pkVariant) {
        if (static_cast<int>(*pkVariant) == 0x1609071a) {
            pkRequest->eInsertMode = Request::APPEND;
        } else if (static_cast<int>(*pkVariant) == 0x39d9fbb1) {
            pkRequest->eInsertMode = Request::PREPEND;
        } else if (static_cast<int>(*pkVariant) == 0x97fea5c6) {
            pkRequest->eInsertMode = Request::EXCLUSIVE;
        } else if (static_cast<int>(*pkVariant) == 0x53d9d24d) {
            pkRequest->eInsertMode = Request::POP_BACK;
        } else if (static_cast<int>(*pkVariant) == 0xa7792282) {
            pkRequest->eInsertMode = Request::POP_FRONT;
        } else if (static_cast<int>(*pkVariant) == 0x6f471c0c) {
            pkRequest->eInsertMode = Request::CLEAR;
        } else if (static_cast<int>(*pkVariant) == 0xd3a03c77) {
            pkRequest->eInsertMode = Request::INSERT_AT;
            pkVariant = GameCore::Utilities::FindVariant(kParameters, 0x2ebeeed3u);
            if (!pkVariant) return false;
            pkRequest->iQueueDestinationLocation = static_cast<int>(*pkVariant);
        } else if (static_cast<int>(*pkVariant) == 0x2b00ae42) {
            pkRequest->eInsertMode = Request::REMOVE_AT;
            pkVariant = GameCore::Utilities::FindVariant(kParameters, 0x2ebeeed3u);
            if (!pkVariant) return false;
            pkRequest->iQueueDestinationLocation = static_cast<int>(*pkVariant);
        } else {
            goto parse_late_insert_modes;
        }
    }

check_insert_mode:
    if (pkRequest->eInsertMode >= Request::POP_FRONT && pkRequest->eInsertMode < Request::CLEAR) {
        pkRequest->eDirective = 7;
    } else if (pkRequest->eInsertMode == Request::SWAP) {
        pkRequest->eDirective = 8;
    } else if (pkRequest->eInsertMode == Request::MOVE_TO) {
        pkRequest->eDirective = 9;
    } else {
        pkVariant = GameCore::Utilities::FindVariant(kParameters, 0xb5361112u);
        if (pkVariant) {
            pkRequest->eDirective = 1;
        } else if ((pkVariant = GameCore::Utilities::FindVariant(kParameters, 0x8ec26d13u))) {
            pkRequest->eDirective = 0;
        } else if ((pkVariant = GameCore::Utilities::FindVariant(kParameters, 0x5fae19efu))) {
            pkRequest->eDirective = 2;
        } else if ((pkVariant = GameCore::Utilities::FindVariant(kParameters, 0xa803a54bu))) {
            pkRequest->eDirective = 3;
        } else {
            pkVariant = GameCore::Utilities::FindVariant(kParameters, 0x053af4aeu);
            if (!pkVariant) return false;
            pkRequest->eDirective = static_cast<uint>(-1);
        }

        if (pkRequest->eDirective == 1 || pkRequest->eDirective == static_cast<uint>(-1)) {
            const auto *building = GameCore::Definitions::GetBuildingDefinitions().Find(static_cast<uint>(*pkVariant));
            if (building) {
                kRequestParameters.SetBuildingType(static_cast<GameCore::BuildingTypes>(building->GetCollectionIndex()));
                pkRequest->eDirective = 1;
            } else if (pkRequest->eDirective == 1) {
                return false;
            }
        }
        if (pkRequest->eDirective == 0 || pkRequest->eDirective == static_cast<uint>(-1)) {
            const auto *unit = GameCore::Definitions::GetUnitDefinitions().Find(static_cast<uint>(*pkVariant));
            if (!unit) return false;
            kRequestParameters.SetUnitType(static_cast<GameCore::UnitTypes>(unit->GetCollectionIndex()));
            pkRequest->eDirective = 0;
            pkVariant = GameCore::Utilities::FindVariant(kParameters, 0x7ec3eadfu);
            if (pkVariant) {
                kRequestParameters.SetMilitaryFormationType(
                    static_cast<GameCore::MilitaryFormationTypes>(static_cast<int>(*pkVariant)));
            } else {
                kRequestParameters.SetMilitaryFormationType(static_cast<GameCore::MilitaryFormationTypes>(0));
            }
        }
        if (pkRequest->eDirective == static_cast<uint>(-1)) {
            const auto *district = GameCore::Definitions::GetDistrictDefinitions().Find(static_cast<uint>(*pkVariant));
            if (!district) return false;
            kRequestParameters.SetDistrictType(static_cast<GameCore::DistrictTypes>(district->GetCollectionIndex()));
            pkRequest->eDirective = 2;
        } else if (pkRequest->eDirective == 3) {
            const auto *project = GameCore::Definitions::GetProjectDefinitions().Find(static_cast<uint>(*pkVariant));
            if (!project) return false;
            kRequestParameters.SetProjectType(static_cast<GameCore::ProjectTypes>(project->GetCollectionIndex()));
            pkRequest->eDirective = 3;
        } else if (pkRequest->eDirective == 2) {
            const auto *district = GameCore::Definitions::GetDistrictDefinitions().Find(static_cast<uint>(*pkVariant));
            if (!district) return false;
            kRequestParameters.SetDistrictType(static_cast<GameCore::DistrictTypes>(district->GetCollectionIndex()));
            pkRequest->eDirective = 2;
        }
    }

    bSuccess = true;
    pkVariant = GameCore::Utilities::FindVariant(kParameters, 0x53777b05u);
    if (pkVariant) {
        GameCore::PlotCoord kLocation;
        kLocation.x = static_cast<int>(*pkVariant);
        pkVariant = GameCore::Utilities::FindVariant(kParameters, 0x4a6c4a44u);
        if (pkVariant) {
            kLocation.y = static_cast<int>(*pkVariant);
            kRequestParameters.SetLocation(kLocation);
        }
    }
    return bSuccess;

parse_late_insert_modes:
    if (static_cast<int>(*pkVariant) == 0xb9dd137c) {
        pkRequest->eInsertMode = Request::SWAP;
        goto read_queue_move_indices;
    }
    if (static_cast<int>(*pkVariant) == 0xf65158f0) {
        pkRequest->eInsertMode = Request::MOVE_TO;
        goto read_queue_move_indices;
    }
    if (static_cast<int>(*pkVariant) == 0xad93938e) {
        pkRequest->eInsertMode = Request::REPLACE_AT;
        goto read_replace_index;
    }
    return false;

read_queue_move_indices:
    pkVariant = GameCore::Utilities::FindVariant(kParameters, 0xa03d9c9au);
    if (!pkVariant) return false;
    pkRequest->iQueueDestinationLocation = static_cast<int>(*pkVariant);
    pkVariant = GameCore::Utilities::FindVariant(kParameters, 0xd6587e0du);
    if (!pkVariant) return false;
    pkRequest->iQueueSourceLocation = static_cast<int>(*pkVariant);
    goto check_insert_mode;

read_replace_index:
    pkVariant = GameCore::Utilities::FindVariant(kParameters, 0xa03d9c9au);
    if (!pkVariant) return false;
    pkRequest->iQueueDestinationLocation = static_cast<int>(*pkVariant);
    goto check_insert_mode;
}

// Linux XP2 RVA 0x2822180
bool Build::MakeRequest(GameCore::BuildingTypes eBuildingType, Request * pkRequest) {
    const auto *pkHandler = static_cast<const Build *>(Manager::Get().GetHandlerFromHash(static_cast<Types::TypeHash>(0x2c0f4a46u)));
    if (!pkHandler) return false;
    pkRequest->eOperation = pkHandler->GetType();
    pkRequest->pkParameters = pkHandler->MakeParameters();
    EditParameters(*pkRequest)->SetBuildingType(eBuildingType);
    pkRequest->eDirective = 1;
    return true;
}

// Linux XP2 RVA 0x2822230
bool Build::MakeRequest(GameCore::BuildingTypes eBuildingType, const GameCore::PlotCoord & kLocation,
    Request * pkRequest) {
    const auto *pkHandler = static_cast<const Build *>(Manager::Get().GetHandlerFromHash(static_cast<Types::TypeHash>(0x2c0f4a46u)));
    if (!pkHandler) return false;
    pkRequest->eOperation = pkHandler->GetType();
    pkRequest->pkParameters = pkHandler->MakeParameters();
    EditParameters(*pkRequest)->SetBuildingType(eBuildingType);
    EditParameters(*pkRequest)->SetLocation(kLocation);
    pkRequest->eDirective = 1;
    return true;
}

// Linux XP2 RVA 0x2822300
bool Build::MakeRequest(GameCore::UnitTypes eUnitType, Request * pkRequest) {
    const auto *pkHandler = static_cast<const Build *>(Manager::Get().GetHandlerFromHash(static_cast<Types::TypeHash>(0x2c0f4a46u)));
    if (!pkHandler) return false;
    pkRequest->eOperation = pkHandler->GetType();
    pkRequest->pkParameters = pkHandler->MakeParameters();
    EditParameters(*pkRequest)->SetUnitType(eUnitType);
    EditParameters(*pkRequest)->SetMilitaryFormationType(static_cast<GameCore::MilitaryFormationTypes>(0));
    pkRequest->eDirective = 0;
    return true;
}

// Linux XP2 RVA 0x28223d0
bool Build::MakeRequest(GameCore::UnitTypes eUnitType, GameCore::MilitaryFormationTypes eFormation,
    Request * pkRequest) {
    const auto *pkHandler = static_cast<const Build *>(Manager::Get().GetHandlerFromHash(static_cast<Types::TypeHash>(0x2c0f4a46u)));
    if (!pkHandler) return false;
    pkRequest->eOperation = pkHandler->GetType();
    pkRequest->pkParameters = pkHandler->MakeParameters();
    EditParameters(*pkRequest)->SetUnitType(eUnitType);
    EditParameters(*pkRequest)->SetMilitaryFormationType(eFormation);
    pkRequest->eDirective = 0;
    return true;
}

// Linux XP2 RVA 0x28224a0
bool Build::MakeRequest(GameCore::DistrictTypes eDistrictType, const GameCore::PlotCoord & kLocation,
    Request * pkRequest) {
    const auto *pkHandler = static_cast<const Build *>(Manager::Get().GetHandlerFromHash(static_cast<Types::TypeHash>(0x2c0f4a46u)));
    if (!pkHandler) return false;
    pkRequest->eOperation = pkHandler->GetType();
    pkRequest->pkParameters = pkHandler->MakeParameters();
    EditParameters(*pkRequest)->SetDistrictType(eDistrictType);
    EditParameters(*pkRequest)->SetLocation(kLocation);
    pkRequest->eDirective = 2;
    return true;
}

// Linux XP2 RVA 0x2822570
bool Build::MakeRequest(GameCore::ProjectTypes eProjectType, Request * pkRequest) {
    const auto *pkHandler = static_cast<const Build *>(Manager::Get().GetHandlerFromHash(static_cast<Types::TypeHash>(0x2c0f4a46u)));
    if (!pkHandler) return false;
    pkRequest->eOperation = pkHandler->GetType();
    pkRequest->pkParameters = pkHandler->MakeParameters();
    EditParameters(*pkRequest)->SetProjectType(eProjectType);
    pkRequest->eDirective = 3;
    return true;
}

// Linux XP2 RVA 0x2822620
bool Build::Write(::Serialization::OStream & saveTo, const Operation & kOperation) const {
    saveTo << CurrentVersion;
    saveTo << kOperation.eOperation;
    saveTo << kOperation.eDirective;
    saveTo << kOperation.iFlags;

    const auto *pkParameters = GetParameters(kOperation.pkParameters.get());
    switch (kOperation.eDirective) {
    case 0:
        saveTo << pkParameters->GetUnitType();
        saveTo << pkParameters->GetMilitaryFormationType();
        break;
    case 1:
        saveTo << pkParameters->GetBuildingType();
        break;
    case 2:
        saveTo << pkParameters->GetDistrictType();
        break;
    case 3:
        saveTo << pkParameters->GetProjectType();
        break;
    default:
        break;
    }
    saveTo << pkParameters->uiModifiers;
    saveTo << pkParameters->kLocation;
    return true;
}

// Linux XP2 RVA 0x2822740
bool Build::Read(::Serialization::IStream & loadFrom, Operation & kOperation) {
    int32_t iVersion;
    loadFrom >> iVersion;
    loadFrom >> kOperation.eOperation;
    loadFrom >> kOperation.eDirective;
    loadFrom >> kOperation.iFlags;

    kOperation.pkParameters = MakeParameters();
    auto *pkParameters = EditParameters(kOperation.pkParameters.get());
    switch (kOperation.eDirective) {
    case 0: {
        GameCore::UnitTypes eUnitType;
        loadFrom >> eUnitType;
        pkParameters->SetUnitType(eUnitType);
        if (iVersion >= 2) {
            GameCore::MilitaryFormationTypes eMilitaryFormation;
            loadFrom >> eMilitaryFormation;
            pkParameters->SetMilitaryFormationType(eMilitaryFormation);
        }
        break;
    }
    case 2: {
        GameCore::DistrictTypes eDistrictType;
        loadFrom >> eDistrictType;
        pkParameters->SetDistrictType(eDistrictType);
        break;
    }
    case 3: {
        GameCore::ProjectTypes eProjectType;
        loadFrom >> eProjectType;
        pkParameters->SetProjectType(eProjectType);
        break;
    }
    case 1: {
        GameCore::BuildingTypes eBuildingType;
        loadFrom >> eBuildingType;
        pkParameters->SetBuildingType(eBuildingType);
        break;
    }
    default:
        break;
    }
    loadFrom >> pkParameters->uiModifiers;
    loadFrom >> pkParameters->kLocation;
    return true;
}

// Linux XP2 RVA 0x28228c0
GameCore::SharedParameters::InstanceRef Build::MakeParameters() const {
    return GameCore::SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.cpp",
        645, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x28229b0
Build::ClassParameters::ClassParameters()
    : eUnitType(static_cast<GameCore::UnitTypes>(-1)),
      eBuildingType(static_cast<GameCore::BuildingTypes>(-1)),
      eDistrictType(static_cast<GameCore::DistrictTypes>(-1)),
      eProjectType(static_cast<GameCore::ProjectTypes>(-1)),
      eMilitaryFormationType(static_cast<GameCore::MilitaryFormationTypes>(-1)),
      uiModifiers(0) {}

// Linux XP2 RVA 0x2822ab0
Build::ClassParameters * Build::EditParameters(GameCore::SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}

// Linux XP2 RVA 0x2822ac0
const Build::ClassParameters * Build::GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}

} // namespace GameCore::City::Operations
