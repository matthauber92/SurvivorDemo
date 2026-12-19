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

## Phase 15 · Crash site and lighthouse

The [V4 landscape](../../Surfaces/../Concepts/Lazarus-Crash-Site-v4-Rocky-Approach.png) guides the shapes and atmosphere. The [V2 aircraft](../../Surfaces/../Concepts/Lazarus-Crash-Site-v2-Twin-Prop.png) guides the close view. Keep the twin prop, broken wing, 615 m separation, grade, mast and gallery. Leave the ground floor intact above the optional basement. Review the glow of the beacon through the 56 m water glimpse, 70 m reveal and the crossing below the shelf. The environment should remain navigable with the existing shoulder camera.

Started on island-environment from the [669-package Phase 14 checkpoint](../../Surfaces/../Archive/2026-12-18-Phase-14/Manifest.csv) with 105 new and 29 revised packages already present relative to the last committed level. Keep the original packs intact. Build with editable local copies and protect the project’s shared settings and camera. Complete 15.10 before team review. Gameplay and unrelated architecture stay outside this work.

### 15.1 · Trail and stair visibility

2026-12-18 · [Trail before](../../Surfaces/../../../Saved/island-graybox/Review/15.1/r1/Install/Raw/Before/In115.png) · [After](../../Surfaces/../../../Saved/island-graybox/Review/15.1/r1/Repair/Raw/After/In115.png) · [Curved descent](../../Surfaces/../../../Saved/island-graybox/Review/15.1/r1/Repair/Raw/After/FirstCurvedDown.png) · [Upper trim](../../Surfaces/../../../Saved/island-graybox/Review/15.1/r1/Repair/Raw/After/TransferReturn.png)

Bridged 3.65 m of bare level ground with a feathered soil layer. Added dark and ochre strips at 198 step edges and a collar at the upper joint. These are visual changes only. The underlying trail and stair collision stayed intact. The first descent now shows each tread individually. The upper turn still needs more ambient light.

Unreal listed the newly spawned trail actor among dirty map packages, which stopped the first attempt before saving. After checking the sole empty actor and all 669 prior files, the retry reused it and saved only three new actors and one local material. Reopened with 673 packages, 599 actors, 2.60 m minimum sampled clearance, 12 clear door rays and zero Map Check errors or warnings. Compare again after lighting and the final walk.

### 15.2 · Overcast atmosphere

2026-12-18 · [18 comparisons and 4 player views](../../Surfaces/../../../Saved/island-graybox/Review/15.2/r1/Compare.html) · [Offshore in PIE](../../Surfaces/../../../Saved/island-graybox/Review/15.2/r1/Sky/Play/Offshore.png) · [Upper landing](../../Surfaces/../../../Saved/island-graybox/Review/15.2/r1/Confirm/Raw/After/L8UpTurn.png)

Tuned the level’s two existing lights with byte backups. Added a local cloud texture, sky and amber materials, sky sphere, nonvolumetric haze and 24 lantern panes. Exposure, sun angle, project settings and the player camera stayed fixed. Lighting affects the entire level. Fixed captures are much darker than normal play, with the same shore view averaging 55 versus 139 of 255. Judge the plane nose, water glimpse and upper stair in live play before adjusting fill.

The first post-save check stopped on a dormant BlockAll profile inherited from the sphere mesh. The actor was disabled and the queries were clear. We disabled mesh defaults on this instance and set NoCollision explicitly. Both visual bodies stayed off on reload and all 128 repeated sweeps cleared. The preset’s stored Pawn response is inactive. All 3,395 floors, 994 gauges and 12 doorway checks held. Map Check reported zero errors and warnings, with a separate MAP lookup warning in the log. Verified 151 files, 679 packages, 602 actors and 41 original pack files. PIE ended with no unsaved packages.

### 15.3 · Terrain transitions

