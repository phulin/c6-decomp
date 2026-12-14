#pragma once

#include "AutoVariableString.hpp"
#include "FAutoArchive.hpp"
#include "GameCore/ParentPtr.hpp"
#include "RecycledIDContainer.hpp"

#include "XP2/Types.hpp"
#include "GameEffects/Effects/CityYields.hpp"

#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/Game/Components.hpp"

#include <cstdint>
#include <deque>
#include <functional>
#include <map>
#include <optional>
#include <span>
#include <string>
#include <variant>
#include <vector>

namespace Simulation { struct CityYields; struct CityPurchase; struct AmenitySources; }
namespace GameCore::Game {

struct SecretSocietyManager;

struct Eras;

} // namespace GameCore::Game

namespace Simulation::Influence { struct EnvoyOrders; }
namespace GameCore::Map::Player::Visibility { struct Instance; }

namespace Simulation::Governors {

using Int = std::int32_t;
using Hash = std::uint32_t;
using CityID = WorkerCityID;
constexpr CityID unassigned{-1, 0xffffffffu};

// Values are localization keys. The host may translate them for presentation.
using AssignmentReasons = std::map<Hash, std::string>;

}

namespace GameCore::Player { struct Governors; }

namespace Simulation::Governors {
class GovernorEffects;
}

namespace GameCore::Governor { struct Instance; }

namespace Simulation::Governors {

// The same player's view of each city, including possible assignments abroad.
struct Site {
    Hash id;
    GameCore::City::CulturalIdentity& identity;
    CityYields* yields = nullptr;
    bool revealed = true, at_war = false, can_give_tokens = false, can_receive_influence = false;

    CityPurchase* purchase = nullptr;
    AmenitySources* amenities = nullptr;

