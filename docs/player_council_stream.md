# Congress and Influence player records

Congress v12 precedes Cities. The load preserves
the current victory point total and the two unsaved turn markers. Minor bonus
tables resize and overlay previous values. A missing new value throws because
the native resize leaves it uninitialized. Government slot amounts use
positions. A refund has its own version word and resolution hash.

Influence v22 follows Great People points. The considered flag survives either path. Before v3, points and base
income convert from whole units to Q8. Before v14, maximum receipts copy the received counts. An embedded record must agree with its
player ID. These checks and short reads can throw after earlier fields have
changed.

## Evidence

All 86 Congress and 86 Influence records matched byte for byte
(207,260 bytes). All captured refund lists were empty.
