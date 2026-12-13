#pragma once

#include "c6/identity.hpp"

#include <cstdint>
#include <deque>
#include <functional>
#include <map>
#include <optional>
#include <span>
#include <string>
#include <variant>
#include <vector>

namespace c6 { struct CityYields; struct CityPurchase; struct AmenitySources; }
namespace c6::secret_societies { struct Manager; }
namespace c6::eras { struct GameEras; }
namespace c6::influence { struct EnvoyOrders; }
namespace c6::visibility { struct Instance; }

namespace c6::governors {

using Int = std::int32_t;
using Hash = std::uint32_t;
using CityID = WorkerCityID;
constexpr CityID unassigned{-1, 0xffffffffu};

// Values are localization keys. The host may translate them for presentation.
using AssignmentReasons = std::map<Hash, std::string>;

struct Governors;
class GovernorEffects;
struct Instance;

// The same player's view of each city, including possible assignments abroad.
struct Site {
    Hash id;
    identity::CulturalIdentity& identity;
    CityYields* yields = nullptr;
    bool revealed = true, at_war = false, can_give_tokens = false, can_receive_influence = false;

    CityPurchase* purchase = nullptr;
    AmenitySources* amenities = nullptr;

    [[nodiscard]] CityID key() const { return {identity.owner, id}; }
    void ChangeYieldModifier(Governors&, Int yield, Int delta);
    void ChangeYieldModifierPerGovernorTitle(Governors&, Int yield, Int delta_q8);
    Int GetYieldModifierPerGovernorTitle(Int yield) const;
};

struct AdjustCityYieldModifier {
    std::vector<Int> yields{}, amounts{};
    bool Initialize(std::span<const Int> yield_types, std::span<const Int> amounts_q8);
    bool Apply(Governors&, Site&) const;
    bool Remove(Governors&, Site&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityYieldModifier
public:
    // XP2 declaration 0x24316b0
    // XP2 declaration 0x24316e0
    virtual ~AdjustCityYieldModifier();  // virtual slot 0
    // XP2 declaration 0x247dc90
    AdjustCityYieldModifier();
    // XP2 declaration 0x23491d0
    static const char * GetTypeName();
    // XP2 declaration 0x23491e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityYieldModifierPerGovernorTitle {
    Int yield = -1, amount_q8 = 0;
    bool Initialize(std::optional<Int> yield_type, std::optional<Int> amount);
    bool Apply(Governors&, Site&) const;
    bool Remove(Governors&, Site&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityYieldModifierPerGovernorTitle
public:
    // XP2 declaration 0x2435cb0
    virtual ~AdjustCityYieldModifierPerGovernorTitle();  // virtual slot 0
    // XP2 declaration 0x257f360
    AdjustCityYieldModifierPerGovernorTitle();
    // XP2 declaration 0x23a3ec0
    static const char * GetTypeName();
    // XP2 declaration 0x23a3ed0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityAmenitiesFromGovernors {
    Int amount = 0;
    bool Initialize(std::optional<Int> amount_q8);
    bool Apply(Governors&, Site&) const;
    bool Remove(Governors&, Site&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityAmenitiesFromGovernors
public:
    // XP2 declaration 0x2435a10
    virtual ~AdjustCityAmenitiesFromGovernors();  // virtual slot 0
    // XP2 declaration 0x2578210
    AdjustCityAmenitiesFromGovernors();
    // XP2 declaration 0x23a29a0
    static const char * GetTypeName();
    // XP2 declaration 0x23a29b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustGovernorIdentityPressure {
    Int amount;
    bool domestic = false, foreign = false, once_per_city = false;
    bool Initialize(std::optional<Int> amount_q8, std::optional<bool> domestic_cities,
                    std::optional<bool> foreign_cities, std::optional<bool> once);
    bool Apply(Governors&, Instance&) const;
    bool Remove(Governors&, Instance&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGovernorIdentityPressure
public:
    // XP2 declaration 0x2435e90
    virtual ~AdjustGovernorIdentityPressure();  // virtual slot 0
    // XP2 declaration 0x25834d0
    AdjustGovernorIdentityPressure();
    // XP2 declaration 0x23a5120
    static const char * GetTypeName();
    // XP2 declaration 0x23a5130
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct GovernorAdjustIdentityPerTitle {
    Int amount;
    bool Initialize(std::optional<Int> amount_q8);
    bool Apply(Governors&, Instance&) const;
    bool Remove(Governors&, Instance&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::GovernorAdjustIdentityPerTitle
public:
    // XP2 declaration 0x2436ce0
    virtual ~GovernorAdjustIdentityPerTitle();  // virtual slot 0
    // XP2 declaration 0x25a0450
    GovernorAdjustIdentityPerTitle();
    // XP2 declaration 0x23ade20
    static const char * GetTypeName();
    // XP2 declaration 0x23ade30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustIgnoreIdentityPressure {
    bool enabled;
    bool Initialize(std::optional<bool> ignore);
    bool Apply(Governors&, Instance&) const;
    bool Remove(Governors&, Instance&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustIgnoreIdentityPressure
public:
    // XP2 declaration 0x2437b00
    virtual ~AdjustIgnoreIdentityPressure();  // virtual slot 0
    // XP2 declaration 0x25f73d0
    AdjustIgnoreIdentityPressure();
    // XP2 declaration 0x23d1af0
    static const char * GetTypeName();
    // XP2 declaration 0x23d1b00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerGovernorPoints {
    Int amount;
    bool Initialize(std::optional<Int> delta_q8);
    bool Apply(Governors&) const;
    bool Remove(Governors&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerGovernorPoints
public:
    // XP2 declaration 0x2436290
    virtual ~AdjustPlayerGovernorPoints();  // virtual slot 0
    // XP2 declaration 0x258e110
    AdjustPlayerGovernorPoints();
    // XP2 declaration 0x23a76c0
    static const char * GetTypeName();
    // XP2 declaration 0x23a76d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustChangeResourcePowerProvidedGovernor {
    Int amount = 0;
    bool Initialize(std::optional<Int> amount_q8);
    bool Apply(Governors&, Instance&) const;
    bool Remove(Governors&, Instance&) const;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameEffects::Effects::AdjustChangeResourcePowerProvidedGovernor
public:
    // XP2 declaration 0x2437570
    virtual ~AdjustChangeResourcePowerProvidedGovernor();  // virtual slot 0
    // XP2 declaration 0x25e8a00
    AdjustChangeResourcePowerProvidedGovernor();
    // XP2 declaration 0x23ce520
    static const char * GetTypeName();
    // XP2 declaration 0x23ce530
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCityCanPurchaseDistricts {
    bool enabled = false;
    bool Initialize(std::optional<bool> can_purchase);
    bool Apply(Governors&, Site&) const;
    bool Remove(Governors&, Site&) const;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameEffects::Effects::AdjustCityCanPurchaseDistricts
public:
    // XP2 declaration 0x2435a50
    virtual ~AdjustCityCanPurchaseDistricts();  // virtual slot 0
    // XP2 declaration 0x2578cd0
    AdjustCityCanPurchaseDistricts();
    // XP2 declaration 0x23a2ba0
    static const char * GetTypeName();
    // XP2 declaration 0x23a2bb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCanFaithPurchaseDistricts {
    bool enabled = false;
    bool Initialize(std::optional<bool> can_purchase);
    bool Apply(Governors&, Instance&) const;
    bool Remove(Governors&, Instance&) const;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameEffects::Effects::AdjustCanFaithPurchaseDistricts
public:
    // XP2 declaration 0x2437550
    virtual ~AdjustCanFaithPurchaseDistricts();  // virtual slot 0
    // XP2 declaration 0x25e84a0
    AdjustCanFaithPurchaseDistricts();
    // XP2 declaration 0x23ce440
    static const char * GetTypeName();
    // XP2 declaration 0x23ce450
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustExtraHealGovernor {
    Int amount = 0;
    bool Initialize(std::optional<Int> amount_q8);
    bool Apply(Governors&, Instance&) const;
    bool Remove(Governors&, Instance&) const;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameEffects::Effects::AdjustExtraHealGovernor
public:
    // XP2 declaration 0x24378f0
    virtual ~AdjustExtraHealGovernor();  // virtual slot 0
    // XP2 declaration 0x25f2040
    AdjustExtraHealGovernor();
    // XP2 declaration 0x23d02e0
    static const char * GetTypeName();
    // XP2 declaration 0x23d02f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustFeatureNoImprovementAppealGovernor {
    Int amount = 0;
    bool Initialize(std::optional<Int> amount_q8);
    bool Apply(Governors&, Instance&) const;
    bool Remove(Governors&, Instance&) const;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameEffects::Effects::AdjustFeatureNoImprovementAppealGovernor
public:
    // XP2 declaration 0x2437910
    virtual ~AdjustFeatureNoImprovementAppealGovernor();  // virtual slot 0
    // XP2 declaration 0x25f25a0
    AdjustFeatureNoImprovementAppealGovernor();
    // XP2 declaration 0x23d03c0
    static const char * GetTypeName();
    // XP2 declaration 0x23d03d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct GovernorAdjustCityTokensGranted {
    Int amount = 0;
    bool Initialize(std::optional<Int> amount_q8);
    bool Apply(Governors&, Instance&) const;
    bool Remove(Governors&, Instance&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::GovernorAdjustCityTokensGranted
public:
    // XP2 declaration 0x2436ca0
    virtual ~GovernorAdjustCityTokensGranted();  // virtual slot 0
    // XP2 declaration 0x259f990
    GovernorAdjustCityTokensGranted();
    // XP2 declaration 0x23adae0
    static const char * GetTypeName();
    // XP2 declaration 0x23adaf0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct GovernorAdjustCityTokensGrantedModifier {
    Int percent = 0;
    bool Initialize(std::optional<Int> percent_q8);
    bool Apply(Governors&, Instance&) const;
    bool Remove(Governors&, Instance&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier
public:
    // XP2 declaration 0x2436cc0
    virtual ~GovernorAdjustCityTokensGrantedModifier();  // virtual slot 0
    // XP2 declaration 0x259fef0
    GovernorAdjustCityTokensGrantedModifier();
    // XP2 declaration 0x23adc80
    static const char * GetTypeName();
    // XP2 declaration 0x23adc90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct GovernorAdjustCityCopyLuxuriesForImport {
    bool Initialize();
    bool Apply(Governors&, Instance&) const;
    bool Remove(Governors&, Instance&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport
public:
    // XP2 declaration 0x2436c80
    virtual ~GovernorAdjustCityCopyLuxuriesForImport();  // virtual slot 0
    // XP2 declaration 0x259f430
    GovernorAdjustCityCopyLuxuriesForImport();
    // XP2 declaration 0x23ad9d0
    static const char * GetTypeName();
    // XP2 declaration 0x23ad9e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct GovernorAdjustCityCopyStrategicsForImport {
    bool Initialize();
    bool Apply(Governors&, Instance&) const;
    bool Remove(Governors&, Instance&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport
public:
    // XP2 declaration 0x2438b40
    virtual ~GovernorAdjustCityCopyStrategicsForImport();  // virtual slot 0
    // XP2 declaration 0x261e500
    GovernorAdjustCityCopyStrategicsForImport();
    // XP2 declaration 0x23dca40
    static const char * GetTypeName();
    // XP2 declaration 0x23dca50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustGovernorAlliancePoints {
    Int amount = 0;
    bool Initialize(std::optional<Int> amount_q8);
    bool Apply(Governors&, Instance&) const;
    bool Remove(Governors&, Instance&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGovernorAlliancePoints
public:
    // XP2 declaration 0x24379e0
    virtual ~AdjustGovernorAlliancePoints();  // virtual slot 0
    // XP2 declaration 0x25f42f0
    AdjustGovernorAlliancePoints();
    // XP2 declaration 0x23d0d70
    static const char * GetTypeName();
    // XP2 declaration 0x23d0d80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

// Spelling follows the XP2 effect class.
struct AdjustGovernorGrievenceScore {
    Int score = 0, turns = 0;
    bool Initialize(std::optional<Int> score_q8, std::optional<Int> turns_q8);
    bool Apply(Governors&, Instance&) const;
    bool Remove(Governors&, Instance&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGovernorGrievenceScore
public:
    // XP2 declaration 0x2437a00
    virtual ~AdjustGovernorGrievenceScore();  // virtual slot 0
    // XP2 declaration 0x25f4850
    AdjustGovernorGrievenceScore();
    // XP2 declaration 0x23d0e50
    static const char * GetTypeName();
    // XP2 declaration 0x23d0e60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPreventStructuralDamage {
    bool prevent = false;
    bool Initialize(std::optional<bool> value);
    bool Apply(Governors&, Instance&) const;
    bool Remove(Governors&, Instance&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPreventStructuralDamage
public:
    // XP2 declaration 0x24381e0
    virtual ~AdjustPreventStructuralDamage();  // virtual slot 0
    // XP2 declaration 0x2609760
    AdjustPreventStructuralDamage();
    // XP2 declaration 0x23d61d0
    static const char * GetTypeName();
    // XP2 declaration 0x23d61e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct Modifier {
    Int promotion;
    std::variant<AdjustCityYieldModifier, AdjustGovernorIdentityPressure,
        GovernorAdjustIdentityPerTitle, AdjustIgnoreIdentityPressure,
        AdjustChangeResourcePowerProvidedGovernor, AdjustCityCanPurchaseDistricts,
        AdjustCanFaithPurchaseDistricts, AdjustFeatureNoImprovementAppealGovernor,
        AdjustCityYieldModifierPerGovernorTitle, AdjustCityAmenitiesFromGovernors,
        GovernorAdjustCityTokensGranted, GovernorAdjustCityTokensGrantedModifier,
        GovernorAdjustCityCopyLuxuriesForImport, GovernorAdjustCityCopyStrategicsForImport,
        AdjustExtraHealGovernor, AdjustGovernorAlliancePoints, AdjustGovernorGrievenceScore,
        AdjustPreventStructuralDamage> effect;
    std::string id{}; // Optional explicit join to the modifier library.
};

struct Promotion {
    bool base = false;
    std::vector<Int> prerequisites{}, earliest_eras{};
    Hash hash = 0;
};

struct Definition {
    Hash hash = 0;
    std::string name{};
    Int pressure = 8, transition_strength = 100;
    bool city_state = false, foreign_major = false, cannot_assign = false;
    std::vector<Int> promotions{}, societies{};
    std::optional<Hash> trait{};
    Hash GetGovernorTypeHash() const;

#if 0 // XP2 scaffold
// GameCore::Definition::Governor
public:
    // XP2 declaration 0x2236850
    Definition();
    // XP2 declaration 0x227c760
    // XP2 declaration 0x227c7d0
    virtual ~Definition();  // virtual slot 0
    // No separate body
    Definition(const GameCore::Definition::Governor &);
    // No separate body
    Definition(GameCore::Definition::Governor &&);
    // No separate body
    GameCore::Definition::Governor & operator=(const GameCore::Definition::Governor &);
    // No separate body
    GameCore::Definition::Governor & operator=(GameCore::Definition::Governor &&);
    // XP2 declaration 0x2294f30
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2236960
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x20e9f30  stock catalog-id
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22d4070
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x20e9870  stock catalog-id
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231c4d0
    const char * GetTypeName() const;
    // XP2 declaration 0x2118f20  stock definition
    bool IsAssignCityState() const;
    // XP2 declaration 0x2236970
    void SetIsAssignCityState(bool assignCityState);
    // No separate body
    const char * GetDescription() const;
    // XP2 declaration 0x21fb3e0
    void SetDescription(const char * description);
    // XP2 declaration 0x2104340
    const char * GetGovernorType() const;
    // XP2 declaration 0x21fb400
    void SetGovernorType(const char * governorType);
    // XP2 declaration 0x21d5ca0  stock definition
    int32 GetIdentityPressure() const;
    // XP2 declaration 0x2236980
    void SetIdentityPressure(int32 identityPressure);
    // No separate body
    const char * GetImage() const;
    // XP2 declaration 0x21fb440
    void SetImage(const char * image);
    // XP2 declaration 0x295d3d0
    const char * GetName() const;
    // XP2 declaration 0x21fb460
    void SetName(const char * name);
    // XP2 declaration 0x29e1300  stock definition
    const char * GetShortTitle() const;
    // XP2 declaration 0x21fb480
    void SetShortTitle(const char * shortTitle);
    // XP2 declaration 0x2b0d540  stock definition
    const char * GetTitle() const;
    // XP2 declaration 0x21fb4a0
    void SetTitle(const char * title);
    // XP2 declaration 0x2b0d5d0  stock definition
    const char * GetTraitType() const;
    // XP2 declaration 0x2b0d600  stock definition
    uint32 GetTraitTypeHash() const;
    // XP2 declaration 0x21fb4c0
    void SetTraitType(const char * traitType);
    // XP2 declaration 0x27d8130  stock definition
    int32 GetTransitionStrength() const;
    // XP2 declaration 0x2236990
    void SetTransitionStrength(int32 transitionStrength);
    // XP2 declaration 0x21192f0  stock definition
    const GameCore::Definition::GovernorPromotionReferenceCollection & GetPromotionCollection() const;
    // XP2 declaration 0x2295210
    void SetPromotionCollection(GameCore::Definition::GovernorPromotionReferenceCollection && promotionCollection);
    // XP2 declaration 0x2118eb0
    const GameCore::Definition::SecretSocietyReferenceCollection & GetSecretSocietyCollection() const;
    // XP2 declaration 0x2295590
    void SetSecretSocietyCollection(GameCore::Definition::SecretSocietyReferenceCollection && secretSocietyCollection);
    // XP2 declaration 0x231c4a0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
#endif // XP2 scaffold
};

struct GovernorCannotAssign {
    Hash hash;
    bool disabled;
    Hash GetGovernorTypeHash() const;
    bool IsCannotAssign() const;

#if 0 // XP2 scaffold
// GameCore::Definition::GovernorCannotAssign
public:
    // XP2 declaration 0x2236c00
    GovernorCannotAssign();
    // XP2 declaration 0x227c850
    // XP2 declaration 0x227c880
    virtual ~GovernorCannotAssign();  // virtual slot 0
    // No separate body
    GovernorCannotAssign(const GameCore::Definition::GovernorCannotAssign &);
    // No separate body
    GovernorCannotAssign(GameCore::Definition::GovernorCannotAssign &&);
    // No separate body
    GameCore::Definition::GovernorCannotAssign & operator=(const GameCore::Definition::GovernorCannotAssign &);
    // No separate body
    GameCore::Definition::GovernorCannotAssign & operator=(GameCore::Definition::GovernorCannotAssign &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2236c40
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22d50b0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x21d7130
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231c590
    const char * GetTypeName() const;
    // XP2 declaration 0x2236c50
    void SetIsCannotAssign(bool cannotAssign);
    // No separate body
    const char * GetGovernorType() const;
    // XP2 declaration 0x21fb740
    void SetGovernorType(const char * governorType);
    // XP2 declaration 0x231c560
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
#endif // XP2 scaffold
};

struct Rules {
    // Collection ordinals index both vectors. References retain definition order.
    std::vector<Definition> governors{};
    std::vector<Promotion> promotions{};
    std::vector<Modifier> modifiers{};
    std::vector<std::pair<Int, Int>> replacements{}; // Base and replacement row index.
    Int base_turns = 5, max_appointments = 8;
    std::vector<std::optional<GovernorCannotAssign>> assignment_rules{};
    const Definition* FindGovernor(Hash index_or_hash) const;

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>
public:
    // XP2 declaration 0x2246bd0
    DefinitionCollectionWithTypeIndex();
    // No separate body
    DefinitionCollectionWithTypeIndex(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor> &);
    // No separate body
    DefinitionCollectionWithTypeIndex(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor> &&);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor> & operator=(const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor> &);
    // No separate body
    GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor> & operator=(GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor> &&);
    // XP2 declaration 0x2249070
    ~DefinitionCollectionWithTypeIndex();
    // XP2 declaration 0x22a1240
    void clear();
    // XP2 declaration 0x22d4040
    void reserve(uint32_t count);
    // XP2 declaration 0x22d4080
    void push_back(GameCore::Definition::Governor * value);
    // XP2 declaration 0x2294f10
    c6::governors::Rules::iterator begin();
    // XP2 declaration 0x2104320
    c6::governors::Rules::const_iterator begin() const;
    // No separate body
    c6::governors::Rules::const_iterator cbegin() const;
    // XP2 declaration 0x2294f20
    c6::governors::Rules::iterator end();
    // XP2 declaration 0x2104330
    c6::governors::Rules::const_iterator end() const;
    // No separate body
    c6::governors::Rules::const_iterator cend() const;
    // XP2 declaration 0x20e9850  stock catalog-lookup
    const GameCore::Definition::Governor * At(uint32_t index) const;
    // XP2 declaration 0x2295660
    const GameCore::Definition::Governor * AtRow(int32_t rowid) const;
    // No separate body
    const GameCore::Definition::Governor * Find(const char *) const;
    // No separate body
    int32_t FindIndex(uint32_t) const;
    // No separate body
    int32_t FindIndex(const char *) const;
    // XP2 declaration 0x20e98f0
    uint32_t size() const;
    // XP2 declaration 0x20e9840
    uint32_t GetCount() const;
#endif // XP2 scaffold
};

struct CityOrder {
    bool operator()(CityID a, CityID b) const;
};

struct Instance {
    Hash id = 0xffffffffu;
    Int owner = -1, type = -1;
    std::string name{};
    CityID assigned = unassigned;
    std::map<CityID, Int, CityOrder> turns{};
    std::vector<std::uint8_t> promotions{};
    Hash promotion_count = 0; // Cached during initialization, retained across Uninitialize.
    std::vector<std::size_t> attached{}; // Indices in Rules::modifiers.
    bool established = false, city_state = false, foreign_major = false;
    // Saved independently of the established-city map and player-wide counter.
    Int turns_on_site = 0, neutralized_indefinitely = 0;
    Int neutralized = 0, pressure = 0, per_title = 0, ignore_pressure = 0;
    Int domestic = 0, foreign = 0, domestic_once = 0, foreign_once = 0;

    Int resource_power_change = 0, faith_purchase_districts = 0;

    Int extra_heal = 0;
    void ChangeExtraHeal(Int delta);
    [[nodiscard]] Int GetExtraHeal() const;

    Int feature_no_improvement_appeal = 0;
    void ChangeFeatureNoImprovementAppealModifier(Int delta);
    [[nodiscard]] Int GetFeatureNoImprovementAppealModifier() const;

    Int alliance_points = 0, prevent_structural_damage = 0;
    std::vector<std::pair<Int, Int>> grievances{}; // Score and turn interval, in application order.
    void ChangeAlliancePoints(Int delta);
    [[nodiscard]] Int GetAlliancePoints() const;
    void ChangePreventStructuralDamage(Int delta);
    [[nodiscard]] bool GetPreventStructuralDamage() const;
    void AddModifiedGrievancePoints(Int score, Int turns);
    void RemoveModifiedGrievancePoints(Int score, Int turns);
    [[nodiscard]] Int GetModifiedGrievancePointsCalculated(Int turn) const;

    explicit Instance(const Rules& rules = {});
    // Linux XP2 RVA 0x2b0da30
    Instance(const Instance&) = default;
    // Linux XP2 RVA 0x2a36c90
    ~Instance() = default;
    void Initialize(const Rules&);
    void Uninitialize();
    void SetID(Hash);
    void SetOwner(Int);
    void SetType(Int);
    void SetName(std::string);
    [[nodiscard]] std::string GetName() const;
    void SetGovernCityState(bool);
    void SetAssignToMajorCiv(bool);
    Hash GetID() const;
    Int GetType() const;
    bool IsEstablished() const;
    CityID GetComponentID() const;
    Int GetOwner() const;
    const Definition* GetDefinition(const Rules&) const;
    bool IsGovernCityState() const;
    bool CanAssignToMajorCiv() const;
    CityID GetAssignedCityID() const;
    void SetAssignedCityID(CityID);
    void ClearAssignedCityID();
    Site* EditAssignedCity(Governors&);
    void ResetTurnsOnSite(CityID);
    void ChangeFaithPurchaseDistricts(Int delta);
    [[nodiscard]] bool GetCanFaithPurchaseDistricts() const;

    void ChangeResourcePowerProvidedChange(Int delta);
    [[nodiscard]] Int GetResourcePowerProvidedChange() const;
    [[nodiscard]] bool HasPromotion(Int promotion) const;
    void SetPromotion(Int promotion);
    [[nodiscard]] Int GetNumTitles() const;
    [[nodiscard]] Int GetIdentityPerTitle() const;
    [[nodiscard]] Int GetIdentityPressureDomestic() const;
    [[nodiscard]] Int GetIdentityPressureForeign() const;
    [[nodiscard]] Int GetIdentityPressureDomesticOncePerCity() const;
    [[nodiscard]] Int GetIdentityPressureForeignOncePerCity() const;
    [[nodiscard]] Int GetIdentityPressure() const;
    void EditIdentityPressure(Governors&, Int);
    void EditIdentityPressureDomestic(Governors&, Int);
    void EditIdentityPressureForeign(Governors&, Int);
    void EditIdentityPressureDomesticOncePerCity(Governors&, Int);
    void EditIdentityPressureForeignOncePerCity(Governors&, Int);
    void ChangeIdentityPerTitle(Governors&, Int);
    void ChangeIgnoreIdentityPressure(Governors&, Int);
    [[nodiscard]] bool GetIgnoreIdentityPressure() const;

    [[nodiscard]] Site* GetAssignedCity(const Governors&) const;
    [[nodiscard]] Int GetTurnsOnSite(CityID) const;
    void EditTurnsOnSite(Governors&, CityID, Int);
    void SetEstablished(Governors&, bool);
    [[nodiscard]] Int GetNeutralizedTurns(const Governors&) const;
    void ChangeNeutralizedTurns(Governors&, Int);

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Governor::Instance
public:
    // No separate body
    bool GetNeutralizedIndefinitely() const;
    // No separate body
    void ChangeNeutralizedIndefinitely(int);
    // XP2 declaration 0x2a37710
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

enum class Signal { established, assigned, removed, promoted, appointed };

struct Events {
    std::function<void(Signal, const Instance&, Site*, Int promotion)> signal{};
    // The first integer is governor type, points delta or yield index, by hash.
    std::function<void(Hash, Int owner, Int, Int promotion, CityID)> report{};
    std::function<void(Hash, Int owner, CityID)> notify{};
    std::function<void()> update_blocking{};
    std::function<void(Int amount, bool)> change_favor{};
};

struct Governors {
    identity::Player& player;
    const identity::Context& world;
    const Rules& rules;
    std::span<Site> cities{};
    Events events{};

    // Active slot order is independent of the generation bits in the ID.
    std::map<Hash, Instance> instances{};
    std::deque<Hash> free_slots{};
    Hash capacity = 0, generation = 0;
    Int points = 0, maximum = static_cast<Int>(rules.promotions.size());
    Int indefinite = 0, target = -1, favor = 0;
    bool considered = false;
    std::vector<Hash> traits{}; // Combined civilization and leader traits.
    std::vector<Int> aware{};
    Int society = -1, era = 0;
    std::function<Int(Int, Int)> max_era{};

    GovernorEffects* game_effects = nullptr;
    const visibility::Instance* visibility = nullptr;
    influence::EnvoyOrders* envoys = nullptr;
    secret_societies::Manager* societies = nullptr;
    const eras::GameEras* game_eras = nullptr;
    const Instance* GetGovernorByID(Hash id) const;
    Instance* EditGovernorByID(Hash id);
    const Site* GetAssignedCity(const Instance*) const;
    Site* EditAssignedCity(Instance*);
    Site* find(CityID) const;
    void sync();
    void Initialize();
    void Uninitialize();
    void Reset();
    [[nodiscard]] const std::map<Hash, Instance>& GetGovernors() const;
    [[nodiscard]] std::map<Hash, Instance>::const_iterator begin() const;
    [[nodiscard]] std::map<Hash, Instance>::const_iterator end() const;
    [[nodiscard]] Int GetNumGovernors() const;
    [[nodiscard]] Int GetGovernorPoints() const;
    [[nodiscard]] bool HasTitleBeenConsidered() const;
    [[nodiscard]] Int GetTargetGovernor() const;
    [[nodiscard]] Int GetDiplomaticFavor() const;
    [[nodiscard]] bool IsAwareOfSecretSociety(Int type) const;
    [[nodiscard]] Int GetSecretSociety() const;
    Instance* EditAssignedGovernor(const Site&);
    void ClearInstances();
    void DestroyInstances();
    void Reserve(Hash);
    Instance* AddAt(Hash);
    void AddBlock();
    Instance* Add();
    [[nodiscard]] bool HasGovernor(Int type) const;
    [[nodiscard]] const Instance* GetGovernor(Int type) const;
    Instance* EditGovernor(Int type);
    [[nodiscard]] const Instance* GetAssignedGovernor(CityID) const;
    [[nodiscard]] const Instance* GetAssignedGovernor(const Site&) const;

    [[nodiscard]] bool AppointmentExpired(bool human) const;
    [[nodiscard]] Int GetGovernorPointsSpent() const;
    void ChangeGovernorPoints(Int delta);
    void SetTitleConsidered(bool);
    void HandleGovernorTitleMessaging();
    [[nodiscard]] bool CanAppoint() const;
    [[nodiscard]] bool CanPromote() const;
    [[nodiscard]] bool CanEverAppointGovernor(Int type) const;
    [[nodiscard]] bool CanAppointGovernor(Int type) const;
    bool AppointGovernor(Int type);
    [[nodiscard]] bool CanPromoteGovernor(Int type) const;
    [[nodiscard]] bool CanEarnPromotion(Int type, Int promotion) const;
    [[nodiscard]] bool CanEarnPromotion(const Instance*, Int promotion) const;
    bool PromoteGovernor(Int type, Int promotion);

    [[nodiscard]] bool CanAssignGovernor(Int type, CityID, AssignmentReasons* = nullptr) const;
    [[nodiscard]] bool CanAssignGovernor(const Instance*, const Site*, AssignmentReasons* = nullptr) const;
    void AssignGovernor(Int type, CityID);
    void AssignGovernor(Instance*, Site*);
    void UnassignGovernor(Instance&, bool silent, bool removed);
    void RemoveGovernorFromCity(const Site&);
    [[nodiscard]] bool HaveIdleGovernors() const;
    [[nodiscard]] Int GetBaseTurnsUntilEstablished() const;
    [[nodiscard]] Int GetTurnsToEstablish(Hash) const;
    [[nodiscard]] bool GetNeutralizedIndefinitely() const;
    void ChangeNeutralizedIndefinitely(Int delta);
    void NeutralizeGovernor(Instance*, Int);
    void DoTurn();

    void OnGovernorEstablished(Instance*, Site*);
    void OnGovernorPromoted(Instance*, Int promotion);
    void OnGovernorRemovedFromCity(Instance*, Site*);

    // Convenience for callers holding references to both signal arguments.
    // Linux XP2 RVA 0x23e5ae0
    void OnGovernorEstablished(Instance& g, Site& city) { OnGovernorEstablished(&g, &city); }
    // Linux XP2 RVA 0x23e60e0
    void OnGovernorPromoted(Instance& g, Int p) { OnGovernorPromoted(&g, p); }
    // Linux XP2 RVA 0x23e5ee0
    void OnGovernorRemovedFromCity(Instance& g, Site& city) { OnGovernorRemovedFromCity(&g, &city); }

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Player::Governors
public:
    // XP2 declaration 0x2b09410  stock game-access
    static const GameCore::Player::Governors & Get(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2b09440  stock game-access
    static const GameCore::Player::Governors & Get(const GameCore::Player::IInstance * pkPlayer);
    // XP2 declaration 0x2b09460  stock game-access
    static const GameCore::Player::Governors & Get(const GameCore::Player::IInstance & kPlayer);
    // XP2 declaration 0x2b09480  stock game-access
    static GameCore::Player::Governors & Edit(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2b094b0  stock game-access
    static GameCore::Player::Governors & Edit(GameCore::Player::IInstance * pkPlayer);
    // XP2 declaration 0x2b094d0  stock game-access
    static GameCore::Player::Governors & Edit(GameCore::Player::IInstance & kPlayer);
    // XP2 declaration 0x2b094f0
    static void Register(const char * pszComponentID, GameCore::Player::CreateComponentFunc kFunc);
    // XP2 declaration 0x2b09560
    static GameCore::Player::Governors * Create();
    // XP2 declaration 0x2b095d0
    Governors();
    // XP2 declaration 0x2b09880
    // XP2 declaration 0x2b09900
    virtual ~Governors();  // virtual slot 0
    // XP2 declaration 0x2b0b100
    const bool CanEverEarnPromotion(GameCore::GovernorTypes eGovernor, GameCore::GovernorPromotionTypes ePromotion) const;
    // XP2 declaration 0x2b0c910
    bool IsGovernorEstablished(GameCore::Governor::Instance * pkGovernor);
    // No separate body
    void SetMaxGovernorTitles(int);
    // No separate body
    const int GetMaxGovernorTitles() const;
    // XP2 declaration 0x242bd00
    void SetTargetGovernor(GameCore::GovernorTypes eGovernor);
    // XP2 declaration 0x242bd30
    void ChangeDiplomaticFavor(int iDelta);
    // XP2 declaration 0x2b0ae20
    void HandleLogging(String::Basic sEventType, GameCore::Governor::Instance * pkGovernor, GameCore::City::Instance * pkCity);
    // XP2 declaration 0x2b0ccb0
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

} // namespace c6::governors
