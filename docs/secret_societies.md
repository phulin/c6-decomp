# Secret societies

The [function records](functions/secret_societies.tsv) cover the XP2
component, discovery, membership and seven game signals. The Linux research
in `c6-re/evidence/linux/tribal-village-boost-resolved.txt` covers the
village listener. The other branches and constants come from the pinned
Linux XP2 image, including manager functions outside the inventory's normal
mode filter. [Direct tests](../tests/GameCore/Game/SecretSocietyManager.cpp) use synthetic
inputs and check state, callback order, seeds and draw counts. There is
no recorded or live comparison for this mode.

## Bindings

The game owns `SecretSocietyManager` in slot 23. Bind the session's
capability manager before initialization. The manager resolves the
game session and the registered diplomatic relations when it attaches.
Standalone tests can set `session` directly. Capability `0x3d643d2e` enables the seven listeners.
Multiplayer accepts human allowances 1 and 2 and bypasses this check for
other players. Single player requires allowance 1 unless the local player
is absent. Changes in allowance affect membership queries immediately.
Awareness remains readable. Reset clears the societies and preserves
subscriptions. Uninitialize also disconnects the listeners.

Supply society definitions in collection order, leaving absent rows empty.
Bind `rules` to the [governor rules](governors.md), `plots` to the
continent layer in the plot yield rules and, for standalone use,
`relations` to the contact manager's diplomatic relations. Bind the game signals' builder or set
`camp` directly. Call `EnvoyOrders::BindGame` to share the influence
manager and dispatch token changes. The manager reads each major's
`governors` binding or its active upkeep. Set each player's
`Governors::societies` and `Governors::game_eras` to read live state
and dispatch appointment events. Link the relations callback
`effects.same_society` to `AreMembersOfSameSociety` for alliance points.
The [test fixture](../tests/GameCore/Game/SecretSocietyManager.cpp) shows the wiring.

## Event order

* The token listener at `0x2dcded0` checks a positive major-to-minor
  delta against the live total including virtual tokens. Eligible rows
  use the minor's current capital or the invalid coordinate. Wonder,
  village and camp events use their plot or unit location.
* Each positive chance on a still-unknown row reaches `0x2dccb90`.
  The geography term starts at 50 and loses 20 per other society created
  on that continent. The awareness term starts at 50 and scales by one
  minus the Q8 fraction of ever-alive majors aware of this society.
  Clamp each term to 10 through 50, scale their sum by the base
  percentage, truncate and clamp to 0 through 100. An eligible attempt
  draws once from gameplay RNG even at either endpoint. The roll must
  be strictly below the threshold.
* Discovery records the origin only on creation. It appends awareness
  before awarding one governor point for the player's first discovery
  across all societies. The caller can then appoint an eligible governor.
  Appointment triggers membership. The join signal precedes notices to
  living members in mutual contact and checks of ever-alive observers.
* Joining and gossip history changes can grant awareness through contact
  and visibility of at least 3, without a society roll. The history signal
  follows insertion at `0x29b1dee`. A visibility setter alone does not
  dispatch it. Name selection in the gossip manager may use RNG separately.
* The era listener at `0x2dcda30` visits created societies, their governor's
  promotions and then members. Each matching earliest era requests one
  notice per member, without checking life state or spending a title.
  The first resolved condition per promotion models the native hash lookup.
  The caller checks eligibility and supplies any promotion choice.
* Leaving a society calls `eastl::remove` at `0x2dcd880` and ignores its
  returned end. The copy loop at `0x2dce910` leaves the old tail intact.
  Removing the first of two members therefore leaves two entries for the
  second member. Removing the last member leaves that entry in place.

Definition loading, archive synchronization and other listeners remain
external. Reports and notices carry identifiers and gameplay arguments.
Logging, localization and display are omitted.