2026-12-18 · [17 paired views](../../Surfaces/../../../Saved/island-graybox/Review/15.3/r1/Compare.html) · [Trail at 112 m](../../Surfaces/../../../Saved/island-graybox/Review/15.3/r1/Field/Raw/After/Out112.png) · [Material coverage](../../Surfaces/../../../Saved/island-graybox/Review/15.3/r1/Coverage.csv)

One local ground material with two packed textures now crosses four existing meshes in slot zero. World coordinates keep the flecked soil in register from the crash apron to the worn path and upper approach. The mask blends into the prior ground across 503,294 cells and falls to zero at the border. The 109–115 m seam and the abrupt colour change at 346 and 370 m have softened. The long straight shoulder at 346 m and regular fern arc still need cover. The camera at the rock toe caught branches.

The initial preflight stopped on an obsolete reference to the previous lighting check. The corrected Field pass reopened cleanly with 682 packages, 602 actors and unchanged surface, stair and doorway checks. All 614,400 control pixels matched near the pier. Map Check was clean. Verified 105 files and the original 41 pack files.

### 15.4 · Cliffs and ridges

2026-12-18 · [Original and first fit](../../Surfaces/../../../Saved/island-graybox/Review/15.4/r1/Compare.html) · [Revised shelf](../../Surfaces/../../../Saved/island-graybox/Review/15.4/r1/Sweep.html) · [From the gully](../../Surfaces/../../../Saved/island-graybox/Review/15.4/r1/Sweep/Raw/After/Gully.png)

Overlapping beds of local granite now rise to the right above the wreck. A second fit lowered the rounded central mound and shifted the apparent peak to the right. The highest point dropped from 49.67 to 42.98 m elevation without moving the bases or horizontal footprint. Five additional groups at 31, 69, 79, 108 and 110 break up flat coastal walls. Some low stones are still rounded and the seams with bare cliff faces need the coastal pass.

All six groups use their visible geometry for pawn and camera collision. The 422 samples agreed within 0.044 mm. The water band at 56 m and clear view at 70 m remain. The beacon disappears at 346 and 360 m and its crown returns at 370 m. Verified 164 evidence files. All 682 prior package hashes survived. Reopened clean with 688 packages, 608 actors and zero Map Check errors or warnings.

### 15.5 · Coastal margins

2026-12-18 · [21 shoreline pairs](../../Surfaces/../../../Saved/island-graybox/Review/15.5/r1/Compare.html) · [Tower from the sea](../../Surfaces/../../../Saved/island-graybox/Review/15.5/r1/Pass/Raw/After/Sea.png) · [Beach](../../Surfaces/../../../Saved/island-graybox/Review/15.5/r1/Pass/Raw/After/StartWest.png)

Two local materials and a shore mask cover the base ribs below the tower and five other ridge groups. Seven groups of low stones have matching collision. The original water system and terrain geometry are unchanged. All 193 contacts were within 0.008 mm. The apron control matched in all 1,122,300 pixels and the 23 landmark sightlines held. Reopened with 698 packages and 615 actors. Map Check was clean and 118 files verified.

The rock treatment reduces the exposed dark strips. Aerial angles still show the polygonal coast. The wet edge near the pier is even in places and the fixed 31 and 79 angles are heavily shadowed.

### 15.6 · Woodland and concealment

2026-12-18 · [35 comparisons](../../Surfaces/../../../Saved/island-graybox/Review/15.6/r1/Compare.html) · [Wreck overlook](../../Surfaces/../../../Saved/island-graybox/Review/15.6/r1/Pass/Raw/After/Overlook.png) · [Wooded crossing](../../Surfaces/../../../Saved/island-graybox/Review/15.6/r1/Pass/Raw/After/Out346.png)

Eight stands and eight understory groups add 145 mature and 517 younger firs plus low ground cover. The 2,011 root checks and all 662 trunk checks passed. Nearest sampled trunk axis is 4.55 m from the route. The thin water glimpse at 56 m and beacon at 70 m remain. The crown has a clear ray at 370 m but sits 42.7 degrees off heading beyond the camera’s 35 degree half-angle. The forward reveal follows later. The firs screen a white gable at the mast and hide a small glimpse of the plane from one low angle. Some close tuft rows, apron arc and straight edges persist.

