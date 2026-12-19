# Phases 12 through 14 · Environment and camera

[Campaign tracker](../../Surfaces/../index.html) · [Phase 11 review](../../Surfaces/../Archive/2026-12-18-Phase-11J/Review.html) · [Camera comparison](../../Surfaces/../Phase-10/Camera/index.html)

## 18 December 2026 · Resumption

The team approved ground materials, blending, water, shorelines and coastal effects. Stop before Phase 14. Preserve the existing movement setup and building shells. Keep surfaces simple and easy to revise. The three read-only reviewers cover geography, geometry and traversal. The coordinator handles editor input and archive updates, with one Unreal Codex implementation thread.

The [Phase 11 recovery archive](../../Surfaces/../../../Saved/island-graybox/Checkpoints/Lvl_GrayBox-Phase11-2026-12-18.zip) contains 543 map packages and a manifest. All package hashes were checked before and after archiving. SHA-256 `4b57c3c79bfc59f30f72bf91d3853b1259d1d3eb992b2eaad30bf2fe56c8304b`. This is a level checkpoint and relies on the rest of the project.

The current pawn uses a 4 m camera. The Phase 10 study found that a closer centered view can hide the pine, lighthouse and other cues behind the pawn. Check the P02 shore slope, the station dish and the garden stair turns. The colleague's precise camera setup remains unconfirmed. If pursued later, keep the distance control independent of the perspective control. No change to either setting in these phases.


## 2026-12-18 09:24 -05:00 · 12.A · Baseline

The map has 28.27 km of ground-to-road edges. The fork study placed all 119 crossing centers within 4.56 cm of the mesh edge.

Verified the prior package hashes, clean 503-actor world and current overhead camera. The 68 terrain meshes have no UVs. The road material alone has 17 uses, so the pilot uses world coordinates and actor-local overrides. The 128 m study spans E960–1088 and S1392–1520. The candidate palette is project-owned. No Fab package was adopted. [Explore the road study](../../Surfaces/../../../Saved/island-graybox/Review/12.A/r1/Study.html).

[Evidence](../../Surfaces/../../../Saved/island-graybox/Review/12.A/r1/Review.md)

## 2026-12-18 09:33 -05:00 · 12.B · Ground pilot

The fork held its shape but looked too dark. The temporary trial was removed. The full pass will use lighter asphalt and a softer shoulder.

Fourteen pairs of [matched views](../../Surfaces/../../../Saved/island-graybox/Review/12.B/r1/Compare.html) included three identical outside controls. The approaching road median brightness was only 9.22 on a 255-point scale. The three retained pilot assets have no level bindings. The 543 earlier packages are intact. The mainland and adjacent ledges will share a color field to avoid mismatched edges.

[Evidence](../../Surfaces/../../../Saved/island-graybox/Review/12.B/r1/Review.md)

## 2026-12-18 · 12.C · Mainland

The mainland now separates olive woods, earth, slate, pale sand and faded asphalt. The fork approach brightness rose from 9.22 to 61.8. One clamped, streamed 4,096 × 2,048 color field draws on the five previous vegetation surveys, measured road and beach edges and the actual landforms. It uses no vendor content. [Compare the stages](../../Surfaces/../../../Saved/island-graybox/Review/12.C/r1/Compare.html).

## 2026-12-18 09:52 -05:00 · 12.D · Roads and ledges

The terrain treatment now spans the mainland and 67 outcrop groups. The woodland rings are gone. The camera can still hide the outside drop at HighLip.

The scoped save changed 265 material bindings in 68 external packages. The first same-level reload returned empty terrain and the run stopped. Disk comparison confirmed all 204 actor, mesh and collision payloads were unchanged. The 68 component changes were limited to material references. A clean unload and reload restored all 503 actors with exact geometry and material checks across 76,230 vertices and 151,703 faces. No rollback or second save was necessary. Of the 41 matched views, 39 matched exactly. Six pixels changed across the two aerial views. Map Check reported zero errors and warnings. There were 27 shadow-cache notices and two deprecated query warnings. Review the fork tip and the downhill crest in motion.

[Evidence](../../Surfaces/../../../Saved/island-graybox/Review/12.C/r1/Review.md)

## 2026-12-18 10:17 -05:00 · 12.E · Ground review

Phase 12 passed 553 targets over 5.98 km. The western fork and station road are open. Review the softened divider and HighLip drop before playtesting.

