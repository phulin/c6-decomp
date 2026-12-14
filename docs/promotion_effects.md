# XP2 promotion requirement and city level effect

The sampled paths have no identified stock rule. The checks supply definitions and
use the existing requirement and attachment factories with live roster objects.
No live XP2 gameplay comparison was made.

* At 0x2396fd0 the argument string at 0x2e08796 is `UnitPromotionType`.
  XP2 resolves the collection index with a default of UINT32_MAX, queries the
  subject's unit interface and passes the index to HasPromotion (0x2c18330).
  ConstRequirement::SetState (0x2338cd0) handles inversion. The constant leaf
  has no subscription or promotion callback. The subject's weak cache can
  return the previous result while the leaf is alive.
* At 0x2359620 the string at 0x2e98bb6 is `Amount`. The conversion is Q8
  AsInt. The city dispatchers at 0x235eb40 and 0x235eb80 reach slots 0x68
  and 0x70. The typed handlers add the amount or its negative to the city's
  registered m_iMaxUnitLevel field. XP2 assigns the wrapped result through
  FAutoVariable at +0x868. The simulator archives the value directly.

## Lifetime evidence

DWARF lists CityEffect with a derived int at +8 and ConstRequirement with
no additional fields. The native factory chains in target/graph/direct.tsv
are 0x24c0b10 → 0x24c0c20 → 0x24c0e20 and
0x255a0b0 → 0x255a350 → 0x255a630. Each constructor calls its base and
writes its vptr. The complete destructor slots target 0x2431c70 and
0x2436f40. The deleting slots at 0x60 and 0x8 target 0x24332d0 and
0x2435690. Each calls the base destructor then jumps to operator delete.

Clang 18 at -O3 with GNU objdump -drwC -Mintel showed placement construction
callers jumping to each derived constructor. Explicit virtual destruction
used slot 0, and deletion via BaseEffect and SimpleRequirement used slot 8.
The emitted deleting bodies released base state then jumped to operator
delete. The simulator uses a shared effect context and a UnitConstant
reference to UnitConditions. These change layout and constructor arguments.
The test exercises virtual deletion through base pointers as well as factory
ownership and cache expiry.