    [[nodiscard]] CityID key() const { return {identity.owner, id}; }
    void ChangeYieldModifier(GameCore::Player::Governors&, Int yield, Int delta);
    bool ApplyYieldModifier(GameCore::Player::Governors&, const GameEffects::Effects::AdjustCityYieldModifier&, bool remove);
    void ChangeYieldModifierPerGovernorTitle(GameCore::Player::Governors&, Int yield, Int delta_q8);
    Int GetYieldModifierPerGovernorTitle(Int yield) const;
};

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2435cb0
struct AdjustCityYieldModifierPerGovernorTitle {
    Simulation::Governors::Int yield = -1, amount_q8 = 0;
    bool Initialize(std::optional<Simulation::Governors::Int> yield_type, std::optional<Simulation::Governors::Int> amount);
    bool Apply(GameCore::Player::Governors&, Simulation::Governors::Site&) const;
    bool Remove(GameCore::Player::Governors&, Simulation::Governors::Site&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x257f360
    static void Construct();
};

// Linux XP2 RVA 0x2435a10
struct AdjustCityAmenitiesFromGovernors {
    Simulation::Governors::Int amount = 0;
    bool Initialize(std::optional<Simulation::Governors::Int> amount_q8);
    bool Apply(GameCore::Player::Governors&, Simulation::Governors::Site&) const;
    bool Remove(GameCore::Player::Governors&, Simulation::Governors::Site&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2578210
    static void Construct();
};

// Linux XP2 RVA 0x2435e90
struct AdjustGovernorIdentityPressure {
    Simulation::Governors::Int amount;
    bool domestic = false, foreign = false, once_per_city = false;
    bool Initialize(std::optional<Simulation::Governors::Int> amount_q8, std::optional<bool> domestic_cities,
                    std::optional<bool> foreign_cities, std::optional<bool> once);
    bool Apply(GameCore::Player::Governors&, GameCore::Governor::Instance&) const;
    bool Remove(GameCore::Player::Governors&, GameCore::Governor::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25834d0
    static void Construct();
};

// Linux XP2 RVA 0x2436ce0
struct GovernorAdjustIdentityPerTitle {
    Simulation::Governors::Int amount;
    bool Initialize(std::optional<Simulation::Governors::Int> amount_q8);
    bool Apply(GameCore::Player::Governors&, GameCore::Governor::Instance&) const;
    bool Remove(GameCore::Player::Governors&, GameCore::Governor::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25a0450
    static void Construct();
};

// Linux XP2 RVA 0x2437b00
struct AdjustIgnoreIdentityPressure {
    bool enabled;
    bool Initialize(std::optional<bool> ignore);
    bool Apply(GameCore::Player::Governors&, GameCore::Governor::Instance&) const;
    bool Remove(GameCore::Player::Governors&, GameCore::Governor::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25f73d0
    static void Construct();
};

// Linux XP2 RVA 0x2436290
struct AdjustPlayerGovernorPoints {
    Simulation::Governors::Int amount;
    bool Initialize(std::optional<Simulation::Governors::Int> delta_q8);
    bool Apply(GameCore::Player::Governors&) const;
    bool Remove(GameCore::Player::Governors&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x258e110
    static void Construct();
};

// Linux XP2 RVA 0x2437570
struct AdjustChangeResourcePowerProvidedGovernor {
    Simulation::Governors::Int amount = 0;
    bool Initialize(std::optional<Simulation::Governors::Int> amount_q8);
    bool Apply(GameCore::Player::Governors&, GameCore::Governor::Instance&) const;
    bool Remove(GameCore::Player::Governors&, GameCore::Governor::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25e8a00
    static void Construct();
};

// Linux XP2 RVA 0x2435a50
struct AdjustCityCanPurchaseDistricts {
    bool enabled = false;
    bool Initialize(std::optional<bool> can_purchase);
    bool Apply(GameCore::Player::Governors&, Simulation::Governors::Site&) const;
    bool Remove(GameCore::Player::Governors&, Simulation::Governors::Site&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2578cd0
    static void Construct();
};

// Linux XP2 RVA 0x2437550
struct AdjustCanFaithPurchaseDistricts {
    bool enabled = false;
    bool Initialize(std::optional<bool> can_purchase);
    bool Apply(GameCore::Player::Governors&, GameCore::Governor::Instance&) const;
    bool Remove(GameCore::Player::Governors&, GameCore::Governor::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25e84a0
    static void Construct();
};

// Linux XP2 RVA 0x24378f0
struct AdjustExtraHealGovernor {
    Simulation::Governors::Int amount = 0;
    bool Initialize(std::optional<Simulation::Governors::Int> amount_q8);
    bool Apply(GameCore::Player::Governors&, GameCore::Governor::Instance&) const;
    bool Remove(GameCore::Player::Governors&, GameCore::Governor::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25f2040
    static void Construct();
};

// Linux XP2 RVA 0x2437910
struct AdjustFeatureNoImprovementAppealGovernor {
    Simulation::Governors::Int amount = 0;
    bool Initialize(std::optional<Simulation::Governors::Int> amount_q8);
    bool Apply(GameCore::Player::Governors&, GameCore::Governor::Instance&) const;
    bool Remove(GameCore::Player::Governors&, GameCore::Governor::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25f25a0
    static void Construct();
};

// Linux XP2 RVA 0x2436ca0
struct GovernorAdjustCityTokensGranted {
    Simulation::Governors::Int amount = 0;
    bool Initialize(std::optional<Simulation::Governors::Int> amount_q8);
    bool Apply(GameCore::Player::Governors&, GameCore::Governor::Instance&) const;
    bool Remove(GameCore::Player::Governors&, GameCore::Governor::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x259f990
    static void Construct();
};

// Linux XP2 RVA 0x2436cc0
struct GovernorAdjustCityTokensGrantedModifier {
    Simulation::Governors::Int percent = 0;
    bool Initialize(std::optional<Simulation::Governors::Int> percent_q8);
    bool Apply(GameCore::Player::Governors&, GameCore::Governor::Instance&) const;
    bool Remove(GameCore::Player::Governors&, GameCore::Governor::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x259fef0
    static void Construct();
};

// Linux XP2 RVA 0x2436c80
struct GovernorAdjustCityCopyLuxuriesForImport {
    bool Initialize();
    bool Apply(GameCore::Player::Governors&, GameCore::Governor::Instance&) const;
    bool Remove(GameCore::Player::Governors&, GameCore::Governor::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x259f430
    static void Construct();
};

// Linux XP2 RVA 0x2438b40
struct GovernorAdjustCityCopyStrategicsForImport {
    bool Initialize();
    bool Apply(GameCore::Player::Governors&, GameCore::Governor::Instance&) const;
    bool Remove(GameCore::Player::Governors&, GameCore::Governor::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x261e500
    static void Construct();
};

// Linux XP2 RVA 0x24379e0
struct AdjustGovernorAlliancePoints {
    Simulation::Governors::Int amount = 0;
    bool Initialize(std::optional<Simulation::Governors::Int> amount_q8);
    bool Apply(GameCore::Player::Governors&, GameCore::Governor::Instance&) const;
    bool Remove(GameCore::Player::Governors&, GameCore::Governor::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25f42f0
    static void Construct();
};

// Spelling follows the XP2 effect class.
// Linux XP2 RVA 0x2437a00
struct AdjustGovernorGrievenceScore {
    Simulation::Governors::Int score = 0, turns = 0;
    bool Initialize(std::optional<Simulation::Governors::Int> score_q8, std::optional<Simulation::Governors::Int> turns_q8);
    bool Apply(GameCore::Player::Governors&, GameCore::Governor::Instance&) const;
    bool Remove(GameCore::Player::Governors&, GameCore::Governor::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25f4850
    static void Construct();
};

// Linux XP2 RVA 0x24381e0
struct AdjustPreventStructuralDamage {
    bool prevent = false;
    bool Initialize(std::optional<bool> value);
    bool Apply(GameCore::Player::Governors&, GameCore::Governor::Instance&) const;
    bool Remove(GameCore::Player::Governors&, GameCore::Governor::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2609760
    static void Construct();
};

} // namespace GameEffects::Effects

namespace Simulation::Governors {

struct Modifier {
    Int promotion;
    std::variant<GameEffects::Effects::AdjustCityYieldModifier, GameEffects::Effects::AdjustGovernorIdentityPressure,
        GameEffects::Effects::GovernorAdjustIdentityPerTitle, GameEffects::Effects::AdjustIgnoreIdentityPressure,
        GameEffects::Effects::AdjustChangeResourcePowerProvidedGovernor, GameEffects::Effects::AdjustCityCanPurchaseDistricts,
        GameEffects::Effects::AdjustCanFaithPurchaseDistricts, GameEffects::Effects::AdjustFeatureNoImprovementAppealGovernor,
        GameEffects::Effects::AdjustCityYieldModifierPerGovernorTitle, GameEffects::Effects::AdjustCityAmenitiesFromGovernors,
        GameEffects::Effects::GovernorAdjustCityTokensGranted, GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier,
        GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport, GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport,
        GameEffects::Effects::AdjustExtraHealGovernor, GameEffects::Effects::AdjustGovernorAlliancePoints, GameEffects::Effects::AdjustGovernorGrievenceScore,
        GameEffects::Effects::AdjustPreventStructuralDamage> effect;
    std::string id{}; // Optional explicit join to the modifier library.
};

struct Promotion {
    bool base = false;
    std::vector<Int> prerequisites{}, earliest_eras{};
    Hash hash = 0;
};

}

namespace GameCore::Definition {

struct Governor {
    Simulation::Governors::Hash hash = 0;
    std::string name{};
    Simulation::Governors::Int pressure = 8, transition_strength = 100;
    bool city_state = false, foreign_major = false, cannot_assign = false;
    std::vector<Simulation::Governors::Int> promotions{}, societies{};
    std::optional<Simulation::Governors::Hash> trait{};
    std::uint32_t collection_index = 0;
    std::string short_title{}, title{};
    std::optional<std::string> trait_type{};
    std::string governor_type{};