Both walks retained the 4 m camera. No recorded support or camera failures across 122,959 samples. All 376 terrain probes and all 249 sightline comparisons passed. At P02 the probe had a 0.667 mm reserve. The camera obscured the exact downhill HighLip mark in 315 of 315 tests, with a neighboring stone visible throughout. Peak moving frame outside capture windows was 38.06 ms. Sixteen fixed views matched exactly, and the plan changed in only 17 pixels. Clean Map Check. Five shadow clipmap notices appeared after PIE. [Player gallery](../../Surfaces/../../../Saved/island-graybox/Review/12.E/r1/Walks.html) · [Surface comparisons](../../Surfaces/../Archive/2026-12-18-Phase-12E/Review.html) · [Verified 548-package checkpoint](../../Surfaces/../../../Saved/island-graybox/Checkpoints/Lvl_GrayBox-Phase12-2026-12-18.zip).

[Evidence](../../Surfaces/../../../Saved/island-graybox/Review/12.E/r1/Review.md)

## 2026-12-18 10:27 -05:00 · 13.A · Water survey

All seven water surfaces matched their saved shapes and material slots. The sea, lake and reservoir remain at 0, 6 and 46 m.

The sloping brook and vertical fall need different flow directions. The fountain and reflecting pool each use slot 1 of 4. The shoreline mask follows 1,981 rock intersections and four spillway landings. It recorded zero foam at 162,064 protected structure samples. [Water inventory](../../Surfaces/../../../Saved/island-graybox/Review/13.A/Offline-r1/Slots.csv) · [Shore statistics](../../Surfaces/../../../Saved/island-graybox/Review/13.A/r1/ShoreStats.json).

[Evidence](../../Surfaces/../../../Saved/island-graybox/Review/13.A/r1/Events.jsonl)

## 2026-12-18 10:32 -05:00 · 13.B · Water pilot

The revised preview separates the four falls and adds broken foam at exposed rock. The cove and docks remain sheltered.

The first trial softened the breakers into the shallows and merged the spill. The revised mask brought median breaker brightness to 132 versus 79 in shallows. The share of very dark offshore samples dropped from 26.5% to 0.98%. All 13 delayed water views changed, and both dry controls held still. The 4,096 × 2,048 BC7 mask reserves 10.67 MiB including mip levels. The 55 matched pairs include a corrected WreckCape pose. The first offshore camera lay outside the water sheet. A straight edge is still visible from land. [First preview](../../Surfaces/../../../Saved/island-graybox/Review/13.A/r1/Compare.html) · [Revised preview](../../Surfaces/../../../Saved/island-graybox/Review/13.A/r1/Tide/Compare.html).

[Evidence](../../Surfaces/../../../Saved/island-graybox/Review/13.A/r1/Tide/AfterImpact.csv)

## 2026-12-18 10:34 -05:00 · 13.C · Water bodies

Seven actor packages now use the approved water materials. The reload preserved all 860 water-actor vertices, 1,450 faces, slot IDs and collision settings.

Unreal saved only the seven approved actor packages after the pilots. The complete unload and reload restored 503 actors and a clean editor. The 560-package audit matched disk. Water13 contains twelve new assets including four superseded, unbound trial assets. All materials belong to this project. The brook, falls and garden water use separate treatments, with a shared material in both garden basins. [Bindings](../../Surfaces/../../../Saved/island-graybox/Review/13.A/r1/Tide/Proposed.csv) · [Package hashes](../../Surfaces/../../../Saved/island-graybox/Review/13.A/r1/Tide/Manifest.csv).

[Evidence](../../Surfaces/../../../Saved/island-graybox/Review/13.A/r1/Tide/InstallEvents.jsonl)

## 2026-12-18 10:35 -05:00 · 13.D · Water edges

The saved map shows broken surf at exposed rock, quiet docks and four distinct patches of foam below the spillway.

Unreal captured 55 views after reloading. Median brightness was 132 at the breakers and 79 in shallows. Spillway cores measured 172 to 179 against gaps of 63 to 66. All 695 evidence files matched their checksums. Map Check returned zero errors and warnings. The sea still ends at a straight edge against the black sky. Sharp rock facets and the partially obscured brook remain visible in fixed views. [Saved views](../../Surfaces/../../../Saved/island-graybox/Review/13.A/r1/Tide/Compare.html) · [Impact samples](../../Surfaces/../../../Saved/island-graybox/Review/13.A/r1/Tide/SavedImpact.csv).

[Evidence](../../Surfaces/../../../Saved/island-graybox/Review/13.A/r1/Review.md)

## 2026-12-18 11:15 -05:00 · 13.E · Review and pause

Ground and water passes complete. Three shore starts reached 485 targets over 9.74 km. Review the visible sea edge, P02 camera clearance and the station descent.