Reopened with 714 packages and 631 actors. Map Check was clean. All 698 prior packages survived unchanged and 139 evidence files matched their hashes. Performance and the full walk are due in 15.10.

### 15.7 · Road weathering

2026-12-18 · [First asphalt pass](../../Surfaces/../../../Saved/island-graybox/Review/15.7/r1/Compare.html) · [Shoulder correction](../../Surfaces/../../../Saved/island-graybox/Review/15.7/Shoulder/Compare.html) · [Approach bend](../../Surfaces/../../../Saved/island-graybox/Review/15.7/Shoulder/Pass/Raw/After/Bend.png)

Introduced cracked asphalt, aggregate, old repairs and wheel wear in a local road mask. The first version left a pale line where the pavement met the field. The corrected material blends gravel across 984 earth boundaries and two sand boundaries. It changes three bindings on the backed-up peninsula ground actor and retains the other assets. No grade, mesh or collision edits. A short angular trail end near 507 m and some recurring repair shapes remain.

The second material authoring run took about 474 seconds under severe memory pressure. Audio buffer underruns were logged. Unreal recovered and reopened cleanly without a restart. This was an authoring delay. Measure real play separately. The apron, trail and two distant control views matched pixel for pixel. All 1,811 road tests and prior clearance and shoreline tests held. Verified 150 original and 149 corrected evidence files, 721 packages, 631 actors and a clean Map Check.

### 15.8 · Abandoned roads

2026-12-18 · [27 comparisons](../../Surfaces/../../../Saved/island-graybox/Review/15.8/r1/Compare.html) · [Vehicle construction views](../../Surfaces/../../../Saved/island-graybox/Planning/Phase15-Vehicles/Preview.png) · [Clearances](../../Surfaces/../../../Saved/island-graybox/Review/15.8/r1/Clearance.csv)

The approach bend has a faded red wagon with a strapped case above and dropped luggage behind it. An olive service pickup and broken barrier sit on the keeper road shoulder. We made original meshes because we did not find a suitable full vehicle in the installed packs. They retain their physical scale. The pickup moved along the verge to clear a fern group. Recorded camera arm clearance to their full rectangles was 2.55 m and 2.13 m. Each tire sits about 4 mm into the grade and all 15 collision checks passed. We left the 507 m path tip exposed to avoid introducing a distraction near the camera.

Fixed views underexpose the vehicles from the nose. Check the body colours in PIE at waypoints 68 and 542. All 721 prior packages stayed unchanged. The four new actors and one local material reopened cleanly with 726 packages and 635 actors. Map Check passed and 133 files verified.

### 15.9 · Wreck and lighthouse

2026-12-18 · [46 before and after views](../../Surfaces/../../../Saved/island-graybox/Review/15.9/r1/Compare.html) · [Wreck](../../Surfaces/../../../Saved/island-graybox/Review/15.9/r1/Pass/Raw/After/Overlook.png) · [Lighthouse](../../Surfaces/../../../Saved/island-graybox/Review/15.9/r1/Pass/Raw/After/Tower.png) · [Checks and rollback](../../Surfaces/../../../Saved/island-graybox/Review/15.9/r1/Review.md)

Added oxidized panels, ochre markings, cases, 85 ferns, weathered tower surfaces and five short-range lights. Five existing actors received material overrides and 15 packages were added. All 6,045 original vertex positions matched. Both case contacts and 205 ground checks passed. Terrain, stairs, original collision and project settings stayed unchanged.

The level reopened with 646 actors, 741 packages and no dirty packages. Map Check returned zero errors and warnings. Verified 173 evidence files, the full package manifest, 41 Fab sources and the Git change list. The turned view at 370 m shows a tiny amber light. The beacon remains screened at 346 and 360 m and opens up at 411 m.