    const char* GetGovernorType() const;

    std::uint32_t GetCollectionIndex() const;
    Simulation::Governors::Hash GetTypeHash() const;
    bool IsAssignCityState() const;
    Simulation::Governors::Int GetIdentityPressure() const;
    const char* GetShortTitle() const;
    const char* GetTitle() const;
    const char* GetTraitType() const;
    Simulation::Governors::Hash GetTraitTypeHash() const;
    Simulation::Governors::Int GetTransitionStrength() const;
    const std::vector<Simulation::Governors::Int>& GetPromotionCollection() const;
    Simulation::Governors::Hash GetGovernorTypeHash() const;

public:
    // XP2 declaration 0x2118eb0
    const GameCore::Definition::SecretSocietyReferenceCollection & GetSecretSocietyCollection() const;
    void SetDescription(const char* value);
    void SetGovernorType(const char* value);
    void SetImage(const char* value);
    void SetName(const char* value);
    void SetShortTitle(const char* value);
    void SetTitle(const char* value);
    void SetTraitType(const char* value);
    // XP2 declaration 0x2236850
    static void Construct();
    void SetDatabaseRowId(std::int32_t value);
    void SetIsAssignCityState(bool value);
    void SetIdentityPressure(std::int32_t value);
    void SetTransitionStrength(std::int32_t value);
    // XP2 declaration 0x227c760
    // XP2 declaration 0x227c7d0
    void Destruct();
    std::int32_t GetDatabaseRowId() const;
    void SetPromotionCollection(GameCore::Definition::GovernorPromotionReferenceCollection && promotionCollection);
    void SetSecretSocietyCollection(GameCore::Definition::SecretSocietyReferenceCollection && secretSocietyCollection);
    void SetCollectionIndex(std::uint32_t value);
    std::shared_ptr<GameCore::Definition::IProperties> definition_properties{};
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // Linux XP2 RVA 0x231c4d0
    [[nodiscard]] const char* GetTypeName() const { return governor_type.c_str(); }
    const char* GetName() const;