The normal pawn completed 103 western targets, 254 across the bridge, quay and dam, and 128 on the reference walk. All 212,917 movement samples retained support with no recorded clipping or obstruction. The 4 m camera arm retracted 1.67 mm at the last uphill P02 hold, consistent with the measured slope and a 5.82 mm change in stopping position. Recovery was unobserved because the walk ended there. The pier shows a black gap below a projected sea horizon of about 10 to 14 pixels at 1939 × 863. The tested pier route had at least 1.74 m of lateral clearance after allowing for the capsule. The broad dam crest can hide the water at rest. The 128-target run without screenshots peaked at 36.27 ms, compared with 34.69 ms in 11.J. All 72 moving frames over 50 ms occurred near captures. The highest was 165.23 ms. Final Map Check returned zero errors and warnings. The editor returned to the overhead view, PIE off and no dirty packages. Both phases together changed 75 actor packages and added 17 owned assets. No previous map, vendor package or project setting changed. [Player gallery](../../Surfaces/../../../Saved/island-graybox/Review/13.E/r1/Walks.html) · [Illustrated review](../../Surfaces/../Archive/2026-12-18-Phase-13E/Review.html) · [560-package checkpoint](../../Surfaces/../../../Saved/island-graybox/Checkpoints/Lvl_GrayBox-Phase13-2026-12-18.zip).

[Evidence](../../Surfaces/../../../Saved/island-graybox/Review/13.E/r1/Review.md)

## 18 December 2026 · Phase 13.5

[Blackpine comparison](../../Surfaces/../Blackpine-Camera/index.html)

Temporary faster travel is reserved for test sessions. Keep the normal player speed in the level.

### 13.5A · Shoulder camera

The saved shoulder camera matches Blackpine at 185 cm back, 65 cm right and 45 cm up with a 70° field of view. The GrayBox controller, 600 cm/s speed and spawn are unchanged.

### 13.5B · Scale

Ten house shells span 14–25 m in length and 8–12 m in depth. The admissions drive measures 48 m across. Keep the current scale and check silhouettes from the road.

### 13.5C · Sightlines

At 136 earlier poses, 1,678 of 2,057 previously framed samples fit the shoulder camera. Preserve the partial wreck view at the fork and the stronger view from the apron.

### 13.5D · Route clearance

Of the 1,678 samples in frame, 600 reached the subject, 131 hit cover first and 947 met another surface. The shoulder by the station bend still needs a live descent check.

### 13.5E · Sea horizon

An offshore water surface now fills the gaps beside the cliffs. After reloading, the gap at the pier measured 0.23 px, down from 13.23 px. The new surface has no collision and leaves the playable shore unchanged.

### 13.5F · Final review

All 842 targets passed over 10.47 km of PIE travel. The west route covered 2.07 km, the campus route 4.29 km and the station route 4.11 km. The fresh spawn and all four exits confirmed 600 cm/s. Review the drop on the station bend and the clock from the terrace.

[Interactive review](../../Surfaces/../Archive/2026-12-18-Phase-13.5F/Review.html) · [All 179 player views](../../Surfaces/../../../Saved/island-graybox/Review/13.5F/r1/Walks.html) · [36 coast comparisons](../../Surfaces/../../../Saved/island-graybox/Review/13.5E/r1/Compare.html) · [Checkpoint](../../Surfaces/../../../Saved/island-graybox/Checkpoints/Lvl_GrayBox-Phase13.5-2026-12-18.zip)

**What changed.** The level `/Game/IslandGraybox/Maps/Lvl_GrayBox` uses local copies of the ThirdPerson pawn and game mode under `Camera135`. The new `Water13/Horizon135/M_Offshore` material and one external actor extend the ocean outside the playable 3 × 2 km area. No change to the partner map, movement defaults, original assets, road layout, buildings or foliage. Changes to the source pawn graphs will need separate review in these copies.

**Sightlines to review.** The wreck is visible in part from the west fork and opens up at the apron. The trees hide the bridge until the approach. The spillway and asylum then share a sightline from the bridge. The station junction gives a view back to the stacks and a glimpse of the dish between trees. Retain those openings when testing denser cover.

- On the upper station bend, adjacent ground was visible about 24 m ahead. The exact edge was visible at none of five uphill test points and two of six downhill points. Test how soon a new player recognizes the drop. Keep the shoulder open until then.
- The terrace shows the clock dial with an upward turn. A closer look at the tower picks up the wall and arch only. Review scale in motion before resizing. The dark admissions recess marks the limit of the walk. Revisit the silhouette on the return during lighting.
- High aerial views show water behind the northern ridge. Two 65 m oblique views retain about 2.3 px of gap. The sky is still black. Atmospheric effects and lighting remain for a later phase.

