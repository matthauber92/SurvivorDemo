# Phases 12 and 13 · Ground and water

[Campaign tracker](index.html) · [Phase 11 review](../2026-12-18-Phase-11J/Review.html) · [Camera comparison](../../Phase-10/Camera/index.html)

## 18 December 2026 · Resumption

The team approved ground materials, blending, water, shorelines and coastal effects. Stop before Phase 14. Preserve the existing movement setup and building shells. Keep surfaces simple and easy to revise. The three read-only reviewers cover geography, geometry and traversal. The coordinator handles editor input and archive updates, with one Unreal Codex implementation thread.

The [Phase 11 recovery archive](../../../../Saved/island-graybox/Checkpoints/Lvl_GrayBox-Phase11-2026-12-18.zip) contains 543 map packages and a manifest. All package hashes were checked before and after archiving. SHA-256 `4b57c3c79bfc59f30f72bf91d3853b1259d1d3eb992b2eaad30bf2fe56c8304b`. This is a level checkpoint and relies on the rest of the project.

The current pawn uses a 4 m camera. The Phase 10 study found that a closer centered view can hide the pine, lighthouse and other cues behind the pawn. Check the P02 shore slope, the station dish and the garden stair turns. The colleague's precise camera setup remains unconfirmed. If pursued later, keep the distance control independent of the perspective control. No change to either setting in these phases.


## 2026-12-18 09:24 -05:00 · 12.A · Baseline

The map has 28.27 km of ground-to-road edges. The fork study placed all 119 crossing centers within 4.56 cm of the mesh edge.

Verified the prior package hashes, clean 503-actor world and current overhead camera. The 68 terrain meshes have no UVs. The road material alone has 17 uses, so the pilot uses world coordinates and actor-local overrides. The 128 m study spans E960–1088 and S1392–1520. The candidate palette is project-owned. No Fab package was adopted. [Explore the road study](../../../../Saved/island-graybox/Review/12.A/r1/Study.html).

[Evidence](../../../../Saved/island-graybox/Review/12.A/r1/Review.md)

## 2026-12-18 09:33 -05:00 · 12.B · Ground pilot

The fork held its shape but looked too dark. The temporary trial was removed. The full pass will use lighter asphalt and a softer shoulder.

Fourteen pairs of [matched views](../../../../Saved/island-graybox/Review/12.B/r1/Compare.html) included three identical outside controls. The approaching road median brightness was only 9.22 on a 255-point scale. The three retained pilot assets have no level bindings. The 543 earlier packages are intact. The mainland and adjacent ledges will share a color field to avoid mismatched edges.

[Evidence](../../../../Saved/island-graybox/Review/12.B/r1/Review.md)

## 2026-12-18 · 12.C · Mainland

The mainland now separates olive woods, earth, slate, pale sand and faded asphalt. The fork approach brightness rose from 9.22 to 61.8. One clamped, streamed 4,096 × 2,048 color field draws on the five previous vegetation surveys, measured road and beach edges and the actual landforms. It uses no vendor content. [Compare the stages](../../../../Saved/island-graybox/Review/12.C/r1/Compare.html).

## 2026-12-18 09:52 -05:00 · 12.D · Roads and ledges

The terrain treatment now spans the mainland and 67 outcrop groups. The woodland rings are gone. The camera can still hide the outside drop at HighLip.

The scoped save changed 265 material bindings in 68 external packages. The first same-level reload returned empty terrain and the run stopped. Disk comparison confirmed all 204 actor, mesh and collision payloads were unchanged. The 68 component changes were limited to material references. A clean unload and reload restored all 503 actors with exact geometry and material checks across 76,230 vertices and 151,703 faces. No rollback or second save was necessary. Of the 41 matched views, 39 matched exactly. Six pixels changed across the two aerial views. Map Check reported zero errors and warnings. There were 27 shadow-cache notices and two deprecated query warnings. Review the fork tip and the downhill crest in motion.

[Evidence](../../../../Saved/island-graybox/Review/12.C/r1/Review.md)

## 2026-12-18 10:17 -05:00 · 12.E · Ground review

Phase 12 passed 553 targets over 5.98 km. The western fork and station road are open. Review the softened divider and HighLip drop before playtesting.

Both walks retained the 4 m camera. No recorded support or camera failures across 122,959 samples. All 376 terrain probes and all 249 sightline comparisons passed. At P02 the probe had a 0.667 mm reserve. The camera obscured the exact downhill HighLip mark in 315 of 315 tests, with a neighboring stone visible throughout. Peak moving frame outside capture windows was 38.06 ms. Sixteen fixed views matched exactly, and the plan changed in only 17 pixels. Clean Map Check. Five shadow clipmap notices appeared after PIE. [Player gallery](../../../../Saved/island-graybox/Review/12.E/r1/Walks.html) · [Surface comparisons](../2026-12-18-Phase-12E/Review.html) · [Verified 548-package checkpoint](../../../../Saved/island-graybox/Checkpoints/Lvl_GrayBox-Phase12-2026-12-18.zip).