    std::int32_t database_row_id{};
    std::string description{};
    std::string image{};
};

struct GovernorCannotAssign {
    Simulation::Governors::Hash hash;
    bool disabled;
    Simulation::Governors::Hash GetGovernorTypeHash() const;
    bool IsCannotAssign() const;

public:
    std::uint32_t GetTypeHash() const;
    void SetGovernorType(const char * governorType);
    // XP2 declaration 0x2236c00
    static void Construct();
    void SetDatabaseRowId(std::int32_t value);
    void SetIsCannotAssign(bool value);
    // XP2 declaration 0x227c850
    // XP2 declaration 0x227c880
    void Destruct();
    void SetCollectionIndex(std::uint32_t value);
    std::string m_GovernorType{};
    std::shared_ptr<GameCore::Definition::IProperties> definition_properties{};
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;

    std::int32_t database_row_id{};
    std::uint32_t collection_index{};
};

} // namespace GameCore::Definition

namespace Simulation::Governors {

struct Rules {
    // Collection ordinals index both vectors. References retain definition order.
    std::vector<GameCore::Definition::Governor> governors{};
    std::vector<Promotion> promotions{};
    std::vector<Modifier> modifiers{};
    std::vector<std::pair<Int, Int>> replacements{}; // Base and replacement row index.
    Int base_turns = 5, max_appointments = 8;
    std::vector<std::optional<GameCore::Definition::GovernorCannotAssign>> assignment_rules{};
    std::uint32_t size() const;
    std::uint32_t GetCount() const;
    const GameCore::Definition::Governor* At(std::uint32_t index) const;
    const GameCore::Definition::Governor* FindGovernor(Hash index_or_hash) const;

};

struct CityOrder {
    bool operator()(CityID a, CityID b) const;
};

}

namespace GameCore::Governor {

struct Instance {
    Simulation::Governors::Hash id = 0xffffffffu;
    Simulation::Governors::Int owner = -1, type = -1;
    std::string name{};
    Simulation::Governors::CityID assigned = Simulation::Governors::unassigned;
    std::map<Simulation::Governors::CityID, Simulation::Governors::Int, Simulation::Governors::CityOrder> turns{};
    std::vector<std::uint8_t> promotions{};
    Simulation::Governors::Hash promotion_count = 0; // Cached during initialization, retained across Uninitialize.
    std::vector<std::size_t> attached{}; // Indices in Rules::modifiers.
    bool established = false, city_state = false, foreign_major = false;
    // Saved independently of the established-city map and player-wide counter.
    Simulation::Governors::Int turns_on_site = 0, neutralized_indefinitely = 0;
    Simulation::Governors::Int neutralized = 0, pressure = 0, per_title = 0, ignore_pressure = 0;
    Simulation::Governors::Int domestic = 0, foreign = 0, domestic_once = 0, foreign_once = 0;