**Verification.** Three fresh shore walks recorded 226,167 route samples and 177 views, followed by a stationary start with two views. No missed footing, camera contact, blocked pawn or spring correction was recorded. The +8° uphill and +15° dish holds and releases stayed stable. The boosted speed cap applied for 686 m across 20 clear transfers. With deceleration, 739 m exceeded 6 m/s. Movement returned to normal at least 14.2 m before each target. Every photo used the regular speed cap. Do not use these mixed-speed runs for pacing or performance estimates.

Map Check reported zero errors and warnings. The level was unloaded and reloaded in the same editor process. No packaged build, new process restart, indoor camera, interior traversal or full free-roam test was performed. The final manifest contains 564 packages and matches the reloaded map. The checkpoint covers those packages and their manifest only. Phase 14 awaits team review.

## 18 December 2026 · Phase 13.5G · Investigation flight

A 15.2 m twin prop replaces the 74 m transport. All 94 checkpoints passed on the 1.33 km walk at normal speed. The aircraft becomes recognizable near the last grove.

[Player views](../../Surfaces/../Archive/2026-12-18-Phase-13.5G/Review.html) · [Checkpoint](../../Surfaces/../../../Saved/island-graybox/Checkpoints/Lvl_GrayBox-Phase13.5G-2026-12-18.zip)

A small utility aircraft fits the investigating party. The high wing spans 19.7 m and the tail rises 5.08 m. Both engines and the damaged outboard wing remain recognizable in the clearing. The earlier fork shots and the Phase 09 fuselage setback refer to the larger transport. The meeting point at P01 stays about 37 m from the wreck center. Review how players find the turn before adding foliage.

Reopened the level and verified the four changed external actors and 560 unchanged packages. The former outboard wing and nose locations now trace to ground. The shore walk reached the east apron, crossed in front of the propellers, passed the western meeting point and first coast turn, then returned around the broken wing and tail. Across 30,451 samples the pawn stayed grounded without camera contact, obstruction or spring-arm correction. The aircraft is an exterior graybox. The wider campaign routes were not rerun. Phase 14 remains paused.

## 2026-12-18 · Phase 14 · Natural environment

Branch island-environment at b61116ffb. The starting checkpoint is [Phase 13.5G](../../Surfaces/../Archive/2026-12-18-Phase-13.5G/Review.html). The four Fab source packs stay in place. The team will test project-owned copies before extending the pilot.

### 14.1 · Asset selection

Reviewed 3,482 assets in four packs. Two silver firs, a low fern, an angular rock and three soil textures are the leading candidates. The initial estimate covers 41 project packages and 18 engine references. No assets changed.

### 14.2 · Baseline restart and approved rocky approach

The first run paused after 70 of 94 targets and made no saves. Retain r1 and repeat the full route in r2. A separate camera study took 24 PIE photographs. Both camera sessions ended cleanly and all 564 level packages matched 13.5G.

The team approved [V4](../../Surfaces/../Concepts/Lazarus-Crash-Site-v4-Rocky-Approach.png). The [revised plan](../../Surfaces/Rocky-Approach.md) keeps the lighthouse 615 m from the wreck, adds a rocky approach and calls for a wider, explorable tower study with possible basement space. The changes so far are references and planning only. The pilot must pass before wider construction.

### 14.2 r2 · Verified before the landscape pilot

[Baseline report](../../Surfaces/../../../Saved/island-graybox/Review/14.2/r2/Review.md) · [28 controls](../../Surfaces/../../../Saved/island-graybox/Review/14.2/r2/Survey.html) · [Elevation study](../../Surfaces/../../../Saved/island-graybox/Review/14.2/r2/Profile.svg) · [Measured tower](../../Surfaces/../../../Saved/island-graybox/Review/14.2/r2/Lighthouse.svg) · [Alternative floor layouts](../../Surfaces/Lighthouse.html)

The normal pawn walked 1,331.31 m at the standard 600 cm/s cap. The coordinator confirmed 94/94 arrivals, 15/15 holds and no ground, obstruction or camera faults across 30,435 samples. Moving wall p95/p99 were 9.280/9.979 ms overall and 9.196/9.839 ms in the pilot. The 30 long samples were all inside excluded photo windows. Compare fixed captures to fixed captures because their exposure and framing differ from PIE. Map Check returned zero errors and warnings. The editor exited play cleanly. All 93 evidence hashes and 564 level packages matched.

