# RC4 baseline — maintainer reports, 17 December 2026

| Build | text | data | bss | BIN | Flash free | Stack space |
|---|---:|---:|---:|---:|---:|---:|
| RC3 |163008|140|58464|163148|692|6928|
| UX1 |157856|140|58464|157996|5844|6928|
| UX2 |159300|140|58472|159440|4400|6920|
| UX3 |159464|140|58480|159604|4236|6912|

All three UX checklists passed according to LU1WBA. No UX image hashes supplied. RC3 exact image is documented separately. UX3 source integrity checked against its manifest before RC4 edits. RC4 changes version strings and output/image-check identity. A subsequent formatting-only patch clarifies TDR key dispatch and a simulator test; it does not change control flow. Minimum stack reservation 6144 B, actual maximum usage not measured. RC4 final image is pending its own hardware validation.