[Evidence](../../../../Saved/island-graybox/Review/12.E/r1/Review.md)

## 2026-12-18 10:27 -05:00 · 13.A · Water survey

All seven water surfaces matched their saved shapes and material slots. The sea, lake and reservoir remain at 0, 6 and 46 m.

The sloping brook and vertical fall need different flow directions. The fountain and reflecting pool each use slot 1 of 4. The shoreline mask follows 1,981 rock intersections and four spillway landings. It recorded zero foam at 162,064 protected structure samples. [Water inventory](../../../../Saved/island-graybox/Review/13.A/Offline-r1/Slots.csv) · [Shore statistics](../../../../Saved/island-graybox/Review/13.A/r1/ShoreStats.json).

[Evidence](../../../../Saved/island-graybox/Review/13.A/r1/Events.jsonl)

## 2026-12-18 10:32 -05:00 · 13.B · Water pilot

The revised preview separates the four falls and adds broken foam at exposed rock. The cove and docks remain sheltered.

The first trial softened the breakers into the shallows and merged the spill. The revised mask brought median breaker brightness to 132 versus 79 in shallows. The share of very dark offshore samples dropped from 26.5% to 0.98%. All 13 delayed water views changed, and both dry controls held still. The 4,096 × 2,048 BC7 mask reserves 10.67 MiB including mip levels. The 55 matched pairs include a corrected WreckCape pose. The first offshore camera lay outside the water sheet. A straight edge is still visible from land. [First preview](../../../../Saved/island-graybox/Review/13.A/r1/Compare.html) · [Revised preview](../../../../Saved/island-graybox/Review/13.A/r1/Tide/Compare.html).

[Evidence](../../../../Saved/island-graybox/Review/13.A/r1/Tide/AfterImpact.csv)

## 2026-12-18 10:34 -05:00 · 13.C · Water bodies

Seven actor packages now use the approved water materials. The reload preserved all 860 water-actor vertices, 1,450 faces, slot IDs and collision settings.

Unreal saved only the seven approved actor packages after the pilots. The complete unload and reload restored 503 actors and a clean editor. The 560-package audit matched disk. Water13 contains twelve new assets including four superseded, unbound trial assets. All materials belong to this project. The brook, falls and garden water use separate treatments, with a shared material in both garden basins. [Bindings](../../../../Saved/island-graybox/Review/13.A/r1/Tide/Proposed.csv) · [Package hashes](../../../../Saved/island-graybox/Review/13.A/r1/Tide/Manifest.csv).

[Evidence](../../../../Saved/island-graybox/Review/13.A/r1/Tide/InstallEvents.jsonl)

## 2026-12-18 10:35 -05:00 · 13.D · Water edges

The saved map shows broken surf at exposed rock, quiet docks and four distinct patches of foam below the spillway.

Unreal captured 55 views after reloading. Median brightness was 132 at the breakers and 79 in shallows. Spillway cores measured 172 to 179 against gaps of 63 to 66. All 695 evidence files matched their checksums. Map Check returned zero errors and warnings. The sea still ends at a straight edge against the black sky. Sharp rock facets and the partially obscured brook remain visible in fixed views. [Saved views](../../../../Saved/island-graybox/Review/13.A/r1/Tide/Compare.html) · [Impact samples](../../../../Saved/island-graybox/Review/13.A/r1/Tide/SavedImpact.csv).

[Evidence](../../../../Saved/island-graybox/Review/13.A/r1/Review.md)

## 2026-12-18 11:15 -05:00 · 13.E · Review and pause

Ground and water passes complete. Three shore starts reached 485 targets over 9.74 km. Review the visible sea edge, P02 camera clearance and the station descent.

The normal pawn completed 103 western targets, 254 across the bridge, quay and dam, and 128 on the reference walk. All 212,917 movement samples retained support with no recorded clipping or obstruction. The 4 m camera arm retracted 1.67 mm at the last uphill P02 hold, consistent with the measured slope and a 5.82 mm change in stopping position. Recovery was unobserved because the walk ended there. The pier shows a black gap below a projected sea horizon of about 10 to 14 pixels at 1939 × 863. The tested pier route had at least 1.74 m of lateral clearance after allowing for the capsule. The broad dam crest can hide the water at rest. The 128-target run without screenshots peaked at 36.27 ms, compared with 34.69 ms in 11.J. All 72 moving frames over 50 ms occurred near captures. The highest was 165.23 ms. Final Map Check returned zero errors and warnings. The editor returned to the overhead view, PIE off and no dirty packages. Both phases together changed 75 actor packages and added 17 owned assets. No previous map, vendor package or project setting changed. [Player gallery](../../../../Saved/island-graybox/Review/13.E/r1/Walks.html) · [Illustrated review](../2026-12-18-Phase-13E/Review.html) · [560-package checkpoint](../../../../Saved/island-graybox/Checkpoints/Lvl_GrayBox-Phase13-2026-12-18.zip).

[Evidence](../../../../Saved/island-graybox/Review/13.E/r1/Review.md)