The survey confirmed 41 project dependencies and 18 engine references. In 14.3 check the 9.57 m fir canopy and both single-LOD firs. The pilot must preserve the Overlook beacon gap and the Grove and Apron aircraft reveal. P01 and Coast have clear rays toward the lantern when facing it. Check the player's turn on foot. The 94-target benchmark ends back at the apron and does not test the entire lighthouse route.

The tower shaft narrows from 10.70 to 6.56 m. Compare a compact 14 to 10 m taper and a 15 to 12 m alternative at the existing height with a consistent stair and wall assumption in the mock-up. The footprint survey found a level surface at Z38 through the 24 m radius samples. Dry depth, stair clearance and a possible B1 at Z34 remain unverified. Preserve the floor until the team decides on B1.

### 14.3 · First ridge and independent plant assets

[First view](../../Surfaces/../../../Saved/island-graybox/Review/14.3/r1/PassB/Raw/Preview/Overlook.png) · [Dependency report](../../Surfaces/../../../Saved/island-graybox/Review/14.3/r1/Usage/Closure.json) · [Tower study](../../Surfaces/Lighthouse.html)

The first temporary pass preserved the distant light. Its path looked paved and the rocks left too much open ground. Request a stronger right ridge, a dirt track with broken edges and clusters around the left dip. All five temporary actors were removed.

The pilot owns five texture copies, three new materials and three mesh copies under `/Game/IslandGraybox/Nature14/Pilot`. Unreal marked three materials dirty for Nanite while saving the meshes. After checking the usage flags we saved only those three materials. All 11 disk hashes match the report. Hard, soft, management and live links stayed within the pilot or engine. The original 564 packages and 41 source files were preserved. The firs used a fallback under the current voxelization settings. Recheck their appearance and cost in play. The editor was clean with 504 actors and no map changes at this checkpoint.

### 14.3 · Saved clearing and two walks

[Compare 26 views](../../Surfaces/Fieldwork.html) · [Saved actor changes](../../Surfaces/../../../Saved/island-graybox/Review/14.3/r1/Install/Diff.json) · [Reload probes](../../Surfaces/../../../Saved/island-graybox/Review/14.3/r1/Cold/Probes.json) · [Benchmark](../../Surfaces/../../../Saved/island-graybox/Review/14.3/r1/RunG/Walk.json) · [Trail walk](../../Surfaces/../../../Saved/island-graybox/Review/14.3/r1/NotchWalk/Walk.json)

Added the winding soil track, raised the granite shoulder and tucked 45 firs and 454 ferns around the bends. Low patches replaced the spiky verge trial. Two new rock and earth materials brought the pilot asset count to 13. Four new external actor groups hold slopes, cliffs, trunk collision with firs, and low cover. Two backed-up forest groups lost overlapping placeholders. The plane and lighthouse stayed in place.

All six groups and 499 plant placements matched after reopening. Map Check returned zero warnings and errors. All 581 package hashes matched. All 201 support stations and 45 trunks agreed with the plan. Of 162 rock probes, 158 hit rock and four hit soil over buried stone. An independent triangle check explained all four. One of nine old reference probes moved up 21.4 cm at the new shoulder as designed. All aircraft probes held.

| Normal pawn at 600 cm/s | Distance | Targets | Photos | Frames | Floor or camera faults |
|---|---:|---:|---:|---:|---:|
| Original shore route | 1,331.34 m | 94/94 | 15 | 30,430 | 0 |
| Separate trail and escape | 1,651.39 m | 213/213 | 47 | 49,967 | 0 |

Moving wall time at the 95th and 99th percentiles measured 9.13 and 9.70 ms across the benchmark and 9.23 and 9.76 ms inside the pilot. One 87.39 ms frame outside the clearing near E948.49 S1460.00 remains unexplained. A repeat within 10 m peaked at 10 ms across 415 frames. Recheck in 14.10. The second walk is excluded from benchmark statistics.

P01 and Coast preserved the lantern. The path was readable at 56 m while the tower was screened. It returned to view straight ahead at 70 m. Both bypasses, the 115 m join in both directions and the eastern escape passed. The separate trail walk went to station 121 m. The full headland walk awaits the wider terrain. Soften the visible shading boundary at 115 m, avoid rows of ferns and break up the bare apron and distant tree lines. The black sky, simple aircraft and wider landscape remain unfinished.

### 14.4 · Forest canopy and shore walk