Paused after 15.9 for maintenance. Resume only on request. In 15.10 check the dark stair return and transfer edges, prop tips, texture stretching and vehicle shadows with the live camera. The full PIE walk, timing, GPU temperature sample under load, checkpoint and team review are pending.

### Phase 15 · Performance review

2026-12-18 · Resumed from the clean 15.9 checkpoint. The [performance dashboard](../../Surfaces/../Performance/index.html) separates prior PIE timings from new evidence and proposed targets.

### 15.9A · Road shimmer

18 Dec 2026 · [Comparison](../../Surfaces/../../../Saved/island-graybox/Review/15.9A/r1/Compare.html) · [Run details](../../Surfaces/../../../Saved/island-graybox/Review/15.9A/r1/Review.md)

Used M_159A_RoadSurface on Peninsula ground slot 2. Only four brightness weights changed on the duplicate. Reopened 742 packages and 646 actors cleanly. Verified all 41 sources, 301 evidence hashes and 1,811 road checks. No camera, terrain or geometry changes. At 1385 × 654, the matched runs reached 79 targets over 1,048 m. Across 21 moving matches the fine contrast fell by 34% nearby and 22% farther ahead. Tracked residuals fell from 1.282 to 0.803 nearby and from 1.530 to 1.028 farther away. Gravel remains busy. Check the isolated 36.05 ms interval at target 75 during the final pass.

### 15.9B · Ray tracing

[Allocation report](../../Surfaces/../../../Saved/island-graybox/Review/15.9B/r1/B-Scopes.csv) · [Counters](../../Surfaces/../../../Saved/island-graybox/Review/15.9B/r1/D-Counters.csv)

The prior session showed 104.474 MiB against an 80 MiB warning threshold. This editor reported 41.536 MiB always resident, 159.317 MiB resident in total and up to 70.568 MiB requested. Four unreferenced lists matched. Of 41.529 MiB unreferenced, 34.704 MiB matched Survivor resources. This does not identify which assets caused the earlier reading. Preserved the 400 MiB pool, 20% threshold, ray tracing and shared assets.

### 15.9C · System stability