    Simulation::Governors::Int resource_power_change = 0, faith_purchase_districts = 0;

    Simulation::Governors::Int extra_heal = 0;
    void ChangeExtraHeal(Simulation::Governors::Int delta);
    [[nodiscard]] Simulation::Governors::Int GetExtraHeal() const;

    Simulation::Governors::Int feature_no_improvement_appeal = 0;
    void ChangeFeatureNoImprovementAppealModifier(Simulation::Governors::Int delta);
    [[nodiscard]] Simulation::Governors::Int GetFeatureNoImprovementAppealModifier() const;

    Simulation::Governors::Int alliance_points = 0, prevent_structural_damage = 0;
    std::vector<std::pair<Simulation::Governors::Int, Simulation::Governors::Int>> grievances{}; // Score and turn interval, in application order.
    void ChangeAlliancePoints(Simulation::Governors::Int delta);
    [[nodiscard]] Simulation::Governors::Int GetAlliancePoints() const;
    void ChangePreventStructuralDamage(Simulation::Governors::Int delta);
    [[nodiscard]] bool GetPreventStructuralDamage() const;
    void AddModifiedGrievancePoints(Simulation::Governors::Int score, Simulation::Governors::Int turns);
    void RemoveModifiedGrievancePoints(Simulation::Governors::Int score, Simulation::Governors::Int turns);
    [[nodiscard]] Simulation::Governors::Int GetModifiedGrievancePointsCalculated(Simulation::Governors::Int turn) const;

    explicit Instance(const Simulation::Governors::Rules& rules = {});
    // Linux XP2 RVA 0x2b0da30
    Instance(const Instance&) = default;
    // Linux XP2 RVA 0x2a36c90
    ~Instance() = default;
    void Initialize(const Simulation::Governors::Rules&);
    void Uninitialize();
    void SetID(Simulation::Governors::Hash);
    void SetOwner(Simulation::Governors::Int);
    void SetType(Simulation::Governors::Int);
    void SetName(std::string);
    [[nodiscard]] std::string GetName() const;
    void SetGovernCityState(bool);
    void SetAssignToMajorCiv(bool);
    Simulation::Governors::Hash GetID() const;
    Simulation::Governors::Int GetType() const;
    bool IsEstablished() const;
    Simulation::Governors::CityID GetComponentID() const;
    Simulation::Governors::Int GetOwner() const;
    const GameCore::Definition::Governor* GetDefinition(const Simulation::Governors::Rules&) const;
    bool IsGovernCityState() const;
    bool CanAssignToMajorCiv() const;
    Simulation::Governors::CityID GetAssignedCityID() const;
    void SetAssignedCityID(Simulation::Governors::CityID);
    void ClearAssignedCityID();
    Simulation::Governors::Site* EditAssignedCity(GameCore::Player::Governors&);
    void ResetTurnsOnSite(Simulation::Governors::CityID);
    void ChangeFaithPurchaseDistricts(Simulation::Governors::Int delta);
    [[nodiscard]] bool GetCanFaithPurchaseDistricts() const;

    void ChangeResourcePowerProvidedChange(Simulation::Governors::Int delta);
    [[nodiscard]] Simulation::Governors::Int GetResourcePowerProvidedChange() const;
    [[nodiscard]] bool HasPromotion(Simulation::Governors::Int promotion) const;
    void SetPromotion(Simulation::Governors::Int promotion);
    [[nodiscard]] Simulation::Governors::Int GetNumTitles() const;
    [[nodiscard]] Simulation::Governors::Int GetIdentityPerTitle() const;
    [[nodiscard]] Simulation::Governors::Int GetIdentityPressureDomestic() const;
    [[nodiscard]] Simulation::Governors::Int GetIdentityPressureForeign() const;
    [[nodiscard]] Simulation::Governors::Int GetIdentityPressureDomesticOncePerCity() const;
    [[nodiscard]] Simulation::Governors::Int GetIdentityPressureForeignOncePerCity() const;
    [[nodiscard]] Simulation::Governors::Int GetIdentityPressure() const;
    void EditIdentityPressure(GameCore::Player::Governors&, Simulation::Governors::Int);
    void EditIdentityPressureDomestic(GameCore::Player::Governors&, Simulation::Governors::Int);
    void EditIdentityPressureForeign(GameCore::Player::Governors&, Simulation::Governors::Int);
    void EditIdentityPressureDomesticOncePerCity(GameCore::Player::Governors&, Simulation::Governors::Int);
    void EditIdentityPressureForeignOncePerCity(GameCore::Player::Governors&, Simulation::Governors::Int);
    void ChangeIdentityPerTitle(GameCore::Player::Governors&, Simulation::Governors::Int);
    void ChangeIgnoreIdentityPressure(GameCore::Player::Governors&, Simulation::Governors::Int);
    [[nodiscard]] bool GetIgnoreIdentityPressure() const;