18 December 2026 · [Districts](../../Surfaces/../../../Saved/island-graybox/Review/14.4/r1/Districts.csv) · [Reopened aerial](../../Surfaces/../../../Saved/island-graybox/Review/14.4/r1/Cold/Raw/Fixed/Aerial.png) · [Apron in PIE](../../Surfaces/../../../Saved/island-graybox/Review/14.4/r1/RunG/Play/Apron.png) · [Package changes and rollback](../../Surfaces/../../../Saved/island-graybox/Review/14.4/r1/Changes.csv) · [Lighthouse and trail study](../../Surfaces/Shelf-and-beacon.md)

Replaced 231 western and 4,375 regional cone proxies with 417 western and 2,302 regional firs. Kept the grove and the return view of the plane open. The view at 56 m still gives a glimpse of water and the light returns by 70 m. Keep the open stretch beyond the pilot for the crossing and uphill turn.

Adjusted the owned needle material and both fir meshes. At 600 m the calibration silhouette covered 753 pixels compared with 85 initially. The tall fir rebuild flagged six canopy actors. The save stopped and all six files stayed byte-identical. The recovery verified the placements and collision before reopening.

Checked 2,764 fir placements including the pilot and 77,392 trunk triangles after reload. All 2,719 new trunk centres registered and had support. One side trace hit another tree on the Flanks and Parish boundary. Their 34 cm gap is too small for the pawn. Both are at least 40 m from the recorded routes. Check the gap from both sides before dressing. Map Check returned zero errors and warnings. All 603 map and owned packages and 41 source files matched their expected hashes.

The normal shoulder pawn covered 1,331.32 m with 94 arrivals and 15 photo stops. All 30,423 samples had floor support and no camera contact, obstruction or correction. Moving frame times at p95 and p99 were 9.21 and 9.80 ms on the full run and 9.24 and 9.84 ms around the wreck. No moving frame exceeded 50 ms outside warm-up and capture windows. The earlier isolated hitch did not recur. Other district routes have geometric clearance checks in this pass, with live traversal limited to the shore benchmark.

### 14.5 · Woodland margins

18 December 2026 · [Compare 117 views](../../Surfaces/../../../Saved/island-graybox/Review/14.5/r1/Compare.html) · [Clearance replay](../../Surfaces/../../../Saved/island-graybox/Review/14.5/r1/Replay.csv) · [Close pair](../../Surfaces/../../../Saved/island-graybox/Review/14.5/r1/Gap.csv) · [Next terrain and tower study](../../Surfaces/Shelf-and-beacon.md)

Added 3,489 fern instances, 704 shrubs and leaf sprays and 27 pieces of fallen timber in 22 independent groups. All are nonblocking. The apron edges and woodland bends now have patches of cover. The tight trunk pair sits in heavy shade. Brush breaks up the lower opening on both sides. The 56 m water glimpse and 70 m lighthouse reveal remain visible. The 115 m tread still needs its continuation.

Replayed 1,550,539 recorded frames across 14 tracks. Minimum horizontal clearance beyond the plant envelopes was 1.94 m for the pawn and 2.05 m for the shoulder camera and arm. The proposed trail retained at least 5.81 m of sampled clearance. The 4,274 ground checks agreed before placement and after reopening. Map Check returned zero errors and warnings. All 603 prior packages were unchanged and 22 external actor files were added. The level reopened with 552 actors and no dirty packages. The live return walk and final performance test remain ahead.

### 14.6 · A wider lighthouse

18 December 2026 · [Compare 23 angles](../../Surfaces/Beacon.html) · [Floor plans and temporary PIE circuit](../../Surfaces/../../../Saved/island-graybox/Review/14.6/r1/Circulation.html) · [Saved gallery](../../Surfaces/../../../Saved/island-graybox/Review/14.6/r1/Light/Raw/After/Gallery.png) · [Four original packages](../../Surfaces/../../../Saved/island-graybox/Review/14.6/r1/BeaconRollback/Before.json)

Kept the site, cap and height. Widened the shaft from 10.7–6.56 m to 15–12 m and the gallery from 9.08 to 14 m. The 20-sided floor estimate leaves 118 m² outside the stair at entry, about 20 m² more than the 14 m base. A 1.4 m open entrance leads to the stairs, eight return climbs and a final pair of curved flights around the lantern. The protected walking ring and lantern doorway are open. Treads contrast with the darker risers. The model has no room finishes or furnishings.

The early stair openings left only 1.72–1.82 m over the turns. Extended the openings over the entire half landing, protected the edge and rotated the final climb to clear the upper landing. The revised temporary model passed 1,056 clearance checks and 12 door sight checks. A full walk reached 170 targets and 34 photo stops including the basement, gallery, separate lantern and return. All 29,428 samples had floor support and no eye contact or obstruction. The shoulder camera shortened 58 times and recovered each time. The longest interval was about 3.34 seconds at the curved descent.