[Active runs](../../Surfaces/../Performance/Active.csv) · [Hardware charts](../../Surfaces/../Performance/index.html#system)

Two-second sampling. Windows reported no WHEA events from boot through 22:30 local. GPU peak was during the standalone game with UE open. CPU die temperature was unavailable. The gameplay check does not certify memory stability.

### 15.9D · Rendering

[Render phases](../../Surfaces/../../../Saved/island-graybox/Review/15.9B/r1/D-Phases.csv) · [1440p frames](../../Surfaces/../Performance/GameFrames.csv)

PIE p95 across 27,896 included samples was 5.78 ms Game, 3.97 ms Draw, 2.10 ms RHI and 3.28 ms GPU. The 1440p game at 100% reached 9.85 ms GPU p95, including shadow depth p95 of 4.20 ms. The views, resolutions and processes differ. Drawn primitives include repeated passes.

### 15.9E · World streaming

[Repeated approach](../../Surfaces/../../../Saved/island-graybox/Review/15.9B/r1/E-Traversal.csv) · [Level census](../../Surfaces/../../../Saved/island-graybox/Review/15.9B/r1/E-Levels.csv)

Targets 75–78 at speed had 8.94 and 9.06 ms wall p95 on first and second traversal. No loading levels registered. This was a warm editor. The standalone log also showed HLOD builder setting imports and editor Python attribute errors. Verify in a cooked build before relying on regional streaming.

### 15.9F · Memory

[Memory](../../Surfaces/../../../Saved/island-graybox/Review/15.9B/r1/F-Memory.csv) · [Intervals](../../Surfaces/../../../Saved/island-graybox/Review/15.9B/r1/G-Outliers.csv)

During PIE profiling available RAM reached 5.44 GiB minimum. With editor and game coexisting the minimum was 2.19 GiB and device VRAM briefly hit 9.92 GiB during launch. Editor private bytes returned near baseline. No sustained growth demonstrated in this limited run. Four GC events had 12.88–14.00 ms exclusive cost. Avoid assigning these spikes to a vehicle or road texture.

### 15.9G · Gameplay headroom

[Standalone details](../../Surfaces/../Performance/Shore.md) · [Budgets](../../Surfaces/../../../Saved/island-graybox/Review/15.9B/r1/G-Budgets.csv)

The game ran offscreen at 2560 × 1440, quality level 2. Two 800-frame stationary windows averaged 98.0 and 84.3 FPS. The editor shared system resources. Frame margin is not a guarantee for AI or combat. Treat the 100–120 FPS goal as open. No gameplay systems added.

### 15.10 · Walk and verify

2026-12-18 · [Route gallery](../../Surfaces/../Archive/2026-12-18-Phase-15/Review.html) · [Measurements](../../Surfaces/../Performance/index.html) · [Unreal review](../../Surfaces/../../../Saved/island-graybox/Review/15.10/r1/Review.md) · [Restore guide](../../Surfaces/../../../Saved/island-graybox/Review/15.10/r1/Restore.md)

The normal shoulder pawn walked from the shore past the wagon and the damaged twin prop, up the lighthouse to the gallery and lantern, back through the keeper grounds and past the pickup, then out east. The saved pawn used a 600 cm/s cap, 70° horizontal field of view and a 185 cm arm. Movement used automated steering in PIE. The two reopened runs finished clean with Map Check at zero errors and warnings. No camera or gameplay settings were changed.

All 121,995 frames of the long walk kept ground contact. No obstruction or camera contact was recorded. Each of the 52 periods of camera shortening ended with full recovery. These occurred inside the tower, reaching 88 cm of shortening. Parts of the eighth landing still hide the top of the pawn and leave its face in shadow. Camera centre clearances to the vehicle footprints were 3.20 m at the wagon and 2.13 m at the pickup. The ridge screens the tower at 346 m. At 360 m, the amber lantern is visible near the left edge despite a blocked center ray. At 370 m, a turned view catches the lantern. The tower returns at 411 m. The low-poly shapes near the coast still need visual work. The old notch probe hits a newer path 21.39 cm above the original design sample. The walk and the repeated control remained stable.

Excluding startup, photo windows, named holds and stationary frames, the long walk measured 85,138 intervals with p95 of 9.034 ms, p99 of 9.565 ms and a 36.168 ms maximum. Twelve exceeded 33 ms. The previous 333.923 ms keeper stall did not recur. The 142 raw wall intervals over 50 ms were all at photo stops. The new 94-stop benchmark covered 1,331 m and captured 15 images. Its 26,739 moving intervals reached p95 of 9.048 ms versus 9.106 ms at 14.10. The game ran at the editor viewport size. Only the separate stationary shore test ran at 1440p. The full [route timing export](../../Surfaces/../Performance/Legs.csv) includes the prior runs. Views of the wagon and pickup added six brief holds to the long route.

The long walk reached 6.26 GiB minimum free RAM, the benchmark 10.75 GiB. The dual-process low was 2.19 GiB. No Windows hardware error events were found between boot and 22:59. No sampled GPU thermal throttling appeared. CPU temperature was unavailable. All 646 actors had spatial loading off, including 556 dynamic meshes. Actual cell transition cost is unknown. Recheck cooked loading, HLOD references, editor-only imports, occasional hitches and memory headroom before increasing density. The earlier ray-tracing warning was absent during testing. Its original cause is still open.

[Phase 15 checkpoint](../../Surfaces/../../../Saved/island-graybox/Checkpoints/Lvl_GrayBox-Phase15-2026-12-18.zip) contains 742 packages and a manifest. SHA-256 `5d44086edf354383a1f699d62ba98fc46425b3f87f3b14bf168e7faa8038985c`. Relative to Phase 14 there are 73 additions, 16 changes and no removals. All 41 tracked sources and six configuration files matched. Keep the surrounding project, camera prerequisites and source dependencies for recovery. No Phase 16 work was authorized or started.