    [[nodiscard]] Simulation::Governors::Site* GetAssignedCity(const GameCore::Player::Governors&) const;
    [[nodiscard]] Simulation::Governors::Int GetTurnsOnSite(Simulation::Governors::CityID) const;
    void EditTurnsOnSite(GameCore::Player::Governors&, Simulation::Governors::CityID, Simulation::Governors::Int);
    void SetEstablished(GameCore::Player::Governors&, bool);
    [[nodiscard]] Simulation::Governors::Int GetNeutralizedTurns(const GameCore::Player::Governors&) const;
    void ChangeNeutralizedTurns(GameCore::Player::Governors&, Simulation::Governors::Int);

public:
    // XP2 declaration 0x2a37710
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace GameCore::Governor

namespace Simulation::Governors {

enum class Signal { established, assigned, removed, promoted, appointed };

struct Events {
    std::function<void(Signal, const GameCore::Governor::Instance&, Site*, Int promotion)> signal{};
    // The first integer is governor type, points delta or yield index, by hash.
    std::function<void(Hash, Int owner, Int, Int promotion, CityID)> report{};
    std::function<void(Hash, Int owner, CityID)> notify{};
    std::function<void()> update_blocking{};
    std::function<void(Int amount, bool)> change_favor{};
};

}

namespace GameCore::Player {

struct Governors : Component::IInstance {
    static Governors* Create();
    Governors();
    Governors(CulturalIdentity&, const Simulation::Identity::Context&, const Simulation::Governors::Rules&,
              std::span<Simulation::Governors::Site> = {}, Simulation::ArchiveSync* = nullptr);
    ~Governors() override;

    int iStartingGovernorCount = 0;
    GovernorList m_aPlayerGovernors;
    int m_iMaxGovernorTitles = 0;
    ParentPtr<Instance> m_pPlayer;
    FAutoArchiveClassContainer<Governors> m_syncArchive;
    FAutoVariable<int, Governors> m_iGovernorPoints{"m_iGovernorPoints", m_syncArchive, 0};
    FAutoVariable<int, Governors> m_iNeutralizedIndefinitely{"m_iNeutralizedIndefinitely", m_syncArchive, 0};
    FAutoVariable<bool, Governors> m_bTitleConsidered{"m_bTitleConsidered", m_syncArchive, false};
    FAutoVariable<GovernorTypes, Governors> m_eFavoredGovernor{"m_eFavoredGovernor", m_syncArchive, GovernorTypes{-1}};
    FAutoVariable<int, Governors> m_iDiplomaticFavor{"m_iDiplomaticFavor", m_syncArchive, 0};

    // Existing simulation and stream views borrow the registered values.
    int& points = m_iGovernorPoints.m_value;
    int& indefinite = m_iNeutralizedIndefinitely.m_value;
    bool& considered = m_bTitleConsidered.m_value;
    int& favor = m_iDiplomaticFavor.m_value;
    int& maximum = m_iMaxGovernorTitles;
    GovernorList& instances = m_aPlayerGovernors;
    unsigned& generation = m_aPlayerGovernors.Generation();

    // Standalone factories have no simulation bindings until initialization.
    struct Bindings {
        CulturalIdentity player;
        Simulation::Identity::Context world;
        Simulation::Governors::Rules rules;
    };
    std::unique_ptr<Bindings> standalone;
    CulturalIdentity& player;
    const Simulation::Identity::Context& world;
    const Simulation::Governors::Rules& rules;
    std::span<Simulation::Governors::Site> cities{};
    Simulation::Governors::Events events{};