The temporary basement at Z34 worked with two flights of 12 risers and a 0.30 m longer opening. The actual site had 1,793 level surface samples at Z38 and no second camera hit down to Z30. Neither the water volumes nor rock depth have been proven for excavation. Keep the basement as a future option. The saved level retains the ground and excludes the basement, test ramp and mock floor.

Exactly four backed-up beacon actors changed. After reopening, 994 on-site checks passed with 2.60 m minimum sampled headroom, both doorways clear, 625 matching packages and Map Check at zero errors and warnings. The temporary walk was separate from the permanent site. Recheck dark landings in PIE and replace the below-terrain sea camera at the coast pass.

### 14.6 · The crossing and the shelf

18 December 2026 · [Before and after](../../Surfaces/../../../Saved/island-graybox/Review/14.6/r1/Shelf.html) · [Measured route](../../Surfaces/../../../Saved/island-graybox/Review/14.6/r1/ShelfAxis.csv) · [Overlook](../../Surfaces/../../../Saved/island-graybox/Review/14.6/r1/Shelf/Raw/After/Overlook.png) · [Tower entrance](../../Surfaces/../../../Saved/island-graybox/Review/14.6/r1/Shelf/Raw/After/Out585.png)

Joined the pilot tread at 115 m and carried it through the wooded crossing and uphill turn toward the tower. Between 115 and 605 m on the reference axis the new trail covers about 544 m. The terrain pass added 595 granite blocks including mountain and station bends, 24 firs and 136 ferns in ten separate groups including the path. The service road remains exposed. The first water glimpse and returning beacon are intact. The lighthouse disappears again at the low crossing before coming back into view on the upper shelf.

Five lines of surface samples gave a peak longitudinal grade of 15.42% and a cross slope below 3%. All 5,181 support probes, 1,962 forward and return sight checks and 994 tower checks passed on reload. Map Check reported zero errors and warnings. Fixed views show a hard shoulder on the sloped tread, a bare final stretch and low contrast around the mast. Address the edges in the coastal and overgrowth passes. Check the route and staircase in the permanent level in 14.9.

### 14.7 · Coastal joins

18 December 2026 · [Lighthouse approach](../../Surfaces/../../../Saved/island-graybox/Review/14.7/r1/Ledge/Raw/After/Slant564.png) · [From the sea](../../Surfaces/../../../Saved/island-graybox/Review/14.7/r1/Ledge/Raw/After/Sea.png) · [First cliff attempt](../../Surfaces/../../../Saved/island-graybox/Review/14.7/r1/Install/Raw/After/Rim69.png) · [Revised cliff](../../Surfaces/../../../Saved/island-graybox/Review/14.7/r1/Ledge/Raw/After/Rim69.png) · [Clearance checks](../../Surfaces/../../../Saved/island-graybox/Review/14.7/r1/NetReplay.csv)

Replaced the buried comparison camera with a view over water. Low dry granite and 27 ferns now break up the open headland and the approach to the tower. Kept the doorway, service return and gallery views open. The coast pass includes the shore start, freight and quay edges, sand and capes. The first steep placements looked like isolated columns. Four of the eleven groups were rebuilt, leaving 704 blocks and 15 broader ledges. The waterline is still angular and the cliff finish differs from the surrounding graybox. Leave the water boundary intact for now.

After reopening, 7,030 support probes and 1,962 sightlines passed. The shore survey found no missing inland hits across 5,180 checks. Map Check returned zero errors and warnings. The replay used historical camera and player tracks. The next live walk is in 14.9.

### 14.8 · Overgrowth and trail edges

18 December 2026 · [Approach to the bend](../../Surfaces/../../../Saved/island-graybox/Review/14.8/r1/Install/Raw/After/Out346.png) · [Return from the bend](../../Surfaces/../../../Saved/island-graybox/Review/14.8/r1/Install/Raw/After/Home370.png) · [First join](../../Surfaces/../../../Saved/island-graybox/Review/14.8/r1/Install/Raw/After/EyeIn115.png) · [Seaside](../../Surfaces/../../../Saved/island-graybox/Review/14.8/r1/Install/Raw/After/DLiveSea.png)

Added 1,527 ferns, 453 shrubs and 1,562 tufts in separate groups around road verges, the crash, the trail, keeper grounds and abandoned sites. Preserved the open landing and east escape. After reload, 3,542 plant supports and 5,021 route probes matched. All 1,962 viewing lines stayed open. The 994 lighthouse checks still showed at least 2.60 m of headroom. Map Check returned zero errors and warnings.

