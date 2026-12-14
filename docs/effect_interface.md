# XP2 modifier effect dispatch

The pinned DWARF declaration in `GameEffects_Interfaces.h:220` gives
`GameEffects::IModifierEffect` one vptr and no virtual destructor. The
constructor at 0x2423800 installs the interface table. Its address point
0x3a708f8 has eleven pure slots. The factory owns each product through
the concrete type's shared control block.

| Byte offset | Interface method | BaseEffect target | GrantStrengthPerAdjacentUnitType target |
|---|---|---|---|
| 0x00 | Initialize | 0x2327cd0 | 0x236d2b0 |
| 0x08 | AttachModifier | 0x2327ce0 | 0x236d3e0 |
| 0x10 | DetachModifier | 0x2327cf0 | 0x236d3f0 |
| 0x18 | BeforeUpdate | 0x2327d00 | 0x236d400 |
| 0x20 | AfterUpdate | 0x2327d10 | 0x236d410 |
| 0x28 | Apply | pure | 0x236d420 |
| 0x30 | Remove | 0x2327d20 | 0x236d6a0 |
| 0x38 | SupportsRemove | 0x2327d30 | 0x24348a0 |
| 0x40 | PushTextArguments | 0x2327d40 | 0x236d6b0 |
| 0x48 | GetMetaDataValue, fixed point | 0x2327d50 | 0x236d6e0 |
| 0x50 | GetMetaDataValue, string | 0x2327d60 | 0x236d6f0 |
| 0x58 | Complete destructor added by each subclass | 0x2431c70 | 0x24348b0 |
| 0x60 | Deleting destructor added by each subclass | 0x2430a30 | 0x24348e0 |

The two subclasses independently inherit the interface at offset zero.
Their table address points in `target/graph/slots.tsv` are 0x3a38698 and
0x3a493b8. Run `python3 tools/effect_interface_assembly.py` to compare
the second subclass's emitted interface entries with those slots. For the
eight constant or empty overrides it also compares Clang 18 output with
the GNU objdump listing, checks direct calls and verifies argument setup
through the virtual dispatch instruction. The factory test exercises all
slots with a test product. It does not instantiate the pending XP2 product.

## Remaining lifetime work

* BaseEffect construction at 0x243bc60 calls IModifierEffect construction
  and replaces the vptr. The complete destructor returns immediately.
  The abstract deleting entry traps with `ud2`. DoNothing at 0x2430a40
  calls the BaseEffect destructor then passes the original pointer to
  unsized delete. The complete slot aliases 0x2431c70.
* DWARF gives BaseEffect, PlayerEffect, CityEffect and UnitEffect eight
  bytes each. The last three dispatch Apply and Remove through typed slots
  0x68 and 0x70. Their object entry pairs are 0x2370dc0 / 0x2370e00,
  0x235eb40 / 0x235eb80 and 0x2371be0 / 0x2371c20 respectively.
  Their direct DWARF subclass counts are 293, 189 and 140, including
  classes outside the pending destructor set.
* The current simulator BaseEffect stores context and declares its
  destructor first. Its factory passes a definition and drops the
  modifier ID on dispatch. XP2 instead supplies an owner in EffectParameters
  at offset 0x18 (constructor 0x241b760). PlayerEffect and UnitEffect
  also carry simulator service references. Reconciling live initialization
  and object dispatch is still required before promoting those lifetimes.
* GrantStrengthPerAdjacentUnitType at 0x24348b0 restores its vptr, releases
  the shared owner at 0x28, then destroys the string at 0x10. The existing
  ModifierId placeholder cannot provide that cleanup. Its constructor,
  both destructor entries and the stateful methods retain their listings.