    std::vector<Simulation::Governors::Hash> traits{}; // Combined civilization and leader traits.
    std::vector<Simulation::Governors::Int> aware{};
    Simulation::Governors::Int society = -1, era = 0;
    std::function<Simulation::Governors::Int(Simulation::Governors::Int, Simulation::Governors::Int)> max_era{};

    Simulation::Governors::GovernorEffects* game_effects = nullptr;
    const GameCore::Map::Player::Visibility::Instance* visibility = nullptr;
    Simulation::Influence::EnvoyOrders* envoys = nullptr;
    GameCore::Game::SecretSocietyManager* societies = nullptr;
    const GameCore::Game::Eras* game_eras = nullptr;
    static void Register(Simulation::Components::PlayerManager&, const char*, Simulation::Components::Factory);
    static const Governors* Get(const Simulation::Components::PlayerManager&, Simulation::Governors::Int);
    static const Governors* Get(const Simulation::Components::PlayerManager&, const Player::IInstance*);
    static const Governors* Get(const Simulation::Components::PlayerManager&, const Player::IInstance&);
    static Governors* Edit(Simulation::Components::PlayerManager&, Simulation::Governors::Int);
    static Governors* Edit(Simulation::Components::PlayerManager&, Player::IInstance*);
    static Governors* Edit(Simulation::Components::PlayerManager&, Player::IInstance&);
    Simulation::Initialization::Initializer* game() const;
    const GameCore::Governor::Instance* GetGovernorByID(Simulation::Governors::Hash id) const;
    GameCore::Governor::Instance* EditGovernorByID(Simulation::Governors::Hash id);
    const Simulation::Governors::Site* GetAssignedCity(const GameCore::Governor::Instance*) const;
    Simulation::Governors::Site* EditAssignedCity(GameCore::Governor::Instance*);
    Simulation::Governors::Site* find(Simulation::Governors::CityID) const;
    void sync();
    void Initialize() override;
    void Initialize(Instance&);
    void Uninitialize() override;
    void Reset();
    void ResetPlayer() override { Reset(); }
    [[nodiscard]] const GovernorList& GetGovernors() const;
    [[nodiscard]] GovernorList::const_iterator begin() const;
    [[nodiscard]] GovernorList::const_iterator end() const;
    [[nodiscard]] Simulation::Governors::Int GetNumGovernors() const;
    [[nodiscard]] Simulation::Governors::Int GetGovernorPoints() const;
    [[nodiscard]] bool HasTitleBeenConsidered() const;
    [[nodiscard]] Simulation::Governors::Int GetTargetGovernor() const;
    [[nodiscard]] Simulation::Governors::Int GetDiplomaticFavor() const;
    [[nodiscard]] bool IsAwareOfSecretSociety(Simulation::Governors::Int type) const;
    [[nodiscard]] Simulation::Governors::Int GetSecretSociety() const;
    GameCore::Governor::Instance* EditAssignedGovernor(const Simulation::Governors::Site&);
    GameCore::Governor::Instance* AddAt(Simulation::Governors::Hash);
    GameCore::Governor::Instance* Add();
    [[nodiscard]] bool HasGovernor(Simulation::Governors::Int type) const;
    [[nodiscard]] const GameCore::Governor::Instance* GetGovernor(Simulation::Governors::Int type) const;
    GameCore::Governor::Instance* EditGovernor(Simulation::Governors::Int type);
    [[nodiscard]] const GameCore::Governor::Instance* GetAssignedGovernor(Simulation::Governors::CityID) const;
    [[nodiscard]] const GameCore::Governor::Instance* GetAssignedGovernor(const Simulation::Governors::Site&) const;

