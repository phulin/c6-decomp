# Player governors and cultural identity records

Bind `PlayerRecords::governor_stream` to a `PlayerGovernorStream` over the live
[governor manager](governors.md). The player writer and reader use this binding
for both consecutive records after Improvements. Without it both calls go to
the host. The manager owns the roster and refers to the same
[identity player](identity.md) used for loyalty. The binding checks the
owner, parent, activation manager, city rules and identity view when present.

Supply dense governor and promotion definitions with unique hashes in
collection order. Keep the player and the manager's city references valid.
When city loading replaces storage, rebind the site span before the governor
read. The local `sync()` refreshes assigned pressure, nearby governor views
and established title counts after a successful manager read. Modifier
registrations and their restoration belong to the host. Loading does not
replay promotion, assignment or establishment events.

The version 6 manager restores points, recycled slots, indefinite
neutralization, title consideration, target and favor. Version 1 discards
an integer and two type lists, leaving existing points intact. A capacity
change destroys the old slots. An occupied slot survives a capacity match,
including map keys omitted from the saved instance. The version 16 instance
keeps its signed site counter and indefinite counter separately from its
ordered city map and the player's indefinite counter. The promotion array
overlays by hash and the grievance vector replaces its contents from version
9 onward. Version 10 cultural identity stores fourteen signed words in 60
bytes including the version. Route, great work and wonder values use Q8.

The [function records](functions/player_governor_stream.tsv) identify the
Linux XP2 entry points and direct tests. Native archive tracking is outside
the simulation. The container uses the shared [roster checks](initialization.md#reloading-a-populated-roster).
The saved governor ID must select the stated slot. Reading the container
directly also refreshes the borrowed loyalty and city views, including on
an empty replacement. Short reads can leave earlier edits in place. The tests cover version gates, ordered edits, rejected bindings,
recycled allocation, city loyalty and the next governor turn with synthetic
rules. Event callbacks would draw from the gameplay RNG if invoked on load.

## Offline comparison

The supplied `c6-re/docs/linux-player-governors.md` and
`linux-player-cultural-identity.md` describe the current records. The pinned
Linux library supplies the historical gates and restoration paths. Run the
comparison against the two canonical captures with the local research tree.

```sh
python3 tests/player_governor_stream.py /home/phulin/c6-re
```

Cultural identity uses the native owner cuts. The preceding governor record
uses the adjacent end boundary, observed sizes from
`evidence/linux/player-governors.json` and a unique matching header.
The script verifies the digest of the ordered governor record hashes.
The comparison derives synthetic governor indices and takes promotion
hash order from the first instance. Both captures share a setup and each contains
108 governors. Only the fourth player has a nonzero identity field, the
skip-free-city counter. All recorded grievance lists are empty, so nonempty
lists and nonzero Q8 fields have synthetic tests. The version
5 manager, version 9 instances and version 6 identity in the older player-zero
record come from the offsets in `player38-governor9-raw-reader.json` and
`player38-cultural6-raw-reader.json`. Across both archives, all 86 governor records and
86 cultural identity records matched (95,986 bytes). The historical pair
converted from 2,625 bytes to the same 2,877 bytes as the first current
pair. This compares saved bytes and selected decoded fields. No live
native load or whole game restoration was tested.