At the approach to the bend the new plants break up the straight shoulder, although paired clusters still outline portions of the path. The first junction has a pointed end to the worn surface and a short bare patch before the tread resumes. Check whether this reads as a false turn on the return trip. Keep cosmetic work separate from changes to the walking surface.

### 14.9 · From the shore to the lantern and back

18 December 2026 · [Route](../../Surfaces/../../../Saved/island-graybox/Review/14.9/r1/Itinerary.json) · [Player walk](../../Surfaces/../../../Saved/island-graybox/Review/14.9/r1/Journey/Walk.json) · [First descent](../../Surfaces/../../../Saved/island-graybox/Review/14.9/r1/Journey/Play/FirstCurvedDown.png) · [Return join](../../Surfaces/../../../Saved/island-graybox/Review/14.9/r1/Journey/Play/In115.png)

Walked the saved level from the normal shore start at the 600 cm/s cap, 70° field of view and 185 cm camera arm. The 3,228.14 m route included both aircraft bypasses, the winding trail, all 159 lighthouse targets, a gallery circuit, the lantern, the keeper road spur, a return to the plane and the eastern exit. All 784 targets and 136 photo stops were reached. The 119,301 tracked frames showed no missing ground, airborne steps, camera contact or obstruction. This route is separate from the timed shore benchmark.

The water opens up at 56 m and the lighthouse returns at 70 m. The bend conceals the tower before it comes back into view on the climb. The worn trail ends in a visible point near the first join, but the rising strip beyond remains aligned and visible in both directions. Blend that material during the finish pass.

The arm retracted 52 times in the tower and twice on the keeper leg. All 54 recovered. The longest interval was 3.40 seconds on the curved descent. A straight turn cropped the top of the character’s head. The first descending tread remained visible. Review camera comfort and dark landings in person. The permanent walk excluded the deferred basement.

One of 136 original photos pointed upward during a slowdown on the service spur. The source of the angle change remains uncertain. A separate [keeper road retest](../../Surfaces/../../../Saved/island-graybox/Review/14.9/r1/KeeperRetest/Play/ServiceBack.png) used the same approach and checked the requested and measured rotation before each photo. All 345 points and 10 views passed over 1,931.29 m with no camera retractions or lost footing. The requested pitch of −3° held at the turnaround. No game camera settings changed.

### 14.10 · Reopened shore benchmark and team review

18 December 2026 · [Walk and compare](../../Surfaces/../Archive/2026-12-18-Phase-14/Review.html) · [Fixed and PIE comparisons](../../Surfaces/../../../Saved/island-graybox/Review/14.10/r1/Compare.html) · [Keeper retest](../../Surfaces/../../../Saved/island-graybox/Review/14.9/r1/KeeperComparison.html) · [Restore checkpoint](../../Surfaces/../../../Saved/island-graybox/Checkpoints/Lvl_GrayBox-Phase14-2026-12-18.zip) · [Package changes](../../Surfaces/../Archive/2026-12-18-Phase-14/Delta.csv)

Reopened the saved level and repeated the baseline 1,331.30 m walk at normal speed. All 94 targets and 15 photo stops passed. No ground, camera or obstruction faults appeared in 30,445 recorded frames. The 13 fixed views were captured separately. The full lighthouse walk and keeper retest are separate from these timings.

| Moving frame times in PIE | Median | 95th percentile | 99th percentile |
|---|---:|---:|---:|
| Baseline shore | 8.33 ms | 9.28 ms | 9.98 ms |
| Final shore | 8.33 ms | 9.11 ms | 9.68 ms |
| Baseline clearing | 8.33 ms | 9.20 ms | 9.84 ms |
| Final clearing | 8.33 ms | 9.03 ms | 9.58 ms |

The 26,743 eligible moving intervals exclude warm-up, stationary frames and capture windows. None exceeded 50 ms. The earlier 87 ms hitch near E948 S1460 did not recur. The maximum within 10 m was 35.72 ms. This comparison covers the recorded route and editor setup only.

Map Check returned zero errors and warnings. The editor ended with PIE off and no dirty packages. Against the 564-package baseline, 535 are identical, 105 are new and 29 changed. No packages were removed. All 41 source files matched. The checked map packages have no recorded references back to those pack files. Existing pawn and input prerequisites remain part of the project. Keep the project and plugins with the checkpoint, which contains only the level’s 669 packages and its manifest.

Paused before Phase 15. Review the lighthouse stair camera, landing contrast, 109–115 m material join and angular shoreline. The proposed basement remains a temporary test. Confirm subsurface conditions before authorizing excavation. Keep the level lighting, aircraft detail, cliff finish and building interiors for later design work.