    [[nodiscard]] bool AppointmentExpired(bool human) const;
    [[nodiscard]] Simulation::Governors::Int GetGovernorPointsSpent() const;
    void ChangeGovernorPoints(Simulation::Governors::Int delta);
    void SetTitleConsidered(bool);
    void HandleGovernorTitleMessaging();
    [[nodiscard]] bool CanAppoint() const;
    [[nodiscard]] bool CanPromote() const;
    [[nodiscard]] bool CanEverAppointGovernor(Simulation::Governors::Int type) const;
    [[nodiscard]] bool CanAppointGovernor(Simulation::Governors::Int type) const;
    bool AppointGovernor(Simulation::Governors::Int type);
    [[nodiscard]] bool CanPromoteGovernor(Simulation::Governors::Int type) const;
    [[nodiscard]] bool CanEverEarnPromotion(Simulation::Governors::Int type, Simulation::Governors::Int promotion) const;
    [[nodiscard]] bool CanEarnPromotion(Simulation::Governors::Int type, Simulation::Governors::Int promotion) const;
    [[nodiscard]] bool CanEarnPromotion(const GameCore::Governor::Instance*, Simulation::Governors::Int promotion) const;
    bool PromoteGovernor(Simulation::Governors::Int type, Simulation::Governors::Int promotion);

    [[nodiscard]] bool CanAssignGovernor(Simulation::Governors::Int type, Simulation::Governors::CityID, Simulation::Governors::AssignmentReasons* = nullptr) const;
    [[nodiscard]] bool CanAssignGovernor(const GameCore::Governor::Instance*, const Simulation::Governors::Site*, Simulation::Governors::AssignmentReasons* = nullptr) const;
    void AssignGovernor(Simulation::Governors::Int type, Simulation::Governors::CityID);
    void AssignGovernor(GameCore::Governor::Instance*, Simulation::Governors::Site*);
    void UnassignGovernor(GameCore::Governor::Instance&, bool silent, bool removed);
    void RemoveGovernorFromCity(const Simulation::Governors::Site&);
    [[nodiscard]] bool IsGovernorEstablished(GameCore::Governor::Instance* governor);
    [[nodiscard]] bool HaveIdleGovernors() const;
    [[nodiscard]] Simulation::Governors::Int GetBaseTurnsUntilEstablished() const;
    [[nodiscard]] Simulation::Governors::Int GetTurnsToEstablish(Simulation::Governors::Hash) const;
    [[nodiscard]] bool GetNeutralizedIndefinitely() const;
    void ChangeNeutralizedIndefinitely(Simulation::Governors::Int delta);
    void NeutralizeGovernor(GameCore::Governor::Instance*, Simulation::Governors::Int);
    void DoTurn() override;

    void OnGovernorEstablished(GameCore::Governor::Instance*, Simulation::Governors::Site*);
    void OnGovernorPromoted(GameCore::Governor::Instance*, Simulation::Governors::Int promotion);
    void OnGovernorRemovedFromCity(GameCore::Governor::Instance*, Simulation::Governors::Site*);

    // Convenience for callers holding references to both signal arguments.
    // Linux XP2 RVA 0x23e5ae0
    void OnGovernorEstablished(GameCore::Governor::Instance& g, Simulation::Governors::Site& city) { OnGovernorEstablished(&g, &city); }
    // Linux XP2 RVA 0x23e60e0
    void OnGovernorPromoted(GameCore::Governor::Instance& g, Simulation::Governors::Int p) { OnGovernorPromoted(&g, p); }
    // Linux XP2 RVA 0x23e5ee0
    void OnGovernorRemovedFromCity(GameCore::Governor::Instance& g, Simulation::Governors::Site& city) { OnGovernorRemovedFromCity(&g, &city); }

public:
    void SetTargetGovernor(Simulation::Governors::Int type);
    void ChangeDiplomaticFavor(Simulation::Governors::Int delta);
    // XP2 declaration 0x2b0ae20
    void HandleLogging(String::Basic sEventType, GameCore::Governor::Instance * pkGovernor, GameCore::City::Instance * pkCity);
    // XP2 declaration 0x2b0ccb0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace GameCore::Player

namespace Simulation::Governors {

// The component slot borrows the manager shared by upkeep and governor effects.
struct GovernorComponent final : GameCore::Player::Component::IInstance {
    explicit GovernorComponent(GameCore::Player::Governors& state) : state(state) {}
    GameCore::Player::Governors& state;
    void InitializePlayer(Int) override { state.Initialize(); }
    void ResetPlayer() override { state.Reset(); }
    void Uninitialize() override { state.Uninitialize(); }
};

} // namespace Simulation::Governors
